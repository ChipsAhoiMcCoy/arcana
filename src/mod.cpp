#include "mod.h"
#include "ad.h"
#include "cutin.h"
#include "picture.h"
#include "hooks.h"
#include "log.h"
#include "input.h"
#include "msg.h"
#include "world.h"
#include "updater.h"
#include "walltones.h"
#include "settings.h"
#include "language.h"
#include "commands.h"
#include "confirm.h"
#include "nav.h"
#include "poi.h"
#include "area.h"
#include "portrait.h"
#include "calendar.h"
#include "dat.h"
#include "gametext.h"
#include "stats.h"
#include "achievements.h"
#include "party.h"
#include "flow.h"
#include "items.h"
#include "persona.h"
#include "social.h"
#include "sonar.h"
#include "floors.h"
#include "event_skip.h"
#include "shadow.h"
#include "sight.h"
#include "bmdfile.h"
#include "audio.h"
#include "devserver.h"
#include "devtools.h"
#include "doors.h"
#include "screens/screen.h"
#include "screens/camp.h"
#include "speech.h"
#include "textcap.h"
#include "topdown.h"
#include "menuspeed.h"
#include "walkmode.h"
#include "voice.h"
#include "watch.h"
#include "ue/routes.h"
#include "ue/ue.h"
#include "core/strings.h"
#include <windows.h>
#include <format>
#include <memory>
#include <utility>

namespace p3a::title_skip { void install(); }   // src/title_skip.cpp (dev)

namespace p3a::mod {
static bool g_ue_up = false;

// Once per mod tick on the game thread (hooks::tick). Every reader polls the game's own objects here, each timed for
// /perf (the average and worst microseconds per reader since the last reset).
// `layouts`: the reader goes by fixed object layouts measured on one build of the game, so it runs on that build only
// (on another it would speak misread numbers: ue::known_build).
struct Section { const char* name; void (*fn)(); bool layouts = false; uint64_t total_us = 0, max_us = 0; };
static Section g_sections[] = {
  {"watch", watch::tick}, {"probe", ue::probe_tick}, {"input", input::tick}, {"world", world::tick}, {"doors", doors::tick},
  {"voice", voice::tick}, {"msg", msg::tick}, {"screens", screens::tick},
  {"topdown", topdown::tick}, {"follow", world::follow_audio}, {"menuspeed", menuspeed::tick}, {"pause", screens::pause_tick}, {"audio", audio::tick},
  {"walltones", walltones::tick}, {"nav", nav::tick}, {"walkmode", walkmode::tick}, {"advantage", shadow::advantage_tick, true}, {"poi", poi::tick}, {"sonar", sonar::tick}, {"calendar", calendar::tick},
  {"stats", stats::tick, true}, {"achievements", achievements::tick, true}, {"social", social::tick, true}, {"party", party::tick, true},
  {"event_skip", event_skip::tick, true}, {"ad", ad::tick}, {"cutin", cutin::tick}, {"picture", picture::tick}, {"flow", flow::tick, true}, {"updater", updater::tick},
};
static uint64_t g_perf_ticks = 0;
static void tick() {
  static LARGE_INTEGER qpf = [] { LARGE_INTEGER f; QueryPerformanceFrequency(&f); return f; }();
  // The game is quitting: it wipes its data and frees its objects while the message pump still runs. Read on, the mod
  // said "April 1" and every Social Link reversed on the way out, then faulted scanning the dead object array (2026-11-06).
  if (ue::exit_requested()) {
    static bool said = false;
    if (!std::exchange(said, true)) log::write("mod: the game is quitting, the tick stops");
    return;
  }
  static const bool known = ue::known_build();
  for (auto& s : g_sections) {
    if (s.layouts && !known) continue;
    LARGE_INTEGER t0, t1;
    QueryPerformanceCounter(&t0);
    s.fn();
    QueryPerformanceCounter(&t1);
    uint64_t us = (uint64_t)((t1.QuadPart - t0.QuadPart) * 1000000 / qpf.QuadPart);
    s.total_us += us;
    if (us > s.max_us) s.max_us = us;
  }
  ++g_perf_ticks;
}
static std::string perf(bool reset) {
  std::string out = std::format("{} ticks\n", g_perf_ticks);
  for (auto& s : g_sections)
    out += std::format("{:<10} avg {:>5} us  max {:>6} us\n", s.name, g_perf_ticks ? s.total_us / g_perf_ticks : 0, s.max_us);
  out += screens::perf(reset);
  if (reset) { for (auto& s : g_sections) s.total_us = s.max_us = 0; g_perf_ticks = 0; }
  return out;
}

// The proxy loads us before the engine exists: wait until the object array and name pool are populated (the protection layer
// has also finished with the code by then) before scanning or hooking anything.
static bool wait_for_engine() {
  for (int i = 0; i < 1200; ++i) {   // up to 2 minutes
    if (ue::init() && ue::num_objects() > 20000) { log::writef("mod: the engine is up, {} objects", ue::num_objects()); return true; }
    Sleep(100);
  }
  return false;
}

void init(bool speech_ok) {
  if (!wait_for_engine()) {
    log::write("mod: the engine never came up (unknown build?); staying inert");
    speech::speak(strings::kNoEngine.c_str(), speech::Callout);
    return;
  }
  ue::install_hooks();
  ue::register_routes();
  textcap::install();
  msg::install();
  watch::install();
  screens::register_all();
  world::register_routes();
  ad::register_routes();
  cutin::register_routes();
  picture::register_routes();
  walltones::install();
  language::install();
  settings::install();
  audio::init();   // open the saved output directly
  updater::install();   // after settings: Check at startup
  voice::install();
  poi::install();
  sonar::install();
  floors::install();
  topdown::install();
  menuspeed::install();
  walkmode::install();
  shadow::install();
  sight::install();
  area::install();
  portrait::install();
  nav::install();
  doors::install();
  commands::install();
  bmdfile::install();
  gametext::install();
  dat::install();
  calendar::install();
  stats::install();
  achievements::install();
  if (ue::known_build()) confirm::install();   // fixed addresses: this build only
  else log::write("confirm: not this build, off");
  social::install();
  persona::install();
  party::install();
  items::install();
  flow::install();
  screens::install_routes();
  screens::install_name_entry();
  title_skip::install();
  devtools::install();
  dev::route("/perf", [](const dev::Request& r, int&) {
    bool reset = dev::has(r, "reset");
    return dev::on_game([reset] { return perf(reset); });
  }, "?reset=1 the mod tick's cost per reader and per screen since the last reset");
  g_ue_up = true;
  hooks::set_tick_callback(&tick);
  speech::speak(speech_ok ? strings::kModLoaded.c_str() : strings::kModLoadedNoSpeech.c_str(), speech::Callout);
  if (!ue::known_build()) speech::speak(strings::kUnsupportedBuild.c_str(), speech::Callout);
}
void shutdown() {
  if (!g_ue_up) return;
  hooks::set_tick_callback(nullptr);
  msg::save_history();   // after the last tick: the game thread no longer adds to it
  updater::shutdown();
  topdown::shutdown();
  menuspeed::shutdown();
  walkmode::shutdown();
  screens::hold_pause(false);   // the mod menu's pause, if it is up
  audio::shutdown();
  watch::remove();
  textcap::remove();
  ue::remove_hooks();
}
std::string status() { return g_ue_up ? ue::status() + "\n" + textcap::status() + "\n" + msg::status() + "\n" + watch::status() + "\n" : "engine not up\n"; }
}  // namespace p3a::mod
