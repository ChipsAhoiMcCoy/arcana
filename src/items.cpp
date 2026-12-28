// The game's item database: UDatItem holds, per category, a stats list (TableWeapon.Data: FWeaponItemList ...) and a
// name list in the same order (TableWeaponName.Data: FString). Shops and menus draw prices and stats as sprites; this
// keeps them by item id.
#include "items.h"
#include "ue/ue.h"
#include "bmdfile.h"
#include "core/outfit_text.h"
#include "core/strings.h"
#include "devserver.h"
#include "flow.h"
#include "hooks.h"
#include "log.h"
#include "party.h"
#include "persona.h"
#include "seh.h"
#include "watch.h"
#include <windows.h>
#include <format>
#include <map>

namespace p3a::items {
using namespace ue;

static core::ItemCatalog g_cache;
static std::map<int, int> g_teaches;         // a skill card's id -> the battle skill it teaches (its row's skillId)
static WeakObj g_loaded;   // the DatItem g_cache was read from

// The categories, in UDatItem's order. name: its stats list is Table<name>, its names Table<name>Name, its help file
// BMD_Item<name>Help. code: the id's category nibble; skill cards are 7 and event items 5 (the bag reader
// exe+0x11ef210 reads nibble 5 at bag +0x1200 and 7 at +0x1700; the camp Item list confirmed it, 2026-10-30). bag:
// where the category's counts start in the item bag (one byte per item, by its place in the name list).
struct Category { const char* name; int code; int bag; };
static const Category kCategories[] = {
  {"Weapon", 0, 0}, {"Armor", 1, 0x400}, {"Shoes", 2, 0x800}, {"Accs", 3, 0xC00}, {"Common", 4, 0xE00},
  {"Material", 6, 0x1300}, {"Skillcard", 7, 0x1700}, {"Evitem", 5, 0x1200}, {"Costume", 8, 0x1B00},
};
constexpr int kBagBase = 0x24E8;   // the item bag in UGlobalWork

static void load() {
  static const int dat_id = watch::want("DatItem");   // the object watcher's: no object scan per lookup
  UObject* dat = watch::get(dat_id);
  if (!dat || (WeakObj::of(dat) == g_loaded && !g_cache.empty())) return;
  // Its tables can be missing at first: read again once the set of tables it has changes (one appears), not on
  // every call.
  uint32_t have = 0;
  for (int i = 0; i < (int)std::size(kCategories); ++i)
    if (get<UObject*>(dat, std::string("Table") + kCategories[i].name)) have |= 1u << i;
  static uint32_t tried_with = ~0u;
  if (WeakObj::of(dat) == g_loaded && have == tried_with) return;
  tried_with = have;
  g_loaded = WeakObj::of(dat);
  g_cache.clear();
  g_teaches.clear();
  for (const Category& cat : kCategories) {
    const char* c = cat.name;
    const int code = cat.code, bag = cat.bag;
    UObject* table = get<UObject*>(dat, std::string("Table") + c);
    UObject* names = get<UObject*>(dat, std::string("Table") + c + "Name");
    if (!table || !names) continue;
    guarded([&] {
      TableRows rows = table_rows(table);
      auto* ns = field<TArray<FString>>(names, "Data");
      if (!rows || !ns) return;
      auto off = [&](const char* f) { return offset_of(rows.row, f); };
      int oPrice = off("Price"), oSell = off("SellPrice"), oAtk = off("attack"), oAcc = off("Accuracy"), oDef = off("Defence"), oEva = off("Evasion");
      // gear only (weapons, armor, shoes, accessories: codes 0..3): its add effect (skillId in some tables, SkillID in
      // others) and stat bonuses (u16 each). In the Common and Skillcard tables SkillID is a battle skill (what the item
      // casts or the card teaches), not a BMD_ItemAddEffectHelp dialog.
      bool gear = code >= 0 && code <= 3;
      int oSkill = !gear ? -1 : off("skillId") >= 0 ? off("skillId") : off("SkillID");
      int oBonus[5] = {-1, -1, -1, -1, -1};
      if (gear) { oBonus[0] = off("Strength"); oBonus[1] = off("Magic"); oBonus[2] = off("Endurance"); oBonus[3] = off("Agility"); oBonus[4] = off("Luck"); }
      int oAttr = off("AttrID");
      int oTeach = code == 7 ? off("skillId") : -1;   // FSkillcardItemList.skillId
      for (int i = 0; i < rows.num && i < ns->num; ++i) {
        std::string n = to_utf8(ns->data[i]);
        if (n.empty() || n == "Unused") continue;
        if (oTeach >= 0 && !g_teaches.count(code << 12 | i)) g_teaches[code << 12 | i] = *(uint16_t*)(rows.at(i) + oTeach);
        uint8_t* r = rows.at(i);
        Info in;
        in.category = c;
        in.bag = bag + i;
        in.id = code << 12 | i;
        if (oPrice >= 0) in.price = *(uint32_t*)(r + oPrice);
        if (oSell >= 0) in.sell = *(uint32_t*)(r + oSell);
        if (oAtk >= 0) in.attack = *(uint16_t*)(r + oAtk);
        if (oAcc >= 0) in.accuracy = *(uint16_t*)(r + oAcc);
        if (oDef >= 0) in.defence = *(uint16_t*)(r + oDef);
        if (oEva >= 0) in.evasion = *(uint16_t*)(r + oEva);
        if (oSkill >= 0) in.skill = *(uint16_t*)(r + oSkill);
        for (int k = 0; k < 5; ++k) if (oBonus[k] >= 0) in.bonus[k] = *(uint16_t*)(r + oBonus[k]);
        if (oAttr >= 0) in.attr = *(uint16_t*)(r + oAttr);
        g_cache.add(std::move(n), std::move(in));
      }
    });
  }
}

std::string name_of(int id) {
  load();
  return g_cache.name_of(id);
}

bool find(int id, Info& out) {
  load();
  return g_cache.find(id, out);
}

// UGlobalWork's item bag (p3rpc.nativetypes' ItemBag, 0x568 further on in this build: its money field, bag + 0x1D78,
// held the wallet at +0x4260, measured 2026-10-27).
int owned(const Info& in) {
  uint8_t* g = party::global_work();
  if (!g || in.bag < 0 || in.bag >= 0x1D00) return -1;
  int n = -1;
  guarded([&] { n = *(g + kBagBase + in.bag); });
  return n;
}

// Equip and shop comparisons draw an arrow for each stat that differs from the worn piece.
static std::string gear_stats(const Info& in, const Info* cur) {
  std::string s;
  auto stat = [&](const char* word, uint16_t Info::*field) {
    int v = in.*field;
    if (!v) return;
    s += std::format(", {} {}", word, v);
    if (cur && v != cur->*field) s += std::string(" ") + (v > cur->*field ? strings::kStatUp.c_str() : strings::kStatDown.c_str());
  };
  stat(strings::kAttack, &Info::attack);
  stat(strings::kAccuracy, &Info::accuracy);
  stat(strings::kDefence, &Info::defence);
  stat(strings::kEvasion, &Info::evasion);
  return s + effect(in);
}

std::string stats(const Info& in) { return gear_stats(in, nullptr); }

std::string gear_line(int id, int against) {
  std::string name = name_of(id);
  Info in, cur;
  if (name.empty() || !find(id, in)) return name;
  return name + gear_stats(in, against >= 0 && find(against, cur) ? &cur : nullptr);
}

// Gear's Effect panel as the game fills it: the add effect's line (BMD_ItemAddEffectHelp, dialog = the row's skillId:
// Life Sash's 3 is "+30 HP"), then the stat bonuses the row gives.
std::string effect(const Info& in) {
  std::string e;
  if (in.skill) {
    auto f = bmdfile::load("BMD_ItemAddEffectHelp");
    if (f && f->ok && in.skill < f->dialogs.size() && !f->dialogs[in.skill].pages.empty()) e = bmdfile::text(f->dialogs[in.skill].pages[0]);
  }
  for (int k = 0; k < 5; ++k)
    if (in.bonus[k]) e += (e.empty() ? "" : ", ") + strings::fmt(strings::kStatBonusFmt, strings::kStatNames[k].c_str(), in.bonus[k]);
  return e.empty() ? e : ", " + strings::fmt(strings::kItemEffectFmt, e);
}
int card_skill(int id) {
  if ((id >> 12) != 7) return 0;
  load();
  auto it = g_teaches.find(id);
  return it == g_teaches.end() ? 0 : it->second;
}

// The game's help line for an item: BMD_Item<category>Help, dialog = the id's index (the drink 0x4033, Nastea, is
// BMD_ItemCommonHelp dialog 0x33, as the shops draw it; 2026-11-01). The hero's own gear names him through a token
// (function 4 2: "For Makoto.", "Fits Makoto.", "The attire Makoto wears"), filled in here as the game draws it;
// unused rows are Japanese. Empty when unknown.
std::string help(int id) {
  // A skill card's own line is short ("Skill Card that bestows Agi: Fire damage to 1 foe."): it is the skill's line
  // from the battle and Skill menus instead ("Deals weak Fire damage to 1 foe."), then its cost or "passive", so a
  // card reads as the skill reads everywhere else (the user's call, 2026-12-04).
  if (int sk = card_skill(id)) {
    std::string h = persona::skill_help(sk), tag = persona::skill_tag(sk);
    if (!h.empty()) return tag.empty() ? h : h + ", " + tag;
  }
  int code = id >> 12, i = id & 0xFFF;
  const char* category = nullptr;
  for (const Category& cat : kCategories) if (cat.code == code) category = cat.name;
  if (id < 0 || !category) return {};
  auto f = bmdfile::load(std::format("BMD_Item{}Help", category).c_str());
  if (!f || !f->ok || i >= (int)f->dialogs.size() || f->dialogs[i].pages.empty()) return {};
  std::string t = bmdfile::text(f->dialogs[i].pages[0]);
  if (t.starts_with("\xE6\x9C\xAA\xE4\xBD\xBF\xE7\x94\xA8")) return {};   // "unused" in Japanese
  // An outfit: what it looks like after its own line, wherever it is listed (Equip, the item list, a shop, a gift
  // list; the user's call, 2026-12-08).
  if (std::string look = outfit_look(id); !look.empty()) t += (t.empty() ? "" : " ") + look;
  return t;
}

std::string outfit_look(int id) {
  return id >= 0 && (id >> 12) == 8 ? core::outfit::describe(id & 0xFFF) : std::string();
}

std::string labelled(int id, const std::string& name) {
  return (id >> 12) == 7 && !name.empty() ? strings::fmt(strings::kSkillCardFmt, name) : name;
}

// ADD_GET_ITEM_LIST(id, count) queues an item on the next notice. A Tartarus chest's (BF_BP_DOBJ_TBOX) is the small
// pickup line drawn at the left ("Maragi x1"), read as text with no id (field_hud pickup_tick): the ids queued
// last give it its kind. A skill card was said as its skill ("Got Maragi", 2026-11-25).
static flow::Command g_add_item_cmd;
static int g_queued[16];
static int g_queued_n = 0;   // how many were ever queued; the last 16 are kept
static int64_t add_item_hook(uint8_t* ctx) {
  g_queued[g_queued_n++ % 16] = flow::int_arg(ctx);
  return g_add_item_cmd(ctx);
}

std::string labelled_pickup(const std::string& name) {
  for (int k = 0; k < 16 && k < g_queued_n; ++k) {
    int id = g_queued[(g_queued_n - 1 - k) % 16];
    if (name_of(id) == name) return labelled(id, name);
  }
  return name;
}

void install() {
  watch::want("CommonItemListTable", true);   // consumable effects in both item lists
  watch::want("DatItem");   // before the first tick: that tick's one sweep fills it
  g_add_item_cmd = (flow::Command)flow::command("ADD_GET_ITEM_LIST");
  if (g_add_item_cmd) hooks::attach((void**)&g_add_item_cmd, (void*)&add_item_hook, "ADD_GET_ITEM_LIST");
  else log::writef("items: ADD_GET_ITEM_LIST not found");
  dev::route("/item", [](const dev::Request& r, int&) {
    std::string name = dev::arg(r, "name");
    return dev::on_game([name] {
      Info in;
      load();
      return g_cache.find(g_cache.first_named(name), in) ? std::format("{} {}: id {:#x}, bag {:#x} (GlobalWork +{:#x}), owned {}\n", in.category, name, in.id, in.bag,
                                          kBagBase + in.bag, owned(in)) : std::string("unknown item\n");
    });
  }, "?name= an item's id, bag slot and how many are carried (dev)");
}
}  // namespace p3a::items
