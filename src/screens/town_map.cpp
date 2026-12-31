// The town map ("Go Elsewhere"): open while the innermost pause is TownMap. The selected destination is
// AUITownMapActor +0x3998, in the order of DT_TownMapParamTable's positions (School, Dormitory, Paulownia Mall,
// Port Island, Iwatodai, Naganaki; measured 2026-10-27 by moving the cursor). The destination labels are sprites,
// so their names are the mod's (strings::kTownMapPlaces).
// A bespoke menu: the open destinations as a list in screen order (top to bottom, then left to right); A/D and the
// stick still move on the map, and the list follows. The game's own move
// (exe+0x1457ee0) picks a neighbour from the destinations' screen positions (+0x3950, an FVector each: School
// 1353,489, Dorm 250,198, Mall 1100,250, Port Island 1000,700, Iwatodai 600,195, Shrine 839,200), writes the cursor,
// then exe+0x144df60(actor, true) plays the cursor sound and moves the marker; in town-info mode (F) it also refreshes
// the info (exe+0x14431c0) and blends the camera to m_pInfoCamera[cursor]. A destination is selectable when
// exe+0x120d970(sub1, i) and exe+0x120da10(sub2, i) agree (sub1 = exe+0x122ab40(), sub2 = exe+0x122abb0()).
// The map opens with the cursor on the place the hero is in, and the list starts there.
#include "screens/menu.h"
#include "screens/util.h"
#include "screens/camp.h"
#include "bmdfile.h"
#include "core/reading_order.h"
#include "core/strings.h"
#include "core/travel_map.h"
#include "log.h"
#include "poi.h"
#include "seh.h"
#include "social.h"
#include "speech.h"
#include "world.h"
#include "core/text_clean.h"
#include "devserver.h"
#include "ue/scan.h"
#include <algorithm>
#include <vector>
#include <format>

namespace p3a::screens {
using namespace ue;

// Who is where in a town field now, as the town map's pins and town info show it. The game builds a destination's list
// with exe+0x11d8fc0(out, destination), from the field characters' own tables, the date and the time of day. `out`
// is five arrays, freed the way the game's caller (exe+0x14431c0) frees them: +0x00 the Social Links (0x20 each:
// arcana, rank, reversed, the name FString at +0x10; a maxed link has rank 10), +0x10 / +0x20 / +0x30 other
// characters by kind (0x18 each: the kind 1-3, the name FString at +0x8; kind 1 is a Linked Episode, the MaleQuest
// icon), +0x40 the requests (0x28 each: +0 0 a person with the Quest icon, 1 TargetOnly, 2 QuestHit; +0x8 an
// FString, +0x18 the character's name FString; FUN_1411dd8c0). The map's opening (FUN_141452a90) gives each pin its
// icons from the same call: a card where there is a link, "!" where there is a request, "!!" where there is a Linked
// Episode.
// The town map groups everyone at the destination. For the travel lists we also need each marker's map position,
// which that call discards. Follow its two layout walks (FUN_1411dcc20 and FUN_1411dd620), giving the same native
// filters a one-character view of each active layout. This keeps the game's availability checks, names and icons
// paired with their original positions even when several people share a floor or a name.
namespace {
using core::MapPoint;
using core::MapIcon;
using core::MapMarker;

// Both layout maps hold KIN_major_minor_time_event -> FFld[Cmm]NpcLayoutList (0x30 per map element).
// Their 0x90-byte entries have mFieldPartsID at +8 and mIconTran.Translation at +0x60. The minimap draw
// projects cm at 0.065 before zoom and screen offsets (FUN_141412610 selector, UIMiniMapDraw +0xee94).
struct Layout {
  int major, minor, time, event;
  TArray<uint8_t> entries;
};
struct Markers {
  TArray<uint8_t> groups[5]{};
  void release() {
    uintptr_t b = scan::exe_base();
    ((void (*)(void*))(b + 0xa789b0))(&groups[4]);
    for (int k = 3; k >= 1; --k) ((void (*)(void*))(b + 0x9fbee0))(&groups[k]);
    ((void (*)(void*))(b + 0x8d8330))(&groups[0]);
  }
};
static_assert(sizeof(Layout) == 0x20 && sizeof(Markers) == 0x50);
using Collect = void (*)(const Layout*, Markers*);

template<class F>
void visit_layout(const uint8_t* map, int major, int time, int event, Collect collect, F&& read) {
  auto* data = *(uint8_t* const*)map;
  int bits = *(const int32_t*)(map + 0x28);
  const uint32_t* flags = *(const uint32_t* const*)(map + 0x20);
  if (!flags) flags = (const uint32_t*)(map + 0x10);
  for (int i = 0; data && i < bits && i < 100000; ++i) {
    if (!(flags[i >> 5] & (1u << (i & 31)))) continue;
    auto& row = *(const Layout*)(data + i * 0x30 + 8);
    if (row.major != major || (row.time && row.time != time) || row.event != event) continue;
    auto a = row.entries;
    if (!a.data || a.num < 1 || a.num > a.max || a.num > 4096) continue;
    for (int j = 0; j < a.num; ++j) {
      uint8_t* e = a.data + j * 0x90;
      Layout one{major, row.minor, row.time, event, {e, 1, 1}};
      const auto& pos = *(const FVector*)(e + 0x60);
      MapPoint icon{major, row.minor, *(int32_t*)(e + 8), pos.x * 0.065f, pos.y * 0.065f};
      Markers markers;
      collect(&one, &markers);
      read(markers.groups, icon);
      markers.release();
    }
  }
}

std::vector<MapMarker> people_of(int major) {
  uintptr_t b = scan::exe_base();
  std::vector<MapMarker> ps;
  if (!ue::known_build()) return ps;   // this build's addresses
  bool ok = guarded([&] {
    auto* sub = (uint8_t*)((void* (*)())(b + 0x115eb00))();
    auto* cmm = sub ? *(uint8_t**)(sub + 0xA0) : nullptr;
    auto* npc = sub ? *(uint8_t**)(sub + 0xA8) : nullptr;
    void* cal = ((void* (*)(int))(b + 0x10511c0))(1);
    if (!cmm || !npc || !cal) return;
    // The time of day and the key-free event as exe+0x11d8fc0 reads them.
    uint8_t tod = ((uint8_t (*)(void*))(b + 0x104f720))(cal);
    int time = ((int (*)(uint8_t))(b + 0x11d9620))(tod);
    int event = 0;
    auto* fm = (uint8_t*)((void* (*)())(b + 0x11af780))();
    if (fm && ((bool (*)(void*))(b + 0x11afa50))(fm)) event = *(int32_t*)(fm + 0xB0);
    auto read = [&](const TArray<uint8_t>* out, MapPoint icon) {
      for (int k = 0; k < 5; ++k)
        for (int i = 0; i < out[k].num && i < 32; ++i)
          ps.push_back({static_cast<MapIcon>(k), {}, icon});
    };
    visit_layout(cmm, major, time, event, (Collect)(b + 0x11dcec0), read);
    visit_layout(npc, major, time, event, (Collect)(b + 0x11dd8c0), read);
  });
  if (!ok) { log::write("town_map: reading who is there faulted"); return {}; }
  return ps;
}

// Town Info draws the first four arrays of AUITownMapActor +0x5C8 in order (FUN_1414419a0).
// FUN_1414431c0 sorts these after collecting them. The fifth array marks requests on the pin only.
// Borrow the actor's data for this frame and copy the display names, never a hidden partner name.
std::string card_text(const Markers& data) {
  std::vector<MapMarker> cards;
  for (int k = 0; k < 4; ++k) {
    const auto& a = data.groups[k];
    for (int i = 0; a.data && i < a.num && i < 32; ++i) {
      auto* e = a.data + i * (k ? 0x18 : 0x20);
      std::string name = core::clean_text(to_utf8(*(FString*)(e + (k ? 8 : 0x10))));
      if (k == 0) {
        int arcana = *(int32_t*)e, rank = *(int32_t*)(e + 4);
        if (rank >= 10) name = strings::kRankMax + " " + name;
        if (e[8]) name += std::string(", ") + strings::kReversed;
        else if (rank < 10 && social::ready(arcana)) name += std::string(", ") + strings::kReadyToRankUp;
      }
      cards.push_back({static_cast<MapIcon>(k), std::move(name), {}});
    }
  }
  return core::town_people(cards);
}

}  // namespace

class TownMapScreen : public MenuScreen {
  Finder map_{"UITownMapActor"};
  static constexpr int kCount = 6;
  int read() {
    UObject* m = map_.get();
    if (!m) return -1;
    int c = *(int32_t*)((uint8_t*)m + 0x3998);
    return c >= 0 && c < kCount ? c : -1;
  }
  static const char* place(int c) { return c >= 0 && c < kCount ? strings::kTownMapPlaces[c] : strings::kTownMap; }
  // The open destinations in screen order, built once per visit.
  std::vector<int> order_;
  static bool selectable(int i) {
    uintptr_t b = scan::exe_base();
    bool ok = true;
    guarded([&] {
      void* s1 = ((void* (*)())(b + 0x122ab40))();
      void* s2 = ((void* (*)())(b + 0x122abb0))();
      if (s1 && !((bool (*)(void*, int))(b + 0x120d970))(s1, i)) ok = false;
      if (ok && s2 && !((bool (*)(void*, int))(b + 0x120da10))(s2, i)) ok = false;
    });
    return ok;
  }
  void build_order() {
    UObject* m = map_.get();
    if (!m) return;
    std::vector<core::Spot> ps;
    for (int i = 0; i < kCount; ++i) {
      auto* v = (float*)((uint8_t*)m + 0x3950 + i * 12);
      if (selectable(i)) ps.push_back({i, v[0], v[1]});
    }
    if (ps.empty()) return;
    // Rows: places within 80 px of the row's first (topmost) place share it, read left to right.
    ps = core::reading_order(std::move(ps), 80);
    order_.clear();
    std::string log_line;
    for (auto& p : ps) { order_.push_back(p.id); log_line += std::format(" {}({:.0f},{:.0f})", p.id, p.x, p.y); }
    log::writef("town_map: order{}", log_line);
    for (int i : order_) pins_[i] = core::map_icons(people_of(101 + i), core::MapView::Town);
  }
  std::string pins_[kCount];
  // F (town info): the destination's shops and places, as the game draws them (FUN_141447000). The rows are the
  // destination's FTownMapInfoTable rows (LocationNo) of the UDatTownMapInfo subsystem's m_aTownMapInfoList (the
  // actor copies them per destination to +0x568, exe+0x14433b0), drawn by CategoryNo 0 to 8, in table order within
  // one. A row's name is its TextLabel's Text in m_aNameList (the dorm's one row is "NONE", drawn as it is); it is
  // dimmed where exe+0x120e430(subsystem, row) says it is not open now (the row's Noon or Night for the time of day,
  // and its HideFlag). Read while the info is up (step 6). (+0x3EB4, once taken for the info's own step, is a 0-3
  // frame counter stepped every 0.1 s.)
  Finder dat_{"DatTownMapInfo"};
  std::string facilities(int dest) {
    UObject* dat = dat_.get();
    if (!dat) return {};
    TableRows rows = table_rows(dat, "m_aTownMapInfoList"), names = table_rows(dat, "m_aNameList");
    if (!rows || !names) return {};
    int loc = offset_of(rows.row, "LocationNo"), cat = offset_of(rows.row, "CategoryNo"),
        label = offset_of(rows.row, "TextLabel"), name_label = offset_of(names.row, "TextLabel"),
        text = offset_of(names.row, "Text");
    if (loc < 0 || cat < 0 || label < 0 || name_label < 0 || text < 0) return {};
    auto open = (bool (*)(void*, void*))(scan::exe_base() + 0x120e430);
    std::string s;
    guarded([&] {
      for (int c = 0; c < 9; ++c) {
        std::string group;
        for (int i = 0; i < rows.num; ++i) {
          uint8_t* r = rows.at(i);
          if (*(int32_t*)(r + loc) != dest || *(int32_t*)(r + cat) != c) continue;
          std::string want = to_utf8(*(FString*)(r + label)), n;
          for (int j = 0; j < names.num && n.empty(); ++j)
            if (to_utf8(*(FString*)(names.at(j) + name_label)) == want) n = core::clean_text(to_utf8(*(FString*)(names.at(j) + text)));
          if (n.empty()) continue;
          if (!open(dat, r)) n += std::string(" (") + strings::kUnavailable + ")";
          group += (group.empty() ? "" : ", ") + n;
        }
        // Each category under its heading, as the game draws them ("Shops", "Food & Café").
        if (!group.empty()) s += (s.empty() ? "" : ". ") + std::string(strings::kTownCategories[c]) + ": " + group;
      }
    });
    return s;
  }
  std::string town_info(int dest) {
    auto* actor = (uint8_t*)map_.get();
    if (!actor || !ue::known_build()) return {};
    // The game draws the Facility Guide only when all four card lists are empty.
    std::string s = card_text(*(const Markers*)(actor + 0x5c8));
    if (s.empty()) s = facilities(dest);
    if (s.empty()) return {};
    // The destination's description under its name: BMD_TownMapDetailText's message per destination
    // (TOWNMAP_DETAIL_TEXT_0..5, in DT_TownMapParamTable's order).
    auto f = bmdfile::load("BMD_TownMapDetailText");
    if (f && f->ok && dest < (int)f->dialogs.size() && !f->dialogs[dest].pages.empty())
      if (std::string d = bmdfile::text(f->dialogs[dest].pages[0]); !d.empty()) s += ". " + d;
    return s;
  }
  // Moves the game's cursor the way its own move does (see the top): the cursor, the town info and its camera.
  bool move_to(int to) {
    UObject* m = map_.get();
    if (!m || to == read()) return m != nullptr;
    bool info = step() == 6;   // town info is up (F): it follows the cursor
    uintptr_t b = scan::exe_base();
    auto* a = (uint8_t*)m;
    bool ok = guarded([&] {
      *(int32_t*)(a + 0x3998) = to;
      if (info) {
        ((void (*)(void*))(b + 0x14431c0))(a);
        UObject* cam = *(UObject**)(a + 0x500 + to * 8);
        UObject* pc = player_controller();
        if (cam && pc) {
          Params p(find_function(class_of(pc), "SetViewTargetWithBlend"));
          p.set<UObject*>("NewViewTarget", cam);
          p.set<float>("BlendTime", 0.3f);
          p.set<uint8_t>("BlendFunc", 2);
          p.set<float>("BlendExp", 0.7f);
          p.set<bool>("bLockOutgoing", true);
          call(pc, p);
        }
        *(float*)(a + 0x3ec0) = 0.3f;
      }
      ((void (*)(void*, bool))(b + 0x144df60))(a, true);
    });
    if (!ok) log::write("town_map: moving the cursor faulted");
    return true;
  }
  // AUITownMapActor +0x294 is its step: 4 the map, 5 the entrance list (a UILocationSelect: LocationListScreen),
  // 6 town info, then 11, 12, 13 and 14 within 160 ms of an entrance being confirmed (measured 2026-10-29).
  int step() { UObject* m = map_.get(); int s = 0; if (m) guarded([&] { s = *(int32_t*)((uint8_t*)m + 0x294); }); return s; }
  Mirror& map_list_ = mirror("town", [this] { int s = step(); return s == 4 || s == 6 ? read() : -1; });
  int info_dest_ = -1;
 public:
  TownMapScreen() {
    map_list_.set = [this](int i) { return move_to(i); };
    // Who the game puts at each destination now, as the map would say it (the map need not be open).
    static bool routed = false;
    if (!routed) {
      routed = true;
      dev::route("/townmap/people", [](const dev::Request&, int&) {
        return dev::on_game([] {
          if (!ue::known_build()) return std::string("unknown build");
          std::string s;
          for (int i = 0; i < kCount; ++i) {
            // The game's own count for the whole destination beside the mod's, area by area: they must agree.
            int game[5] = {}, mod[5] = {};
            std::string cards;
            guarded([&] {
              Markers out;
              ((Markers* (*)(Markers*, int))(scan::exe_base() + 0x11d8fc0))(&out, i);
              for (int k = 0; k < 5; ++k) game[k] = out.groups[k].num;
              // Diagnostics keep the request targets for cross-checks even though the player sees only a pin.
              cards = card_text(out);
              const auto& requests = out.groups[4];
              for (int j = 0; requests.data && j < requests.num && j < 32; ++j) {
                auto name = core::clean_text(to_utf8(*(FString*)(requests.data + j * 0x28 + 0x18)));
                if (!name.empty()) cards += (cards.empty() ? "" : "; ") + name;
              }
              out.release();
            });
            auto markers = people_of(101 + i);
            for (auto& p : markers) ++mod[(int)p.kind];
            s += std::format("{}: {} [game {}/{}/{}/{}/{}, mod {}/{}/{}/{}/{}]\n", place(i), cards, game[0], game[1],
                             game[2], game[3], game[4], mod[0], mod[1], mod[2], mod[3], mod[4]);
          }
          return s;
        });
      }, "who is at each town map destination now, with marker counts");
    }
    // FUN_141454640 case 4: the fade over the map (FUN_14108e800), what its confirm waits for; town info has none.
    map_list_.ready = [this] { int s = step(); return s == 6 || (s == 4 && ((int (*)())(scan::exe_base() + 0x108e800))() != 0); };
  }
  const char* id() const override { return "town_map"; }
  int priority() const override { return 15; }
  // EAppPauseType::TownMap; never in a dungeon (Tartarus raised it during the Fuuka rescue, 2026-10-28).
  // The area map (M where travel is closed) raises the same pause with the actor idle at step 0: only steps 4-6 are
  // the town map (it claimed the area map until 2026-10-30).
  bool active() override {
    if (pause_top() != 2 || !map_.get()) return false;
    int s = step();
    if (s < 4 || s > 6) return false;
    UObject* p = world::player();
    return !p || name_of(class_of(p)).find("DUNGEON") == std::string::npos;
  }
  bool holds_keys() override { int s = step(); return s == 4 || s == 6; }
  std::string title() override { return strings::kTownMap.c_str(); }
  void on_enter() override { order_.clear(); info_dest_ = -1; screens::set_keys(strings::kTownMapHelp); }
  void on_tick() override {
    if (order_.empty()) build_order();
    // A native move (stick or left/right) changes the actor before the navigator follows.
    // Let the destination speak first, then queue its panel once the mirror agrees.
    if (step() != 6) { info_dest_ = -1; return; }
    int dest = read();
    if (dest < 0 || focused_row("town") != dest || !map_list_.settled_on(dest)) {
      info_dest_ = -1;
      return;
    }
    if (dest == info_dest_) return;
    std::string info = town_info(dest);
    if (!info.empty()) { info_dest_ = dest; say(info, speech::Follow); }
  }
  void build(ui::GraphBuilder& b) override {
    b.begin_stop("town");
    for (int i : order_) {
      std::string l = place(i);
      auto v = game_item(map_list_, i, [l] { return l; });
      describe_with(v, [this, i] { return pins_[i]; });
      b.add_item(slot("town", i), v);
    }
    if (int c = read(); c >= 0) b.set_start(slot("town", c));
  }
};

std::unique_ptr<Screen> make_town_map() { return std::make_unique<TownMapScreen>(); }

// The town map is up: its pause (EAppPauseType::TownMap) on top and its actor past opening (+0x294: 4 the map, 5 the
// entrance list, 6 town info, 11-14 an entrance confirmed). The area map and Tartarus' map (M on a floor, a shortcut
// list: measured 2026-11-22) raise the same pause with the actor idle: step 0 before the town map was ever opened,
// 14 after (FUN_141454640: Cancel 7-10 and a confirmed entrance 11-13 both end at 14, which nothing leaves until the
// next open). Counting 14 as up took Tartarus' map for the town map after any trip on it, and read nothing.
static bool town_map_up(UObject* t) {
  if (!t || pause_top() != 2) return false;
  int s = 0;
  guarded([&] { s = *(int32_t*)((uint8_t*)t + 0x294); });
  return s >= 4 && s < 14;
}

// "Where should I go?": the town map's entrance list and the M key's own list in a daily area are both a
// UILocationSelect: m_aShortcutList (+0xD0) of FShortcutItem (0xF0: +0x8 the name FString,
// +0x18 mEnable), the cursor at +0x200 (never scrolls, wraps; a write is honoured, the bar animates to it).
// The M key's list belongs to AUIAccessInfoDraw (+0x338; its minimap +0x310), whose state +0x294 (previous +0x298) is
// 3 in the field, 5 opening, 6 open and taking input (FUN_141411ae0: confirm -> FUN_141430cf0 -> 7, 9 or 0xC; C -> 7;
// Tab zooms the map), 7 closing (measured 2026-11-03). The town map's own list is the actor's +0x480 on its entrance
// step (5).
class LocationListScreen : public MenuScreen {
  Finder town_{"UITownMapActor"};
  Finder access_{"UIAccessInfoDraw"};
  int access_state() {
    uint8_t* a = (uint8_t*)access_.get();
    int s = a ? *(int32_t*)(a + 0x294) : -1;
    static int logged = -2;
    if (s != logged) { log::writef("location_list: access info state {}", s); logged = s; }
    return s;
  }
  static bool has_items(uint8_t* u) { auto* a = u ? (TArray<uint8_t>*)(u + 0xD0) : nullptr; return a && a->data && a->num > 0 && a->num < 64; }
  uint8_t* list() {
    uint8_t* t = (uint8_t*)town_.get();
    if (town_map_up(town_.get())) {
      uint8_t* mine = *(uint8_t**)(t + 0x480);
      return *(int32_t*)(t + 0x294) == 5 && has_items(mine) ? mine : nullptr;
    }
    uint8_t* a = (uint8_t*)access_.get();
    uint8_t* m = a && access_state() == 6 ? *(uint8_t**)(a + 0x338) : nullptr;
    return has_items(m) ? m : nullptr;
  }
  Mirror& list_ = mirror("places", [this] { uint8_t* l = list(); return l ? *(int32_t*)(l + 0x200) : -1; });
  // "Where should I go?" once per trip (the user's call, 2026-11-17): M's list, the town map it opens (access state 9,
  // back to the list at 10) and a destination's entrance list are one trip; it ends when the M screen and the town map
  // are both gone. Every list in it carries the same title, so only the first says it.
  bool titled_ = false, quiet_ = false;
  // The preview reads FShortcutItem +0x1C/20/24 (field, area, part) and +0x28/2C (pin on that map).
  // Cache only for this visit. The town entrance list shares the widget but has no floor preview.
  std::vector<MapPoint> pins_;
  std::vector<std::string> here_;
  void read_here(const TArray<uint8_t>& a) {
    if (!ue::known_build()) return;
    MapPoint pins[64];   // bounded by has_items
    for (int i = 0; i < a.num; ++i) {
      auto* e = a.data + i * 0xF0;
      pins[i] = {*(int32_t*)(e + 0x1C), *(int32_t*)(e + 0x20), *(int32_t*)(e + 0x24),
                 *(float*)(e + 0x28), *(float*)(e + 0x2C)};
    }
    if (std::equal(pins, pins + a.num, pins_.begin(), pins_.end())) return;
    pins_.assign(pins, pins + a.num);
    std::vector<std::vector<MapMarker>> nearby(a.num);
    for (int major = 101; major <= 106; ++major) {
      if (std::none_of(pins_.begin(), pins_.end(), [major](auto& p) { return p.major == major; })) continue;
      for (auto& person : people_of(major)) {
        int i = core::nearest_shortcut(pins_, person.icon);
        if (i >= 0) nearby[i].push_back(std::move(person));
      }
    }
    here_.clear();
    for (auto& group : nearby) here_.push_back(core::map_icons(group, core::MapView::Shortcut));
  }
  bool trip_open() {
    if (town_map_up(town_.get())) return true;
    int s = access_.get() ? *(int32_t*)((uint8_t*)access_.get() + 0x294) : -1;
    return s == 5 || s == 6 || s == 9 || s == 10;
  }
 public:
  LocationListScreen() {
    // FUN_1414371e0 case 6: the M list reads nothing until the fade over it ends (FUN_14108e800); an entrance's list has
    // no gate (FUN_141454640 case 5).
    list_.ready = [this] { return town_map_up(town_.get()) || ((int (*)())(scan::exe_base() + 0x108e800))() != 0; };
    list_.set = [this](int i) {
      uint8_t* l = list();
      auto* a = l ? (TArray<uint8_t>*)(l + 0xD0) : nullptr;
      if (!a || i < 0 || i >= a->num) return false;
      *(int32_t*)(l + 0x200) = i;
      cursor_sound();
      return true;
    };
  }
  const char* id() const override { return "location_list"; }
  int priority() const override { return 16; }
  bool active() override {
    if (!trip_open()) titled_ = false;
    return list() != nullptr;
  }
  std::string title() override { return quiet_ ? std::string() : strings::kTownMapWhere.c_str(); }
  void on_enter() override {
    quiet_ = titled_;
    titled_ = true;
    pins_.clear();
    here_.clear();
    screens::set_keys([this] { return std::string(town_map_up(town_.get()) ? strings::kEntranceKeys() : strings::kFastTravelKeys()); });
  }
  void build(ui::GraphBuilder& b) override {
    uint8_t* l = list();
    auto* a = l ? (TArray<uint8_t>*)(l + 0xD0) : nullptr;
    if (!a) return;
    if (!town_map_up(town_.get())) read_here(*a);
    std::string key = std::format("places.{}", a->num);
    list_.key = key;
    b.begin_stop(key);
    for (int i = 0; i < a->num; ++i) {
      uint8_t* e = a->data + i * 0xF0;
      std::string n = core::clean_text(to_utf8(*(FString*)(e + 8)));
      if (!e[0x18]) n += std::string(", ") + strings::kUnavailable;
      auto v = game_item(list_, i, [n] { return n; });
      describe_with(v, [this, i] { return i < (int)here_.size() ? here_[i] : std::string(); });
      b.add_item(slot(key, i), v);
    }
    if (int c = list_.cursor(); c >= 0) b.set_start(slot(key, c));
  }
};

std::unique_ptr<Screen> make_fast_travel() { return std::make_unique<LocationListScreen>(); }

// The area map (M where the story allows no travel, 2026-10-28: Paulownia Mall while the Velvet Room was the
// objective): a zoomed minimap with "Tab Zoom In/Out, C Close" that holds the hero. It is AUIAccessInfoDraw's state 6
// (the M screen taking input, see LocationListScreen) with no places in its list: FUN_141411ae0 confirms a place only
// when the list has one, and builds the zoom key help (FUN_14142b1d0) in the same state. The area is the mod's own
// name for it (poi::area_name, from the hit-name table), not the drawn bar.
// On a Tartarus floor M opens the same screen as a shortcut list (KW_SHORTCUT_TARTAROS_WARD: Go to the Next Floor,
// Return to Entrance, Use the Teleporter, Enter Monad, each once the floor's stairs, return device, teleporter or Monad
// door is found; LocationListScreen reads it). Before any is found the list is empty and the map is only a picture:
// it says so.
class AreaMapScreen : public Screen {
  Finder access_{"UIAccessInfoDraw"};
  Finder town_{"UITownMapActor"};
 public:
  const char* id() const override { return "area_map"; }
  int priority() const override { return 13; }
  bool active() override {
    uint8_t* a = (uint8_t*)access_.get();
    if (!a || *(int32_t*)(a + 0x294) != 6 || town_map_up(town_.get())) return false;
    uint8_t* sel = *(uint8_t**)(a + 0x338);
    auto* list = sel ? (TArray<uint8_t>*)(sel + 0xD0) : nullptr;
    return list && list->num == 0 && world::player();
  }
  bool escape_is_back() override { return true; }   // Escape is C here, as in every menu
  void enter() override { screens::set_keys(strings::kAreaMapKeys); speech::speak(describe(), speech::Game); }
  std::string describe() override {
    std::string a = poi::area_name();
    std::string s = a.empty() || a == strings::kUnknownArea ? std::string(strings::kAreaMap) : std::format("{}, {}", strings::kAreaMap, a);
    if (poi::tartarus_floor() > 0) s += std::string(". ") + strings::kNoShortcuts;
    return s;
  }
};

std::unique_ptr<Screen> make_area_map() { return std::make_unique<AreaMapScreen>(); }
}  // namespace p3a::screens
