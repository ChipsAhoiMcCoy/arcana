// Extended descriptions leave the original playback in Mana. Only the short,
// wet-only transitions around the reader's boxes go through Arcana's mixer.
#include "ad_fade.h"
#include "ad_internal.h"
#include "audio.h"
#include "core/lang.h"
#include "core/movie_transition.h"
#include "devserver.h"
#include "hooks.h"
#include "log.h"
#include "settings.h"
#include "speech.h"
#include "ue/scan.h"
#include <array>
#include <fstream>
#include <mutex>

namespace p3a::ad::fade {
using namespace ue;
namespace {
enum class Feed { Off, Movie, Event };
#if P3A_DEV_TOOLS
// Block statistics before the game's WASAPI downmix, even in a muted dev session.
struct Meter {
  std::mutex lock;
  double sum[8]{};
  unsigned count = 0, channels = 0;
  void push(const float* const* pcm, unsigned n, unsigned frames) {
    std::unique_lock guard(lock, std::try_to_lock);
    if (!guard || !pcm || n > 8 || frames > 48000) return;
    channels = n;
    for (unsigned c = 0; c < n; ++c) {
      if (!pcm[c]) continue;
      for (unsigned i = 0; i < frames; ++i) sum[c] += pcm[c][i] * pcm[c][i];
    }
    count += frames;
  }
  std::string read() {
    std::lock_guard guard(lock);
    std::string s = std::to_string(count);
    for (unsigned i = 0; i < channels; ++i) {
      s += std::format(",{:.6f}", std::sqrt(sum[i] / std::max(1u, count)));
      sum[i] = 0;
    }
    count = 0;
    return s;
  }
} decode, output;
#endif

// Read only the movie player's own decoded audio. No device capture, file
// access or mixing on the decoder thread. Drop a block rather than wait.
struct Bed {
  std::mutex lock;
  std::atomic<Feed> feed{Feed::Off};
  std::array<sched::Stereo, 40800> ring;
  size_t next = 0, count = 0;

  void reset(Feed source) {
    std::lock_guard guard(lock);
    next = count = 0;
    feed = source;
  }
  void push(Feed source, const float* const* pcm, unsigned channels, unsigned frames) {
    if (feed != source || !pcm || (channels != 6 && channels != 2 && channels != 8) || frames > 48000) return;
    for (unsigned i = 0; i < channels; ++i) if (!pcm[i]) return;
    std::unique_lock guard(lock, std::try_to_lock);
    if (!guard || feed != source) return;
    for (unsigned i = 0; i < frames; ++i) {
      // Event dialogue can be panned equally across L and R as well.
      auto s = sched::ambience(pcm, source == Feed::Event ? 2 : channels, i);
      if (source == Feed::Event && channels >= 6) {
        s.l += pcm[4][i];
        s.r += pcm[5][i];
      }
      ring[next++] = s;
      if (next == ring.size()) next = 0;
    }
    count = std::min(ring.size(), count + frames);
  }
  std::vector<sched::Stereo> recent() {
    std::vector<sched::Stereo> result;
    result.reserve(ring.size());
    std::lock_guard guard(lock);
    if (count == ring.size()) result.insert(result.end(), ring.begin()+next, ring.end());
    result.insert(result.end(), ring.begin(), ring.begin()+next);
    return result;
  }
} bed;

using Interleave = unsigned (*)(void*, float*, const float* const*, unsigned, unsigned);
Interleave original = nullptr;
unsigned interleave(void* owner, float* dest, const float* const* pcm, unsigned channels, unsigned frames) {
  unsigned result = original(owner, dest, pcm, channels, frames);
  bed.push(Feed::Movie, pcm, channels, frames);
#if P3A_DEV_TOOLS
  if (bed.feed == Feed::Movie) decode.push(pcm, channels, frames);
#endif
  return result;
}

// Movies embedded in a LevelSequence use Atom for their soundtrack.
// The game's ASR submits planar floats, up to 256 frames at a time.
// Read before its in-place downmix. Never inspect any system audio.
using Submit = unsigned (*)(const uint8_t*, const float* const*, unsigned);
Submit submit = nullptr;
unsigned render(const uint8_t* owner, const float* const* pcm, unsigned frames) {
  if (bed.feed != Feed::Off && pcm && frames <= 256) {
    unsigned channels = owner[7];
    bed.push(Feed::Event, pcm, channels, frames);
#if P3A_DEV_TOOLS
    output.push(pcm, channels, frames);
#endif
  }
  return submit(owner, pcm, frames);
}

struct Playback {
  WeakObj player;
  std::string key;
  std::shared_ptr<Scene> scene;
  std::vector<sched::Page> pages;
  float volume = 1, gain = 1;
  int box = -1, sound = -1, leaving = -1, returning = -1;
  double resume = 0, movie = 0;
  bool waiting = false;
  audio::Pcm back;

  void level(UObject* m, float value) {
    if (gain == value) return;
    Params args(find_function(class_of(m), "SetVolume"));
    if (args.fn && args.set<float>("Volume", volume * value) && call(m, args)) gain = value;
  }

  void depart(int index) {
    leaving = index;
    const auto& f = pages[index].fade;
    double start = audio::now_s();
    auto history = bed.recent();
    auto wet = sched::reflect(history, f.down, f.up);
    back = std::make_shared<std::vector<float>>(std::move(wet.back));
    sound = audio::transition(std::make_shared<std::vector<float>>(std::move(wet.out)), volume);
#if P3A_DEV_TOOLS
    if (back && !back->empty()) {
      float peak = 0;
      double sum = 0;
      for (float v : *back) { peak = std::max(peak, std::abs(v)); sum += v*v; }
      log::writef("fade: return peak={:.5f} rms={:.5f}", peak, std::sqrt(sum / back->size()));
    }
#endif
    log::writef("fade: depart {} at {:.3f} history={} sound={} render={:.2f}ms", index, movie,
                history.size(), sound, (audio::now_s()-start)*1000);
  }
};
Playback p;   // game thread
}  // namespace

void stop() {
  if (p.scene) {
    bed.reset(Feed::Off);
    if (p.box >= 0) speech::stop();
    if (p.sound >= 0) audio::stop_transition(p.sound);
    if (auto m = p.player.resolve()) p.level(m, 1);
    log::writef("fade: end {} at {:.3f} gain={:.3f}", p.key, p.movie, p.gain);
  }
  p = {};
}

std::shared_ptr<Scene> select(UObject* m, const Clock& c, const std::string& key, bool embedded) {
  if (!m || !settings::on(settings::ExtendedMovies) || !settings::on(settings::AudioDescription)) {
    if (!p.key.empty()) stop();
    return {};
  }
  if (p.key == key && m == p.player.resolve() && c.time >= p.movie - sched::Schedule::kBack)
    return p.scene;
  stop();
  if (!key.starts_with("MS_") || key.find_first_of("/\\:") != std::string::npos) return {};
  p.key = key;
  p.player = WeakObj::of(m);
  std::ifstream in(data_dir() + "extended\\" + key + ".txt");
  if (!in || !find_function(class_of(m), "Pause") || !find_function(class_of(m), "SetVolume")) return {};
  p.pages = sched::read_pages(in);
  if (p.pages.empty()) return {};
  auto scene = std::make_shared<Scene>();
  scene->key = key;
  for (const auto& page : p.pages) {
    scene->cues.push_back({page.fade.at, 0});
    scene->texts.push_back(core::lang::tr(std::string_view(page.text)));
  }
  scene->pcm.resize(scene->cues.size());
  scene->ready = true;
  p.volume = call_ret<float>(m, "GetVolume", 1);
  p.scene = scene;
  bed.reset(embedded ? Feed::Event : Feed::Movie);
  log::writef("fade: start {} volume={:.3f} track={}", key, p.volume, c.audio_track);
  return scene;
}

float gain() { return p.gain; }

void mix(UObject* m, const Clock& c, int box) {
  p.movie = c.time;
  if (c.fast) {
    if (p.sound >= 0) audio::stop_transition(p.sound);
    p.box = p.sound = p.returning = p.leaving = -1;
    p.waiting = false;
    p.back.reset();
    p.level(m, 1);
    return;
  }
  if (p.box >= 0 && box < 0) {
    p.returning = p.box;
    p.waiting = true;
  }
  p.box = box;
  if (p.waiting) {
    if (c.paused && !holding()) return;
    p.resume = c.time;
    p.waiting = false;
    p.leaving = -1;
    p.sound = audio::transition(std::move(p.back), p.volume);
    log::writef("fade: return {} at {:.3f} sound={}", p.returning, c.time, p.sound);
  }
  float gain = 1;
  if (p.returning >= 0) {
    gain = p.pages[p.returning].fade.returning(c.time, p.resume);
    if (gain == 1) p.returning = -1;
  }
  // Follow the scheduler even across a seek, late join or a frame hitch.
  for (int i = 0; i < int(p.pages.size()); ++i) {
    if (box != i && g_sched.state(i) != sched::State::Pending) continue;
    const auto& f = p.pages[i].fade;
    if (box == i || c.time >= f.at - f.down) {
      if (p.leaving != i && !c.paused && !c.fast) {
        if (p.gain == 1) p.volume = call_ret<float>(m, "GetVolume", p.volume);
        p.depart(i);
      }
      gain = box == i ? 0 : f.leaving(c.time);
    }
    break;
  }
  p.level(m, gain);
}

void install() {
  if (known_build()) {
    original = (Interleave)(scan::exe_base() + 0x3b0f540);
    if (!hooks::attach((void**)&original, (void*)&interleave, "Mana movie PCM"))
      log::write("fade: movie reflections unavailable");
    submit = (Submit)(scan::exe_base() + 0x3a80f58);
    if (!hooks::attach((void**)&submit, (void*)&render, "Atom event PCM"))
      log::write("fade: event reflections unavailable");
  }
#if P3A_DEV_TOOLS
  dev::route("/ad/levels", [](const dev::Request&, int&) {
    return dev::on_game([] {
      return std::format("movie={:.3f} gain={:.3f} decoded={} output={}\n", p.movie, p.gain,
                         decode.read(), output.read());
    });
  }, "Extended movie decoder and Atom output frames and per-channel RMS since last read");
  dev::route("/ad/fade", [](const dev::Request&, int&) {
    return dev::on_game([] {
      if (!p.scene) return std::string("idle\n");
      auto n = audio::narration();
      return std::format("{} movie={:.3f} box={} gain={:.3f} volume={:.3f} sound={} played={}/{}\n",
                         p.key, p.movie, p.box, p.gain, p.volume, p.sound, n.played, n.total);
    });
  }, "Extended movie clock, current page, dry gain and transition mixer frames");
#endif
}
}  // namespace p3a::ad::fade
