// Local preview. The native player keeps its own soundtrack, with brief wet-only
// transitions around the pauses made by the normal description boxes.
#include "ad_fade.h"
#if P3A_DEV_TOOLS
#include "ad_extended.h"
#include "ad_internal.h"
#include "audio.h"
#include "core/ad_fade.h"
#include "devserver.h"
#include "input.h"
#include "log.h"
#include "mod.h"
#include "speech.h"
#include <fstream>
#include <sstream>
#include <utility>

namespace p3a::ad::fade {
using namespace ue;
namespace {
struct Clip {
  audio::Pcm stereo, silence;
  bool load(const std::string& name) {
    auto data = std::make_shared<std::vector<float>>();
    if (!audio::decode_stereo(name, *data) || data->size() > 2*48000*2) return false;
    stereo = data;
    silence = std::make_shared<std::vector<float>>(data->size()/2);
    return true;
  }
};
struct Page {
  core::ad::Fade curve;
  Clip out, back;
};
struct Preview {
  std::shared_ptr<Scene> scene = std::make_shared<Scene>();
  std::vector<Page> pages;
  WeakObj player;
  bool started = false, confirm = false, leaving = false;
  int box = -1, sound = -1;
  size_t next = 0;
  double resume = -1, movie = 0;
  float volume = 1, gain = 1;

  std::string status(const char* state) const {
    return std::format("{} movie={:.3f} pages={}/{} box={} gain={:.3f}\n",
                       state, movie, next, pages.size(), box, gain);
  }
  bool level(UObject* m, float value) {
    if (gain == value) return true;
    Params args(find_function(class_of(m), "SetVolume"));
    if (!args.fn || !args.set<float>("Volume", volume * value) || !call(m, args)) return false;
    gain = value;
    return true;
  }
  bool play(const Clip& clip) {
    sound = audio::narrate_movie(clip.silence, clip.stereo, volume);
    return sound >= 0;
  }
};
std::shared_ptr<Preview> p;   // game thread
std::string last = "idle\n";

void finish(const char* state) {
  if (!p) return;
  if (p->box >= 0) speech::stop();
  if (p->started) input::set_swallow_prompt(0);
  if (p->sound >= 0) audio::release_movie(p->sound);
  if (auto m = p->player.resolve()) p->level(m, 1);
  last = p->status(state);
  log::writef("fade: {}", last);
  p.reset();
}

std::shared_ptr<Preview> load() {
  const std::string dir = audio::module_dir() + "extended\\pages\\";
  std::ifstream in(dir + "beach.txt");
  std::string line;
  auto preview = std::make_shared<Preview>();
  auto& s = *preview->scene;
  s.key = "MS_Event_Main_140_170_M";
  double end = 0;
  while (std::getline(in, line)) {
    std::istringstream row(line);
    Page page;
    auto& f = page.curve;
    std::string text;
    if (!(row >> f.at >> f.down >> f.up) || !f.valid(end, 64.46) ||
        !std::getline(row >> std::ws, text) || text.empty()) return {};
    const auto name = dir + std::to_string(s.cues.size());
    if (!page.out.load(name + ".out.wav") || !page.back.load(name + ".in.wav")) return {};
    end = f.at + f.up;
    s.cues.push_back({f.at, 0});
    s.texts.push_back(text);
    preview->pages.push_back(std::move(page));
  }
  if (!in.eof() || s.cues.empty()) return {};
  s.pcm.resize(s.cues.size());
  s.ready = true;
  return preview;
}
}  // namespace

void stop() { finish("stopped"); }
bool armed() { return bool(p); }
bool take_confirm() { return p && std::exchange(p->confirm, false); }

std::shared_ptr<Scene> select(UObject* m, const Clock& c) {
  if (!p) return {};
  if (!m || c.event || c.movie != "MS_Event_Main_140_170_M_Movi_VP9") {
    if (p->started) finish(p->next == p->pages.size() && p->movie > 64.2 ? "complete" : "interrupted");
    return {};
  }
  if (!p->started) {
    if (call_ret<uint8_t>(m, "GetStatus") != 5) return p->scene;
    if (c.time > .25 || c.audio_track != 1 || !find_function(class_of(m), "Pause")) {
      finish("unsupported");
      return {};
    }
    p->player = WeakObj::of(m);
    p->volume = call_ret<float>(m, "GetVolume", 1);
    p->started = true;
    input::set_swallow_prompt(input::button_mask("a"));
    log::writef("fade: start volume={:.3f}", p->volume);
  }
  if (m != p->player.resolve() || c.time < p->movie - .25) {
    finish("interrupted");
    return {};
  }
  p->movie = c.time;
  return p->scene;
}

void mix(UObject* m, const Clock& c, int box) {
  if (!p || !p->started) return;
  float gain = 1;
  if (p->box >= 0 && box < 0) {
    // A held through release must not immediately pause the native movie.
    input::set_swallow_prompt(input::button_mask("a"));
    p->resume = c.time;
    if (!p->play(p->pages[p->next].back)) { finish("audio-error"); return; }
    ++p->next;
    p->leaving = false;
    p->box = -1;
    log::writef("fade: {}", p->status("return"));
  }
  if (p->resume >= 0) {
    gain = p->pages[p->next-1].curve.returning(c.time, p->resume);
    if (gain == 1) p->resume = -1;
  }
  if (p->next < p->pages.size()) {
    auto& page = p->pages[p->next];
    if (box >= 0 && size_t(box) != p->next) { finish("missed-page"); return; }
    if (box >= 0 || c.time >= page.curve.at - page.curve.down) {
      if (!p->leaving && !c.paused) {
        if (!p->play(page.out)) { finish("audio-error"); return; }
        p->leaving = true;
        log::writef("fade: {}", p->status("depart"));
      }
      gain = box >= 0 ? 0 : page.curve.leaving(c.time);
      if (box != p->box) {
        p->box = box;
        log::writef("fade: {}", p->status("read"));
      }
      if (box < 0 && c.time > page.curve.at + .5) { finish("missed-page"); return; }
    }
  }
  if (!p->level(m, gain)) finish("volume-error");
}

void install() {
  dev::route("/ad/fade", [](const dev::Request& r, int&) {
    if (!env_flag(L"P3A_NOFOCUS")) return std::string("dev sessions only\n");
    if (dev::has(r, "arm")) {
      auto ready = load();   // decoder and disk work off the game thread
      if (!ready) return std::string("invalid preview\n");
      return dev::on_game([ready] {
        if (p || extended::armed() || clock().playing) return std::string("busy\n");
        p = ready;
        return p->status("armed");
      });
    }
    return dev::on_game([cancel = dev::has(r, "stop"), go = dev::has(r, "confirm"), read = dev::has(r, "review")] {
      if (cancel) stop();
      if (!p) return last;
      if (p->box >= 0 && box_up()) {
        if (go) p->confirm = true;
        else if (read) repeat_box();
      }
      return p->status(p->started ? "playing" : "armed");
    });
  }, "?arm prepare the native movie with reader pauses, ?review repeat, ?confirm continue, ?stop cancel");
}
}  // namespace p3a::ad::fade
#endif
