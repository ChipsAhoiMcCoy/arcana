// UGlobalWork +0x1B0: FDatUnitWork[13] (0x2B4 each, by character id 0..12, 11 and 12 Episode Aigis's; the next
// block starts at +0x24D4): +0x8 ID, +0xC HP, +0x10 SP, +0x1C level, +0x20 EXP (p3rpc.nativetypes). Maximum HP
// and SP are computed, not stored: BtlDataBaseComponent.GetUnitMaxHP/SP's natives load the battle unit's
// FDatUnitWork (+0x328) and tail-call the routines that compute them from a unit work; those are found through
// the UFunctions' Func pointers (UFunction +0xD8), so a patch that moves them keeps working. The hero's
// entered first name is UTF-8 at UGlobalWork +0xC728 (measured 2026-10-28).
#include "party.h"
#include "core/strings.h"
#include "dat.h"
#include "devserver.h"
#include "hooks.h"
#include "log.h"
#include "screens/screen.h"
#include "speech.h"
#include "seh.h"
#include "ue/ue.h"
#include "watch.h"
#include "world.h"
#include <windows.h>
#include <algorithm>
#include <format>

namespace p3a::party {
using namespace ue;

using UnitCalc_t = int (*)(const uint8_t* unit);
static UnitCalc_t g_max_hp, g_max_sp;

// From the object watcher: a class's first lookup is filled by a sweep, so an instance made before then is found.
uint8_t* global_work() {
  static const int id = watch::want("GlobalWork");
  return (uint8_t*)watch::get(id);
}

Params gwork(const char* fn) { return call_static("GlobalWorkBpLib", fn); }
Params gwork(const char* fn, int index) {
  return call_static("GlobalWorkBpLib", fn, [index](Params& p) { p.set<int32_t>("Index", index); });
}

uint8_t* unit_work(int id) {
  uint8_t* g = global_work();
  return g && id >= 1 && id <= 12 ? g + 0x1B0 + 0x2B4 * id : nullptr;   // 11 Metis, 12 Aigis (Episode Aigis)
}

// The story's hero: AstreaFuncLib.GetCurrentEpisodeHero (12, Aigis, in Episode Aigis; else 1), once a frame.
int leader() {
  static uint64_t frame = ~0ull;
  static int id = 1;
  if (hooks::frame() == frame) return id;
  frame = hooks::frame();
  Params p = call_static("AstreaFuncLib", "GetCurrentEpisodeHero");
  int v = p.fn ? p.ret<int32_t>() : 1;
  return id = v >= 1 && v <= 12 ? v : 1;
}

// A GetUnitMax* exec thunk calls the native `mov rcx, [rdx+0x328]; jmp <routine>`: follow it to the routine.
static UnitCalc_t resolve(const char* fn_name) {
  UClass* c = find_class("BtlDataBaseComponent");
  UFunction* f = c ? find_function(c, fn_name) : nullptr;
  if (!f) return nullptr;
  uint8_t* thunk = *(uint8_t**)((uint8_t*)f + 0xD8);
  UnitCalc_t out = nullptr;
  guarded([&] {
    for (int i = 0; i < 0xA0 && !out; ++i) {
      if (thunk[i] != 0xE8) continue;
      uint8_t* t = thunk + i + 5 + *(int32_t*)(thunk + i + 1);
      if (t[0] == 0x48 && t[1] == 0x8B && t[2] == 0x8A && *(int32_t*)(t + 3) == 0x328 && t[7] == 0xE9)
        out = (UnitCalc_t)(t + 12 + *(int32_t*)(t + 8));
    }
  });
  return out;
}

std::string name(int id) {
  if (id == 1) {
    uint8_t* g = global_work();
    std::string s;
    if (g) guarded([&] { const char* p = (const char*)g + 0xC728; size_t n = strnlen(p, 32); if (n < 32) s.assign(p, n); });
    if (!s.empty()) { s[0] = (char)toupper((unsigned char)s[0]); return s; }
  }
  static const int table_id = watch::want("DatPlayerFirstNameTable", true);
  UObject* t = dat::find(table_id, "DatPlayerFirstNameDataAsset");   // Episode Aigis has its own copy
  TableRows rows = table_rows(t);
  if (!rows) return {};
  int id_off = offset_of(rows.row, "mPlayerID"), name_off = offset_of(rows.row, "mName");
  for (int i = 0; i < rows.num; ++i) {
    uint8_t* r = rows.at(i);
    if (*(int32_t*)(r + id_off) == id) return text(*(FText*)(r + name_off));   // FDatPlayerNameOne.mName is an FText
  }
  return {};
}

bool member(int id, Member& m) {
  uint8_t* u = unit_work(id);
  if (!u) return false;
  bool ok = guarded([&] {
    m.id = id;
    m.hp = *(int32_t*)(u + 0xC);
    m.sp = *(int32_t*)(u + 0x10);
    // The hero's level is the unit's own; the others' is their Persona's (what the max HP routine reads too):
    // FDatUnitPersona at +0x48, u16 equipped index, entries of 0x30 from +4 with the level at +4.
    m.level = *(int16_t*)(u + 0x1C);
    if (id != leader()) { uint16_t eq = *(uint16_t*)(u + 0x48); m.level = eq < 12 ? *(uint16_t*)(u + 0x48 + 4 + 0x30 * eq + 4) : 0; }
    m.exp = *(int32_t*)(u + 0x20);
    m.max_hp = g_max_hp ? g_max_hp(u) : 0;
    m.max_sp = g_max_sp ? g_max_sp(u) : 0;
  });
  if (!ok || m.level <= 0) return false;
  m.name = name(id);
  return true;
}

std::vector<int> ids() {
  std::vector<int> out;
  for (int i = 0; i < 4; ++i) {
    Params p = gwork("GWorkGetPartyID", i);
    if (!p.fn) break;
    if (int id = p.ret<int32_t>(); id > 0) out.push_back(id);
  }
  return out;
}

std::vector<Member> members() {
  std::vector<Member> out;
  for (int id : ids())
    if (Member m; member(id, m)) out.push_back(m);
  return out;
}

const uint8_t* persona_entry(int id) {
  uint8_t* u = unit_work(id);
  const uint8_t* e = nullptr;
  if (u) guarded([&] { uint16_t eq = *(uint16_t*)(u + 0x48); if (eq < 12) e = u + 0x48 + 4 + 0x30 * eq; });
  return e;
}

std::string line(const Member& m, bool level) {
  std::string s = level ? std::format("{}, {} {}", m.name, strings::kLevel, m.level) : m.name;
  s += m.max_hp > 0 ? std::format(", {} {}", strings::kHP, strings::of(m.hp, m.max_hp)) : std::format(", {} {}", strings::kHP, m.hp);
  s += m.max_sp > 0 ? std::format(", {} {}", strings::kSP, strings::of(m.sp, m.max_sp)) : std::format(", {} {}", strings::kSP, m.sp);
  return s;
}

std::vector<std::string> summary_parts() {
  std::vector<std::string> out;
  for (auto& m : members()) out.push_back(line(m));
  if (out.empty()) out.push_back(strings::kNoParty.c_str());
  // The navigator outside the party: her SP pays for Jamming, Sylphid Aura and the rest of her support in Tartarus,
  // and the game shows it beside her menu (Fuuka's "SP 248", 9/5, 2026-11-24).
  else if (int nav = navigator(); joined(nav)) {
    auto in = ids();
    if (std::find(in.begin(), in.end(), nav) == in.end())
      if (Member m; member(nav, m)) out.push_back(std::format("{}, {}, {} {}", m.name, strings::kNavigator, strings::kSP, m.max_sp > 0 ? strings::of(m.sp, m.max_sp) : std::to_string(m.sp)));
  }
  return out;
}
std::string summary() {
  std::string out;
  for (auto& p : summary_parts()) out += (out.empty() ? "" : ". ") + p;
  return out;
}

static void support_tick();   // the support panel (below)
void tick() {
  support_tick();
  static std::vector<Member> prev;
  // A battle or the camp speaks its own numbers, and a save loading is not news: take the new values silently. So is
  // the story's own healing: after the first battle the SP it used came back as the scene moved to the infirmary a
  // week later, and was read out between its lines ("Test, SP 41 of 41", 2026-10-29). What is news happens with the
  // hero in the field outside a scene: Auto-Recover in Tartarus, the entrance clock, an item.
  static const int battle = watch::want("BtlCoreComponent");
  bool usual = watch::get(battle) || screens::current() || screens::loading();
  // No hero and no battle (the title, a save loading): the party's units are not the game's yet. The game's max HP
  // routine faulted on them at Episode Aigis's title (P3R.exe+0x1201aa3, 2026-12-06); nothing is news there anyway.
  if (!world::player() && !watch::get(battle)) { prev.clear(); return; }
  bool story = !world::player() || world::scene_playing();
  auto cur = members();
  // A game over is not news either: with the hero down the game stands the fallen allies up at 1 HP for the retry,
  // and the battle is already gone ("Yukari, HP 1 of 94" before the poem, 2026-11-10).
  bool wiped = false;
  const int hero = leader();
  for (auto& m : cur) if (m.id == hero && m.hp == 0) wiped = true;
  for (auto& p : prev) if (p.id == hero && p.hp == 0) wiped = true;
  bool quiet = usual || story || wiped;
  if (!quiet)
    for (auto& m : cur)
      for (auto& p : prev)
        if (p.id == m.id && (p.hp != m.hp || p.sp != m.sp) && p.level == m.level) {
          std::string s = m.name;
          if (p.hp != m.hp) s += std::format(", {} {}", strings::kHP, strings::of(m.hp, m.max_hp));
          if (p.sp != m.sp) s += std::format(", {} {}", strings::kSP, strings::of(m.sp, m.max_sp));
          speech::speak(s, speech::Callout);
        }
  if (story && !usual && !prev.empty())   // logged: a change the story made, not a battle's
    for (auto& m : cur)
      for (auto& p : prev)
        if (p.id == m.id && (p.hp != m.hp || p.sp != m.sp)) {
          log::writef("party: {} HP {} -> {}, SP {} -> {} taken quietly (player {}, scene {})", m.name, p.hp, m.hp, p.sp, m.sp,
                      world::player() != nullptr, world::scene_playing());
        }
  prev = cur;
}

// The support party panel: Fuuka's support talk in Tartarus (BF_FldSupport_Tactics SUB_FUKA_SKILL) shows every
// member's HP and SP and her own SP beside her skill list, and the choice list under it says her SP after its first
// answer (msg.cpp). The panel (AUIMiscSupportPartyPanel, one actor in the persistent level that outlives each
// talk) keeps its task state at +0x294: 1 opening, 3 up, 4 closing, 5 closed (seen 2026-11-29). The game opens it
// with her list (in the frame the list is first read, each time the list comes back) and hides it when the list
// closes; it alone says when the party is on screen. The script's OPEN_SUPPORT_PARTY_PANEL and
// CLOSE_SUPPORT_PARTY_PANEL are one empty handler (exe+0x1535e80, it only returns): a hook on it ran for both, so the
// close after a skill marked the panel as coming, and the next choice anywhere read the whole party (v0.8.1's
// reports, "Let's go! 1 of 2" with everyone's HP and SP; seen live 2026-11-30).
static int g_panel = -1, g_panel_state = -1;
static int panel_state() {   // -1: no panel yet (the first open after a load spawns it)
  auto* a = g_panel >= 0 ? (uint8_t*)watch::get(g_panel) : nullptr;
  int state = -1;
  if (a) guarded([&] { state = *(int32_t*)(a + 0x294); });
  return state;
}
static bool panel_up(int state) { return state >= 1 && state <= 3; }
static void support_tick() {
  if (int state = panel_state(); state != g_panel_state) {
    log::writef("party: support panel state {} -> {}", g_panel_state, state);
    g_panel_state = state;
  }
}
// Only the navigator's SP, which pays for the skills listed (each with its cost): the whole party before her skills
// was too long to sit through on every opening (the user, 2026-12-08). Shift+Apostrophe still reads it all.
std::string support_panel_line() {
  if (screens::loading() || !panel_up(panel_state())) return {};
  int nav = navigator();
  Member m;
  if (!joined(nav) || !member(nav, m)) return {};
  return std::format("{}, {}, {} {}", m.name, strings::kNavigator, strings::kSP, m.max_sp > 0 ? strings::of(m.sp, m.max_sp) : std::to_string(m.sp));
}

void install() {
  // Wanted before the first tick, so that tick's one sweep fills them with every other class's.
  watch::want("GlobalWork");
  g_panel = watch::want("UIMiscSupportPartyPanel");
  watch::want("DatPlayerFirstNameTable", true);
  g_max_hp = resolve("GetUnitMaxHP");
  g_max_sp = resolve("GetUnitMaxSP");
  log::writef("party: max HP routine {}, max SP routine {}", (void*)g_max_hp, (void*)g_max_sp);
  dev::route("/party", [](const dev::Request&, int&) {
    return dev::on_game([] {
      std::string s = summary() + std::format("\nsupport panel: state {}, party line {}\nids:", panel_state(), !support_panel_line().empty());
      for (int id : ids()) s += std::format(" {}", id);
      // The unit's address: /ue/poke?addr=..&off=0xC (HP) or 0x10 (SP) sets a member's HP or SP for a test.
      for (int id = 1; id <= 12; ++id)
        s += std::format("\n{} {}{} unit={}", id, name(id), joined(id) ? "" : " (not joined)", (void*)unit_work(id));
      return s + "\n";
    });
  }, "the party: level, HP and SP of each member, its ids, every character id's name, who has not joined, its unit address");
}
// Episode Aigis: Metis (11) has no join flag of her own (flag 0x3FFFFFFF + 11 is another flag).
bool joined(int id) {
  if (id == leader()) return true;
  if (id >= 2 && id <= 10) return flag(0x3FFFFFFF + id);
  return id == 11 && dat::astrea();
}
// The game keeps no navigator id: Mitsuru navigates until Fuuka joins (p3rpc.slplus reads the same flags).
int navigator() { return joined(6) ? 6 : 5; }
bool flag(int id) {
  if (!id) return false;
  Params p = gwork("GWorkFlagChkValue", id);
  uint8_t* v = p.fn ? p.at<uint8_t>("OnOff") : nullptr;
  return v && enum_name(prop_inner_object(find_prop(p.fn, "OnOff")), *v) == "On";
}
}  // namespace p3a::party
