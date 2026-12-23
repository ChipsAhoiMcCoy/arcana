// One-shot developer experiment. The local soundtrack and picture holds are never shipped.
#include "ad_extended.h"
#if P3A_DEV_TOOLS
#include "ad_fade.h"
#include "audio.h"
#include "core/ad_holds.h"
#include "devserver.h"
#include "log.h"
#include "mod.h"
#include <cmath>
#include <fstream>

namespace p3a::ad::extended {
using namespace ue;
using core::ad::Holds;
namespace {
constexpr char key[] = "MS_Event_Main_140_170_M";
constexpr size_t rate = 48000, source = 3095904;  // English track
struct Preview {
  audio::Pcm voice, stereo;
  Holds holds;
  WeakObj player;
  int id = -1;
  float volume = 1;
  bool manual = false;
  size_t played = 0, movie = 0;
  double drift = 0;
};
Preview p;  // only touched on the game thread
std::string last = "idle\n";

std::string status(const char* state) {
  return std::format("{} movie={:.3f} audio={:.3f} samples={}/{} holds={}/{} held={} manual={} max_error_ms={:.1f}\n",
                     state, p.movie / double(rate), p.played / double(rate), p.played, p.voice->size(),
                     p.holds.next, p.holds.points.size(), p.holds.held, p.manual, p.drift);
}

bool pause(UObject* m, bool on) {
  Params args(find_function(class_of(m), "Pause"));
  return args.fn && args.set<uint8_t>("bPause", on) && call(m, args);
}
bool volume(UObject* m, float level) {
  Params args(find_function(class_of(m), "SetVolume"));
  return args.fn && args.set<float>("Volume", level) && call(m, args);
}

void finish(const char* reason) {
  if (!p.voice) return;
  last = status(reason);
  log::writef("extended: {}", last);
  if (p.id >= 0) audio::release_movie(p.id);
  if (UObject* m = p.player.resolve()) {
    if (holding()) pause(m, false);
    volume(m, p.volume);
  }
  p = {};
}
}  // namespace

void stop() { finish("stopped"); }
bool armed() { return bool(p.voice); }
bool holding() { return p.holds.held && !p.manual; }

bool tick(UObject* m, const Clock& c) {
  if (!p.voice) return false;
  bool match = m && !c.event && c.movie == "MS_Event_Main_140_170_M_Movi_VP9";
  if (p.id < 0) {
    if (!match) {
      if (p.player.resolve()) finish("interrupted");
      return false;
    }
    if (call_ret<uint8_t>(m, "GetStatus") != 5 || c.paused) return true;
    if (c.time > .25 || c.audio_track != 1 || !find_function(class_of(m), "Pause")) {
      finish("unsupported");
      return false;
    }
    if (!p.player.resolve()) {
      p.player = WeakObj::of(m);
      p.volume = call_ret<float>(m, "GetVolume", 1);
      if (!volume(m, 0) || call_ret<float>(m, "GetVolume", 1) != 0) {
        finish("mute-failed");
        return false;
      }
    }
    // Mana reports Playing for a few ticks before its presentation clock starts.
    if (c.time <= 0) return true;
    if ((p.id = audio::narrate_movie(p.voice, p.stereo, p.volume)) < 0) {
      finish("unavailable");
      return false;
    }
    log::writef("extended: start {} track={} at {:.3f} volume={:.3f}", c.movie, c.audio_track, c.time, p.volume);
  }
  auto n = audio::narration();
  if (n.id != p.id || (!n.active && !n.ended)) {
    finish("audio-lost");
    return false;
  }
  p.played = n.played;
  if (!match || m != p.player.resolve()) {
    bool last_frame = !p.holds.held && p.holds.next == p.holds.points.size();
    // The English soundtrack extends about one video frame beyond the picture.
    if (!c.playing && last_frame && n.active && !n.paused && n.total - p.played < rate / 5) return true;
    finish(p.played == n.total && last_frame ? "complete" : "interrupted");
    return false;
  }
  p.movie = size_t(std::max(0., c.time) * rate + .5);
  // During an automatic hold the native player is already paused. A press to unpause is the user's
  // first pause toggle. Leave the picture held and pause both stems until the next toggle.
  if (p.holds.held && !c.paused) {
    p.manual = !p.manual;
    if (!pause(m, true)) { finish("pause-failed"); return false; }
  } else if (!p.holds.held) p.manual = c.paused;
  if (n.paused != p.manual) audio::narrate_pause(p.manual);
  if (p.manual) return true;
  if (!p.holds.held) {
    double delta = (double(p.movie + p.holds.added) - double(p.played)) / 48.;
    p.drift = std::max(p.drift, std::abs(delta));
    if (p.drift > 500) { finish("lost-sync"); return false; }
  }
  auto act = p.holds.step(p.movie, p.played);
  if (act != Holds::None) {
    if (!pause(m, act == Holds::Pause)) { finish("pause-failed"); return false; }
    log::writef("extended: {}", status(act == Holds::Pause ? "hold" : "release"));
  }
  return true;
}

void install() {
  dev::route("/ad/extended", [](const dev::Request& r, int&) {
    if (!env_flag(L"P3A_NOFOCUS")) return std::string("dev sessions only\n");
    if (dev::has(r, "arm")) {
      // Decode on the request thread before starting the movie. No disk I/O in the frame hook.
      std::string base = audio::module_dir() + "extended\\" + key;
      auto v = std::make_shared<std::vector<float>>(), b = std::make_shared<std::vector<float>>();
      Holds timeline;
      std::ifstream in(base + ".holds");
      core::ad::Hold h;
      while (in >> h.at >> h.extra) timeline.points.push_back(h);
      if (!in.eof() || !audio::decode_mono(base + ".wav", *v) ||
          !audio::decode_stereo(base + ".stereo.wav", *b) || b->size() != v->size()*2 ||
          !timeline.valid(source, v->size())) return std::string("missing or invalid preview\n");
      return dev::on_game([v,b,timeline] {
        if (p.voice || fade::armed() || clock().playing) return std::string("busy\n");
        p.voice = v;
        p.stereo = b;
        p.holds = timeline;
        return status("armed");
      });
    }
    return dev::on_game([cancel = dev::has(r, "stop"), toggle = dev::has(r, "pause")] {
      if (cancel) stop();
      if (toggle && p.id >= 0) {
        if (auto m = p.player.resolve()) pause(m, !clock().paused);
      }
      return p.voice ? status(p.id < 0 ? "armed" : "playing") : last;
    });
  }, "?arm load the local extended movie preview, ?pause toggle pause, ?stop cancel, no arguments for progress (dev only)");
}
}  // namespace p3a::ad::extended
#endif
