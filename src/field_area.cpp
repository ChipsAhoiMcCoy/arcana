// Where the hero is: the field area's name, its ids, the Tartarus floor, and the announcement on arrival.
// Read here:
//  - The hit-name tables (DT_FldDailyHitName, DT_FldDungeonHitName) name each field area at row
//    KIN_<major-100, 3 digits><minor, 3 digits>00 (KIN_00510100 = "Iwatodai Station" = field 105 area 101, verified
//    2026-10-27). The field's ids are in its hit actors' level names (LV_F102_121_Hit = field 102, area 121).
//  - The place banner (bottom left on arrival: "Lounge", "Hallway", "Thebel") is AUIAccessInfoDraw's: its task state
//    +0x294, its text the FString at +0x968 (2026-11-03; a DT_FldPlaceName row, finer than the hit-name table's
//    area), +0xA10 set when it shows a floor number and that number at +0xA14 (drawn as a sprite).
//  - In Episode Aigis' dungeons the banner's number is a basement ("<block> B1"): the field is a dungeon (+0xE85,
//    FUN_1411ae110) and the story is Episode Aigis, so the draw (FUN_14141ff30) takes its other number sprite and lays
//    it out per block (+0xA18 the block, 1 the first; +0x10D0 the blocks' layouts). +0xA14 counts from the block's
//    door (FUN_14a8b5d00 fills +0xA00..+0xA18 from GetFieldNowPlaceNameParam), not the dungeon's floor.
//  - AFldDungeonControlActor: +0x2A0 the dungeon (299 = Tartarus, 499 = Episode Aigis' Abyss of Time), +0x2A4 the
//    floor (the dungeon's own count: Abyss floor 2 is the first block's B1).
#include "core/area_text.h"
#include "core/lang.h"
#include "poi_internal.h"
#include "floors.h"
#include "core/strings.h"
#include "core/text_clean.h"
#include "core/units.h"
#include "dat.h"
#include "gametext.h"
#include "seh.h"
#include "ue/scan.h"
#include "speech.h"
#include "stats.h"
#include "world.h"
#include <algorithm>
#include <cstdio>
#include <format>
#include <map>

namespace p3a::poi {
using namespace ue;

static std::string g_banner;   // the place banner's text
static int g_banner_floor = 0;  // its floor number, 0 when it shows none
static bool g_banner_basement = false;   // the number is a basement (Episode Aigis' dungeons: "<block> B1")
static bool g_banner_moving = false;   // between places: the banner is not the new place's yet
static void banner_tick() {
  static const int id = watch::want("UIAccessInfoDraw");
  uint8_t* a = (uint8_t*)watch::get(id);
  g_banner_moving = false;
  if (!a || !ue::known_build()) return;   // the offsets below are this build's: on another one there is no banner
  std::string b;
  int floor = 0;
  // Its state +0x294 on arrival: 13 leaving, 14 loading, 1 the new place (the floor is written first), 2 showing the
  // banner, 3 settled. Read in 2 and 3 only, once the name and the floor agree (2026-11-03, the dorm's stairs).
  // The new field's hero appears while it is still 14 with the old place's text ("Port Island Station, Paulownia
  // Mall" before "Port Island Station", 2026-11-03): until 2 the hero is between places.
  // State 1 is not only an arrival's: the travel list (LB / M) runs 3 -> 1 -> 5 opening -> 6 open -> 7 closing -> 3
  // with the same place (2026-11-16: read as a move, it cleared the banner and said the area on opening and closing).
  // So 1 is between places only after the leaving states (13, 14), or on a new actor (a field loaded), until 2 or 3.
  static WeakObj seen;
  static bool leaving = false;
  if (!(WeakObj::of((UObject*)a) == seen)) { seen = WeakObj::of((UObject*)a); leaving = true; }
  int st = 0;
  guarded([&] { st = *(int32_t*)(a + 0x294); });
  if (st == 13 || st == 14) leaving = true;
  else if (st == 2 || st == 3) leaving = false;
  g_banner_moving = st == 13 || st == 14 || (st == 1 && leaving);
  if (g_banner_moving) { g_banner.clear(); g_banner_floor = 0; }
  if (st != 2 && st != 3) return;
  // +0xA10 set: the banner shows a floor number, +0xA14 (the dorm's 2F and 3F read 2 and 3).
  bool basement = false;
  guarded([&] {
    b = core::clean_text(to_utf8(*(FString*)(a + 0x968)));
    if (*(int32_t*)(a + 0xA10)) floor = *(int32_t*)(a + 0xA14);
    basement = *(uint8_t*)(a + 0xE85) != 0;
  });
  basement = basement && dat::astrea();
  if (!core::has_words(b)) return;
  // A place the game's name table has no row for gets its placeholder, "場所不明" ("unknown place") in every language
  // (FUN_1411adef0's default, the UTF-16 string at exe+0x42B7538, this build's): no name, the table's alone is said
  // (Paulownia Mall's fountain square in the Dark Hour said "Fountain Square, 場所不明", 2026-11-28).
  static const std::string placeholder = [] {
    std::string s;
    if (ue::known_build()) guarded([&] { s = to_utf8((const char16_t*)(scan::exe_base() + 0x42B7538)); });
    return s;
  }();
  if (!placeholder.empty() && b == placeholder) { g_banner.clear(); g_banner_floor = 0; return; }
  g_banner = b;
  g_banner_floor = floor > 0 && floor < 100 ? floor : 0;
  g_banner_basement = basement;
}
bool area_ids(int& major, int& minor) {
  std::map<std::pair<int, int>, int> votes;
  // The field ids come from the hit actors' level names (LV_F102_121_Hit = field 102, area 121): mMajorID_/mMinorID_
  // name the area only for exits (a room's furniture carries script ids there, e.g. 1/5).
  for (UObject* a : live("FldHitActor")) {
    if (!world::actor_visible_level(a)) continue;
    std::string lvl = name_of(outer_of(outer_of(a)));
    int ma = 0, mi = 0;
    if (sscanf(lvl.c_str(), "LV_F%d_%d", &ma, &mi) == 2 && ma >= 100) ++votes[{ma, mi}];
  }
  if (votes.empty()) return false;
  auto best = std::max_element(votes.begin(), votes.end(), [](auto& a, auto& b) { return a.second < b.second; })->first;
  major = best.first; minor = best.second;
  return true;
}

int banner_floor() { return g_banner_floor; }

// The dungeon floor the hero is on and its dungeon (299 Tartarus, 499 the Abyss of Time), else 0. Tartarus 264 is its
// tutorial floor's design id; the Abyss runs to 154 (its arena), its tutorial floor is 202 (a design id too).
static int dungeon_floor(int& dungeon) {
  static const int dcid = watch::want("FldDungeonControlActor");
  UObject* dc = watch::get(dcid);
  dungeon = 0;
  if (!dc || !ue::known_build()) return 0;   // this build's offsets
  int32_t d = 0, floor = 0;
  guarded([&] { int32_t* f = (int32_t*)((uint8_t*)dc + 0x2A0); d = f[0]; floor = f[1]; });
  if (d != 299 && d != 499) return 0;
  dungeon = d;
  return floor >= 1 && floor < 264 ? floor : 0;
}

int tartarus_floor() { int dungeon = 0; return dungeon_floor(dungeon); }

static std::string area_name_now();
// A shop or another screen with its own small set (the weapon shop's LV_F103_119, which no table names) hides the
// hero: the place is still the one the hero walked in from, the last name read while the hero was there.
std::string area_name() {
  static std::string last;
  std::string a = area_name_now();
  // A battle keeps the field's hero but loads its own stage: a place named by its banner alone (Episode Aigis'
  // floors) read "Unknown area" on the status key at the battle's results (2026-12-06). The battle is where the hero
  // last stood.
  static const int battle = watch::want("BtlCoreComponent");
  if (a == strings::kUnknownArea && !last.empty() && watch::get(battle)) return last;
  if (world::player()) { if (a != strings::kUnknownArea) last = a; return a; }
  if (a != strings::kUnknownArea || last.empty()) return a;
  // Only while a field's set is loaded (none at the title: the last place is another game's). The shop's set has no
  // hit actors (area_ids finds none): its streamed levels name it (LV_F103_119_001_BG).
  for (auto& l : world::visible_levels()) {
    int ma = 0, mi = 0;
    if (sscanf(l.c_str(), "LV_F%d_%d", &ma, &mi) == 2 && ma >= 100) return last;
  }
  return a;
}

// The banner's number: a floor ("Hotel Hallway 2F"), but a depth in meters in the August full moon's underground base
// (field 305: "Underground 33M", its exits "17m Underground"), said there as "Underground, 33 meters".
// In Episode Aigis' dungeons a basement ("<block> B1"), counted from the block's door.
static std::string banner_level(int major) {
  if (g_banner_basement) return strings::fmt(strings::kBasementN, g_banner_floor);
  return major == 305 ? core::meters((float)g_banner_floor) : std::format("{} {}", strings::kFloor, g_banner_floor);
}

// Episode Aigis' dorm and mall (122, 123) have no rows of their own: the base fields' rows name them.
std::string area_name_of(int major, int minor) {
  std::string row = std::format("KIN_{:03}{:03}00", core::area::canonical(major) - 100, minor);
  for (const char* table : {"DT_FldDailyHitName", "DT_FldDungeonHitName"}) {
    UObject* t = gametext::table(table);
    if (uint8_t* r = t ? datatable_find(t, row) : nullptr) {
      std::string s = core::clean_text(to_utf8(*(FString*)(r + offset_of(datatable_struct(t), "Name"))));
      if (!s.empty()) return s;
    }
  }
  return {};
}

static std::string area_name_now() {
  banner_tick();
  int major = 0, minor = 0;
  if (area_ids(major, minor)) {
    std::string row = std::format("KIN_{:03}{:03}00", core::area::canonical(major) - 100, minor);
    for (const char* table : {"DT_FldDailyHitName", "DT_FldDungeonHitName"}) {
      UObject* t = gametext::table(table);
      if (uint8_t* r = t ? datatable_find(t, row) : nullptr) {
        std::string s = to_utf8(*(FString*)(r + offset_of(datatable_struct(t), "Name")));
        // The banner names the part of it the hero is in ("Iwatodai Dorm, Lounge") when that says more.
        if (!s.empty() && !g_banner.empty() && s.find(g_banner) == std::string::npos && g_banner.find(s) == std::string::npos)
          return s + ", " + g_banner + (g_banner_floor ? ", " + banner_level(major) : "");
        // The banner's floor number even when its name is the table's (the 7/7 hotel: "Hotel Hallway 2F" was said as
        // "Hotel Hallway" on every floor, 2026-11-24).
        if (!s.empty()) return g_banner_floor ? s + ", " + banner_level(major) : s;
      }
    }
  }
  // Places the tables do not name (Tartarus): the game's own area banner, bottom left (FontDrawEx, y ~910); the
  // floor number beside it is a sprite: AFldDungeonControlActor +0x2A0 is the dungeon (299 = Tartarus) and +0x2A4
  // the floor (2 and 3 on 2F and 3F, 2026-10-27; the tutorial floor read 264, its design id).
  // The Abyss of Time (499) is named by its banner alone: the block and its basement (banner_level).
  int dungeon = 0;
  int floor = dungeon_floor(dungeon);
  bool tartarus = floor > 0 && dungeon == 299;
  if (g_banner.empty() && !tartarus) return strings::kUnknownArea.c_str();
  // On a floor the last banner can still be the entrance's ("Tartarus: Entrance, floor 2", 2026-10-28): the
  // floor's own banner (the block, "Thebel") comes a moment after the floor is announced.
  bool stale = tartarus && core::lang::names_place(g_banner, "Tartarus: Entrance");
  std::string name = g_banner.empty() || stale ? strings::kTartarus.c_str() : g_banner;
  if (tartarus) name += std::format(", {} {}", strings::kFloor, floor);
  // Another place the tables do not name, with the banner's floor number (the 7/7 hotel's "Hotel Hallway 2F" was
  // said as "Hotel Hallway" on every floor, 2026-11-24).
  else if (g_banner_floor) name += ", " + banner_level(major);
  return name;
}

// The arrival's state, kept for arrival_pending: the hero last seen and whether its area is still to be said.
static WeakObj g_hero_seen;
static bool g_arrival_due = false;
static bool g_arrival_waiting = false;   // due, and the name is coming (between places, or known and not said yet)

bool arrival_pending() {
  UObject* hero = world::player();
  if (hero && !(WeakObj::of(hero) == g_hero_seen)) return true;   // a field loaded: arrival_tick has not seen it yet
  return g_arrival_waiting;
}

// Speak the area when it changes (the game shows it as a banner on arrival).
void arrival_tick() {
  // The area is said on arrival: when the hero is a new actor (a field loaded) or the place banner changes (the game
  // sets it on every arrival, a floor or room of the same field included); until the hit actors that name it have
  // loaded it is looked up again each tick.
  static std::string spoken, banner_seen;
  WeakObj& hero_seen = g_hero_seen;
  bool& due = g_arrival_due;
  // The floor alone changed, the place and the field staying (the stairs of the Strip Mall, Paulownia Mall or Club
  // Escapade walked up or down): only the floor is said ("Floor 2"), not the whole place again. The floor is the
  // field's part (floors::part), which the stairs' script sets before it changes the banner: the banner itself shows
  // no number on some ground floors (Paulownia Mall's), where coming down said the place's whole name.
  static std::string banner_said;
  static int part_said = 0;
  static bool fresh = true;   // a field loaded since the last line
  UObject* hero = world::player();
  if (!hero) return;   // a menu or scene hides the hero for a moment: not an arrival
  banner_tick();
  std::string key = g_banner + "|" + std::to_string(g_banner_floor);
  if (!(WeakObj::of(hero) == hero_seen)) { hero_seen = WeakObj::of(hero); spoken.clear(); due = true; fresh = true; }   // a field loaded: said again
  if (key != banner_seen) { banner_seen = key; due = true; }
  g_arrival_waiting = due;
  if (!due || g_banner_moving) return;
  std::string a = area_name();
  // A place nothing names keeps it due, but no line is coming for it now: the mail is not held for it.
  if (a == strings::kUnknownArea) { g_arrival_waiting = false; return; }
  due = false;
  g_arrival_waiting = false;
  if (a == spoken) return;
  spoken = a;
  const int part = floors::part();
  const bool floor_only = !fresh && g_banner == banner_said && part > 0 && part_said > 0 && part != part_said;
  banner_said = g_banner;
  part_said = part;
  fresh = false;
  int major = 0, minor = 0;
  if (floor_only && area_ids(major, minor) && major != 305) a = std::format("{} {}", strings::kFloorTitle, part);
  // Mail the game delivered as the field loaded is said with the place, not before it (stats.cpp mail_tick).
  if (stats::take_new_mail()) a = std::format("{}. {}", a, strings::kNewMail);
  speech::speak(a, speech::Callout);
}
}  // namespace p3a::poi
