#include "menuspeed.h"
#include "core/page_text.h"
#include "devserver.h"
#include "hooks.h"
#include "log.h"
#include "msg.h"
#include "seh.h"
#include "settings.h"
#include "watch.h"
#include "world.h"
#include "screens/battle.h"
#include "screens/battle_state.h"
#include "screens/camp.h"
#include "screens/menu.h"
#include "screens/screen.h"
#include "ue/scan.h"
#include "ue/ue.h"
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <format>
#include <string_view>
#include <vector>

namespace p3a::menuspeed {
using namespace ue;

// The setting's choices, as time scales. The world clamps to its MaxGlobalTimeDilation (20 in this game).
static const float kScale[] = {1.f, 4.f, 8.f, 16.f};
static float g_dev_scale = 0;      // /menuspeed?scale=N: overrides the setting (0: the setting decides)
static bool g_applied = false;     // our scale is on
static float g_given = 1.f;        // the scale we set
static float g_before = 1.f;       // the game's value when we set ours
static const char* g_why = "off";  // why the scale is (not) on, for /menuspeed
static const char* g_busy = "";    // what the menu is at (MenuScreen::busy), for the log
static std::vector<WeakObj> g_kept;  // the characters held at the game's own time (keep_characters)

static float scale_wanted() {
  if (g_dev_scale > 0) return g_dev_scale;
  int i = settings::get(settings::MenuSpeed);
  return i > 0 && i < (int)std::size(kScale) ? kScale[i] : 1.f;
}

// Ordinary choices have their own window ticks (vtable +0x2C0). Simple opens in 0.4 s,
// Mind in 0.2 s. Both close in 2/30 s. Pass the window a larger delta only during
// those animations. The scene, voices and message processor keep their own clocks.
// The game still finishes the animation and enables Decide itself. Cinematic
// side-by-side choices use a different renderer and never enter these ticks.
using ChoiceTick = void (*)(uint8_t* window, float delta);
static ChoiceTick g_simple_tick, g_mind_tick;

static void simple_tick(uint8_t* window, float delta) {
  g_simple_tick(window, core::choice_window_delta(window[0x88], window[0x184], delta, scale_wanted()));
}
static void mind_tick(uint8_t* window, float delta) {
  g_mind_tick(window, core::choice_window_delta(window[0x88], window[0x19C], delta, scale_wanted()));
}

// The question behind the list closes separately (Simple +0x144, Mind +0x18C).
// Only its exit (status 3) is part of answering. Don't hurry the question itself.
static ChoiceTick g_message_tick, g_thought_tick;
static bool prompt_closing(uint8_t* window) {
  return window[0x88] == 3 && msg::is_choice_prompt(reinterpret_cast<UObject*>(window));
}
static void message_tick(uint8_t* window, float delta) {
  float scale = prompt_closing(window) ? scale_wanted() : 1.f;
  g_message_tick(window, scale > 1.f ? delta * scale : delta);
}
static void thought_tick(uint8_t* window, float delta) {
  // FUN_14149a860 adds a fixed 1/30 s in status 3 regardless of delta.
  if (delta > 0 && prompt_closing(window)) {
    auto& elapsed = *reinterpret_cast<float*>(window + 0x18C);
    elapsed = core::thought_close_elapsed(elapsed, scale_wanted());
  }
  g_thought_tick(window, delta);
}

static void install_choice_ticks() {
  if (!ue::known_build()) return;
  auto install = [](uintptr_t rva, std::string_view prefix, ChoiceTick& original, ChoiceTick hook, const char* name) {
    auto* fn = reinterpret_cast<void*>(scan::exe_base() + rva);
    if (std::memcmp(fn, prefix.data(), prefix.size()) != 0) {
      log::writef("menuspeed: {} not as expected, left alone", name);
      return;
    }
    original = reinterpret_cast<ChoiceTick>(fn);
    hooks::attach((void**)&original, (void*)hook, name);
  };
  install(0x14BBB10, "\x40\x57\x48\x81\xec\xd0", g_simple_tick, simple_tick, "MsgProcWindow_Select_Simple tick");
  install(0x149B1E0, "\x40\x55\x53\x48\x8d\x6c\x24\xc8", g_mind_tick, mind_tick, "MsgProcWindow_Select_Mind tick");
  install(0x14BC200, "\x40\x53\x48\x81\xec\xa0", g_message_tick, message_tick, "MsgProcWindow_Simple tick");
  install(0x149A860, "\x48\x89\x5c\x24\x18\x55\x48\x8d", g_thought_tick, thought_tick, "MsgProcWindow_Mind tick");
}

// In a battle, only a menu opening before it has ever taken a key: nothing acts then (a turn's actions start from a
// confirm, and the player has not had the keys yet), so the menu's fly-in, and the camera and idle world meanwhile,
// are all the scale speeds; the characters keep the game's time (keep_characters). It is off from the frame the menu
// takes input, before any press. The end of an action before the next turn's wheel (~1 s) is the action's own.
//   The wheel: a turn opens it with its keys unbound for TopUIDelayFrame / 30 s of game time (10 frames;
//   BP_BtlGuiComponent SetBindTimer, then SetState(1)); BP_BtlGuiBaseActor holds BindFlag until its timer binds them.
//   A list (skills, items, Theurgy, targets, ...): its MenuScreen opening and not yet said (the list's slide-in; the
//   Theurgy list's InAnimEnd is the end of its 0.9 s opening timeline).
// After the fighting, Shuffle Time and the victory screen (MenuScreen::speeds_in_battle) are sped whenever the game is at
// work on them, as a menu outside battle is (MenuScreen::busy: the cards dealing and playing their effects, a results
// page sliding in, the wait before the level-ups); a card or page waiting for the player keeps the game's time. The
// result phase between them (the results UI made and not drawing a page yet, the results closing) is sped too. A message
// window over them (a stock-up notice, a card's), a scene and a paused game (minimized) keep the game's time, as
// outside battle.
static bool game_paused() {
  UObject* w = gworld();
  if (!w) return false;
  auto p = call_static("GameplayStatics", "IsGamePaused", [w](Params& p) { p.set<UObject*>("WorldContextObject", w); });
  return p.fn && p.ret<bool>();
}
static bool after_fight_waits() {
  if (msg::current().open) { g_why = "message window"; return true; }
  if (world::scene_playing()) { g_why = "story scene"; return true; }
  if (game_paused()) { g_why = "game paused"; return true; }
  return false;
}
static bool battle_menu_opening() {
  using namespace screens;
  g_why = "battle";
  g_busy = "";
  if (auto* m = dynamic_cast<MenuScreen*>(current()); m && m->speeds_in_battle()) {
    if (after_fight_waits()) return false;
    const char* busy = nullptr;
    guarded([&] { busy = m->busy(); });
    g_why = m->id();
    g_busy = busy ? busy : "";
    return busy != nullptr;
  }
  if (!current() && result_phase()) {
    UObject* ui = result_ui();
    int s = result_state(ui);
    if (ui && (s == 0 || s == 8) && !after_fight_waits()) { g_why = "results"; g_busy = s == 8 ? "closing" : "not drawing a page yet"; return true; }
  }
  if (gui_state() == 0) return false;
  if (auto* m = dynamic_cast<MenuScreen*>(current())) {
    if (std::string_view(m->id()).starts_with("battle_") && m->opening()) { g_why = m->id(); g_busy = "opening"; return true; }
    return false;
  }
  static Finder top{"BP_BtlTopUI_C"};
  UObject* t = gui_state() == 1 ? top.get() : nullptr;
  if (t && get_bool(t, "isStateInit") && get_bool(t, "BindFlag")) { g_why = "battle wheel"; g_busy = "keys not bound yet"; return true; }
  return false;
}

// The game over after its poem was ended (header): from the poem's fade until the list of what to do takes input.
// Over at that list's first idle frame, or when anything else comes up (another screen, the scene over).
static bool g_game_over = false;
void game_over_skipped() { g_game_over = true; }
static bool game_over_running() {
  if (!g_game_over) return false;
  auto* s = screens::current();
  std::string_view id = s ? s->id() : "";
  if (id == "generic_select") {
    const char* busy = nullptr;
    if (auto* m = dynamic_cast<screens::MenuScreen*>(s)) guarded([&] { busy = m->busy(); });
    if (!busy) { g_game_over = false; return false; }
    g_why = "game over list"; g_busy = busy;
    return true;
  }
  if ((id == "rank_up" || id.empty()) && world::scene_playing()) { g_why = "game over"; g_busy = ""; return true; }
  g_game_over = false;
  return false;
}

// Whether a menu is up that the scale may speed (header).
static bool menu_up() {
  if (game_over_running()) return true;
  static const int battle = watch::want("BtlCoreComponent");
  if (watch::get(battle)) return battle_menu_opening();
  if (world::scene_playing()) { g_why = "story scene"; return false; }
  if (msg::current().open) { g_why = "message window"; return false; }
  // The game pauses itself while its window is minimized (the world's time stands still, the camp root's timer with it):
  // a list then reads as not taking input, and the camp counted as busy for 8 minutes while the player was away
  // (2026-11-17). Nothing runs to be sped.
  if (game_paused()) { g_why = "game paused"; return false; }
  // A menu sitting idle runs at the game's time: the game times its idle lines (Igor's "Take all the time you need",
  // 15 s in the request list) on the same clock, and they came sixteen times as often (the user's report, 2026-11-17).
  if (auto* m = dynamic_cast<screens::MenuScreen*>(screens::current())) {
    const char* busy = nullptr;
    guarded([&] { busy = m->busy(); });
    g_why = busy ? m->id() : "waiting for the player";
    g_busy = busy ? busy : "";
    return busy != nullptr;
  }
  g_busy = "";
  if (screens::camp_open()) { g_why = "camp, between screens"; return true; }   // between the root and a submenu
  if (auto* s = screens::animating()) { g_why = s->id(); return true; }
  g_why = "no menu";
  return false;
}

static float read_scale(UObject* w) {
  auto p = call_static("GameplayStatics", "GetGlobalTimeDilation", [w](Params& p) { p.set<UObject*>("WorldContextObject", w); });
  return p.fn ? p.ret<float>() : -1.f;
}
static void write_scale(UObject* w, float v) {
  call_static("GameplayStatics", "SetGlobalTimeDilation", [w, v](Params& p) {
    p.set<UObject*>("WorldContextObject", w);
    p.set<float>("TimeDilation", v);
  });
}

// The characters on screen (Igor at the fusion table, the camp's party model) keep the game's own time: their looping
// idles carry sounds (Igor's cards), which a sped world played many times a second (the user's report, 2026-11-17).
// Each Character's CustomTimeDilation is 1 / scale while the scale is on, one spawned meanwhile included; given back
// unless the game set its own.
static void keep_characters(float scale) {
  static const int chars = watch::want("Character", true);
  for (UObject* a : watch::all(chars)) {
    float* t = field<float>(a, "CustomTimeDilation");
    if (!t || std::fabs(*t - 1.f) >= 0.001f) continue;   // ours already, or the game's own
    *t = 1.f / scale;
    g_kept.push_back(WeakObj::of(a));
  }
}
static void free_characters(float scale) {
  for (auto& k : g_kept)
    if (UObject* a = k.resolve())
      if (float* t = field<float>(a, "CustomTimeDilation"); t && std::fabs(*t - 1.f / scale) < 0.001f) *t = 1.f;
  g_kept.clear();
}

static void release(UObject* w, const char* why) {
  if (!g_applied) return;
  g_applied = false;
  free_characters(g_given);
  float now = w ? read_scale(w) : -1.f;
  // Only our own value is taken back: one the game set meanwhile is the game's.
  if (w && std::fabs(now - g_given) < 0.01f) write_scale(w, g_before);
  log::writef("menuspeed: off ({}), the game's {:.2f} back", why, g_before);
}

void tick() {
  UObject* w = gworld();
  float want = scale_wanted();
  bool menu = menu_up();
  if (!w) { g_applied = false; g_kept.clear(); return; }
  if (g_applied) {
    float now = read_scale(w);
    if (std::fabs(now - g_given) >= 0.01f) {   // the game changed it: its value stands
      g_applied = false;
      free_characters(g_given);
      log::writef("menuspeed: the game set {:.2f}, left to it", now);
      return;
    }
    if (!menu || want <= 1.f) { release(w, g_why); return; }
    if (std::fabs(want - g_given) >= 0.01f) { free_characters(g_given); write_scale(w, want); g_given = read_scale(w); }
    keep_characters(g_given);
    return;
  }
  if (!menu || want <= 1.f) return;
  float before = read_scale(w);
  // Only over the game's normal time: a slowed or sped world (a battle's own dilation) is the game's.
  if (before < 0 || std::fabs(before - 1.f) >= 0.01f) return;
  g_before = before;
  write_scale(w, want);
  g_given = read_scale(w);
  g_applied = true;
  keep_characters(g_given);
  log::writef("menuspeed: on ({}{}{}), {:.0f} times", g_why, *g_busy ? ", " : "", g_busy, g_given);
}

void shutdown() { release(gworld(), "unload"); }

void install() {
  install_choice_ticks();
  dev::route("/menuspeed", [](const dev::Request& r, int&) {
    std::string s = dev::arg(r, "scale");
    return dev::on_game([s] {
      if (!s.empty()) g_dev_scale = (float)atof(s.c_str());
      UObject* w = gworld();
      auto clock = [w](const char* fn) {
        auto p = call_static("GameplayStatics", fn, [w](Params& p) { p.set<UObject*>("WorldContextObject", w); });
        return p.fn ? p.ret<float>() : -1.f;
      };
      return std::format("scale wanted {:.2f} (dev {:.2f}), applied {}, world {:.2f}, menu: {}, characters kept {}\n"
                         "clocks: game {:.3f} real {:.3f} unpaused {:.3f}, frame {}\n",
                         scale_wanted(), g_dev_scale, g_applied, w ? read_scale(w) : -1.f, g_why, g_kept.size(),
                         w ? clock("GetTimeSeconds") : -1.f, w ? clock("GetRealTimeSeconds") : -1.f,
                         w ? clock("GetUnpausedTimeSeconds") : -1.f, hooks::frame());
    });
  }, "?scale=N overrides the menu speed setting (0: the setting); the world's time scale and why");
}
}  // namespace p3a::menuspeed
