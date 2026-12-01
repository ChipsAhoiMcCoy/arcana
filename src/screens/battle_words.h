#pragma once
// The battle's own words and numbers, from its database (UBtlDataBaseComponent on BP_BtlTopUI_C: GetUnitName,
// GetUnitHP, GetSkillName, GetSkillCost, GatAnalizeAttr, GetAttackName, GetPersonaName, GetBadStatus, CheckSupport,
// GetSupportTurn). One instance (btl_words) serves the battle screen (battle.cpp), the battle's lists
// (battle_menus.cpp) and the detail buffer (battle_details.cpp).
#include "screens/util.h"
#include "screens/battle_state.h"
#include "core/affinity.h"
#include "core/battle_text.h"
#include "core/strings.h"
#include "msg.h"
#include "seh.h"
#include "party.h"
#include <format>
#include <map>
#include <string>
#include <vector>

namespace p3a::screens {
class BtlWords {
  Finder top_{"BP_BtlTopUI_C"};
 public:
  ue::UObject* db() { ue::UObject* t = top_.get(); return t ? ue::get<ue::UObject*>(t, "BtlDataBase") : nullptr; }
  // A database call taking one actor, returning an int.
  int unit_int(const char* fn, ue::UObject* a) {
    ue::UObject* d = db();
    ue::UFunction* f = d && a ? ue::find_function(ue::class_of(d), fn) : nullptr;
    if (!f) return -1;
    ue::Params p(f);
    p.set<ue::UObject*>("Actor", a);
    ue::call(d, p);
    return p.ret<int32_t>();
  }
  // A database call taking an actor and a type (an ailment, a buff): `none` without the database or the actor.
  template <typename T>
  T typed_call(const char* fn, ue::UObject* a, int type, T none) {
    ue::UObject* d = db();
    ue::UFunction* f = d && a ? ue::find_function(ue::class_of(d), fn) : nullptr;
    if (!f) return none;
    ue::Params p(f);
    p.set<ue::UObject*>("Actor", a);
    p.set<int32_t>("Type", type);
    ue::call(d, p);
    return p.ret<T>();
  }
  // The database's FText results are not released: releasing them deadlocked the game thread inside the text's
  // destructor (GetUnitName, 2026-10-27). Each distinct name is fetched once and cached instead, so the few
  // unreleased texts are bounded by the number of units, skills and attributes.
  std::string ftext_call(ue::UObject* d, ue::Params& p) {
    ue::call(d, p);
    ue::FText* t = p.at<ue::FText>("ReturnValue");
    return t ? ue::text(*t) : std::string();
  }
  std::map<ue::WeakObj::Key, std::string> unit_names_;   // by object index + full name
  std::map<int, std::string> skill_names_, attack_names_, persona_names_, item_names_;
  // A name the database gives for an id (the function's one int parameter is `param`), fetched once.
  std::string cached_text(std::map<int, std::string>& cache, const char* fn, const char* param, int id) {
    if (auto it = cache.find(id); it != cache.end()) return it->second;
    ue::UObject* d = db();
    ue::UFunction* f = d ? ue::find_function(ue::class_of(d), fn) : nullptr;
    if (!f) return {};
    ue::Params p(f);
    p.set<int32_t>(param, id);
    return cache[id] = ftext_call(d, p);
  }
  std::string unit_name(ue::UObject* a) {
    auto key = ue::WeakObj::of(a).key();
    if (auto it = unit_names_.find(key); it != unit_names_.end()) return it->second;
    ue::UObject* d = db();
    ue::UFunction* f = d && a ? ue::find_function(ue::class_of(d), "GetUnitName") : nullptr;
    if (!f) return {};
    ue::Params p(f);
    p.set<ue::UObject*>("Actor", a);
    p.set<uint8_t>("InsertSpace", 1);
    return unit_names_[key] = ftext_call(d, p);
  }
  std::string skill_name(int id) { return cached_text(skill_names_, "GetSkillName", "skillId", id); }
  // An affinity slot's name. GatAnalizeAttr's attr numbers the slots as the Personas' table does (core/affinity: 7
  // Almighty, 8 Light, 9 Dark), and GetAttackName does not (its 8 is "Dark", its 9 empty: Analyze read "Dark" for
  // Light, 2026-11-17).
  static std::string analyze_attr_name(int attr) { return core::attr_name(attr); }
  std::string attack_name(int attr) { return cached_text(attack_names_, "GetAttackName", "attr", attr); }
  std::string persona_name(int id) { return cached_text(persona_names_, "GetPersonaName", "PersonaID", id); }
  // "3 SP" / "121 HP": what the skill costs this member now (GetSkillCost has already turned a physical skill's
  // share of maximum HP into HP: Aigis at 633 HP read 121 for a 19% skill).
  std::string skill_cost(int id, ue::UObject* who) {
    int type = 0, v = cost_of(id, who, type);
    if (!v) return {};
    return type == 1 ? std::format("{} {}", v, strings::kHP) : std::format("{} {}", v, strings::kSP);
  }
  // The HP a skill takes from this member now, 0 for an SP skill or none.
  int skill_hp_cost(int id, ue::UObject* who) {
    int type = 0, v = cost_of(id, who, type);
    return type == 1 ? v : 0;
  }
  // The skill list greys a skill its user cannot pay for now (BP_BtlSkillList isGrayOut: BtlGui CheckSkillUseable(id,
  // 2, CostCheckOnly)). That check, without its error sound: nothing to pay while ChkAllCostOff or the skill's
  // GetSkillCostCheckOff; an HP cost must stay under the HP left, an SP cost at most the SP left.
  bool cannot_afford(int id, ue::UObject* who) {
    ue::UObject* d = db();
    ue::UObject* core = battle_core();
    if (!d || !who) return false;
    if (ue::UFunction* f = core ? ue::find_function(ue::class_of(d), "ChkAllCostOff") : nullptr) {
      ue::Params p(f);
      p.set<ue::UObject*>("BtlCore", core);
      ue::call(d, p);
      if (p.ret<bool>()) return false;
    }
    if (ue::UFunction* f = ue::find_function(ue::class_of(d), "GetSkillCostCheckOff")) {
      ue::Params p(f);
      p.set<int32_t>("skillId", id);
      ue::call(d, p);
      if (p.ret<bool>()) return false;
    }
    int type = 0, v = cost_of(id, who, type);
    if (!v) return false;
    return type == 1 ? v >= unit_int("GetUnitHP", who) : v > unit_int("GetUnitSP", who);
  }
  // The WEAK badge the skill, item and Theurgy lists draw on a row: BtlDataBase ChkEnemySideWeak(GetAction,
  // GetEnemyList, GetSkillAttr(id)), true when an enemy still standing has a weakness to the skill's element that the
  // player has found (any weakness, for an element Analyze does not show; exe FUN_14102a8a0).
  bool hits_weakness(int skill_id, ue::UObject* who) {
    ue::UObject* d = db();
    ue::UObject* core = battle_core();
    auto* enemies = core ? ue::field<ue::TArray<ue::UObject*>>(core, "EnemyList") : nullptr;
    ue::UFunction* f = d ? ue::find_function(ue::class_of(d), "ChkEnemySideWeak") : nullptr;
    if (!f || !who || !enemies || skill_id <= 0) return false;
    int attr = skill_attr(skill_id);
    if (attr < 0) return false;
    ue::Params p(f);
    p.set<ue::UObject*>("Action", who);
    p.set<ue::TArray<ue::UObject*>>("EnemyList", *enemies);   // the call copies the list: the core's stays its own
    p.set<uint8_t>("attr", (uint8_t)attr);
    ue::call(d, p);
    return p.ret<bool>();
  }
  // A database call taking one int (`param`), returning a T: GetItemSkillID, GetSkillAttr.
  template <typename T>
  int id_call(const char* fn, const char* param, int id) {
    ue::UObject* d = db();
    ue::UFunction* f = d ? ue::find_function(ue::class_of(d), fn) : nullptr;
    if (!f) return -1;
    ue::Params p(f);
    p.set<int32_t>(param, id);
    ue::call(d, p);
    return p.ret<T>();
  }
  int item_skill(int item_id) { return id_call<int32_t>("GetItemSkillID", "ItemId", item_id); }
  int skill_attr(int skill_id) { return id_call<uint8_t>("GetSkillAttr", "skillId", skill_id); }   // EBtlDataAttr
  // What the player knows of a unit's affinity to an attr (GatAnalizeAttr: EBtlDataAnalyze, 6 unknown), -1 without.
  int known_affinity(ue::UObject* a, int attr) {
    ue::UObject* d = db();
    ue::UFunction* f = d && a ? ue::find_function(ue::class_of(d), "GatAnalizeAttr") : nullptr;
    if (!f) return -1;
    ue::Params p(f);
    p.set<ue::UObject*>("Actor", a);
    p.set<uint8_t>("attr", (uint8_t)attr);
    ue::call(d, p);
    return p.ret<uint8_t>();
  }
  // The same badge on the Shift list, for a member one of whose skills does (ChkEnemySideWeakAll; BP_BtlGuiShiftSelect
  // sets the icon's IsWeakSkill from it).
  bool member_hits_weakness(ue::UObject* member) {
    ue::UObject* d = db();
    ue::UObject* core = battle_core();
    auto* enemies = core ? ue::field<ue::TArray<ue::UObject*>>(core, "EnemyList") : nullptr;
    ue::UFunction* f = d ? ue::find_function(ue::class_of(d), "ChkEnemySideWeakAll") : nullptr;
    if (!f || !member || !enemies) return false;
    ue::Params p(f);
    p.set<ue::UObject*>("Action", member);
    p.set<ue::TArray<ue::UObject*>>("EnemyList", *enemies);
    ue::call(d, p);
    return p.ret<bool>();
  }
  int cost_of(int id, ue::UObject* who, int& type) {
    ue::UObject* d = db();
    ue::UFunction* f = d ? ue::find_function(ue::class_of(d), "GetSkillCost") : nullptr;
    if (!f) return 0;
    ue::Params p(f);
    p.set<int32_t>("skillId", id);
    p.set<ue::UObject*>("Action", who);
    ue::call(d, p);
    int v = p.ret<int32_t>();
    uint8_t* t = p.at<uint8_t>("cost");
    if (!t || *t == 0 || v <= 0) return 0;
    type = *t;
    return v;
  }
  std::string hp_sp(ue::UObject* a) {
    return std::format("{} {}, {} {}", strings::kHP, strings::of(unit_int("GetUnitHP", a), unit_int("GetUnitMaxHP", a)),
                       strings::kSP, strings::of(unit_int("GetUnitSP", a), unit_int("GetUnitMaxSP", a))) + ailments(a) + buffs(a);
  }
  // A turn's opening: "HP 99, SP 17" and what the member is under. The maxima are in their details.
  std::string hp_sp_short(ue::UObject* a) {
    return std::format("{} {}, {} {}", strings::kHP, unit_int("GetUnitHP", a), strings::kSP, unit_int("GetUnitSP", a)) + ailments(a) + buffs(a);
  }
  // BtlDataBase GetBadStatus(EBtlDataBadStatus): the same answer the info panel's icons draw from.
  bool has_ailment(ue::UObject* a, int type) { return typed_call<bool>("GetBadStatus", a, type, false); }
  // ABtlActor +0x38E: one signed byte per status bit, the turns the ailment can still last; a roll can end it sooner
  // (FUN_140fe2ef0 sets it, the decrement after FUN_140fd91e0 counts it down; checked live on Jin's Panic: 3, 2, 1, 0).
  // Bit i is 1 << i; the enum's first 12 are bits 0-11 (FUN_14102b0a0). Poison stays at 0 until it is cured, and Down
  // has no count: those read without one.
  int ailment_turns(ue::UObject* a, int type) {
    if (!ue::known_build()) return 0;   // the offset is this build's: on another the ailment reads without a count
    if (!a || type < 0 || type > 11) return 0;
    return *((int8_t*)a + 0x38E + type);
  }
  // ", Down, Poisoned": what a focused unit is suffering, Down first.
  std::string ailments(ue::UObject* a) {
    std::string s;
    if (has_ailment(a, 13)) s += std::string(", ") + strings::kAilments[13];
    for (int t = 0; t <= 11; ++t)
      if (has_ailment(a, t)) s += std::string(", ") + strings::kAilments[t];
    return s;
  }
  // BtlDataBase GetSupportTurn: turns left on a buff or debuff (BP_BtlTargetInfo marks 1 as its last).
  int support_turn(ue::UObject* a, int type) { return typed_call<int32_t>("GetSupportTurn", a, type, 0); }
  // BtlDataBase CheckSupport(EBtlDataSupportTable): the buff or debuff is on the unit.
  bool has_support(ue::UObject* a, int type) { return typed_call<bool>("CheckSupport", a, type, false); }
  // Revolution (EBtlDataSupportTable 9, RISKHG). The game's own CheckSupport / GetSupportTurn cannot read it: their
  // type-to-slot map (FUN_14102b190) has no entry for 9 and falls to slot 0, attack's, so CheckSupport(9) answered
  // "on" for every unit without an attack buff and GetSupportTurn(9) gave attack's turns (2026-11-30). It lives in
  // slot 5 of the unit's support record (actor +0x328): its value the high nibble of +0x36 (1 while on), its turns the
  // high nibble of +0x40 (measured after Revolution: 1 and 3, then 2). Rebellion (8) is slot 4, which the map has.
  int revolution_turns(ue::UObject* a) {
    if (!ue::known_build() || !a) return 0;   // the record's layout is this build's
    int turns = 0;
    guarded([&] {
      if (auto* s = *(uint8_t**)((uint8_t*)a + 0x328); s && (s[0x36] >> 4) != 0) turns = s[0x40] >> 4;
    });
    return turns;
  }
  // Stat buffs and debuffs the HUD shows as ATK / DEF / AGI arrows, in strings::kBuffs' order: EBtlDataSupportTable
  // 0/1 attack, 4/5 defense, 2/3 evasion and 6/7 accuracy (agility on the HUD); measured 2026-10-28 after Masukukaja
  // (2 and 6 set). CheckSupportDownUp answered false throughout. The type that holds HUD buff i now, -1 for none.
  int hud_buff(ue::UObject* a, int i) {
    static constexpr int first[6] = {0, 1, 4, 5, 2, 3}, second[6] = {-1, -1, -1, -1, 6, 7};
    if (has_support(a, first[i])) return first[i];
    return second[i] >= 0 && has_support(a, second[i]) ? second[i] : -1;
  }
  // The Analyze screen's own component: there only while the screen is up.
  ue::UObject* analyze_comp() { static Finder comp{"BtlGuiAnalyzeComponent"}; return comp.get(); }
  // One of the Analyze screen's gates (UBtlGuiAnalyzeComponent CheckShowStatus / CheckShowArcana /
  // CheckShowAttackAttr / CheckShowSkill / CheckShowItem), which BP_BtlGuiAnalyze asks before it draws a panel.
  bool analyze_shows(ue::UObject* c, const char* gate, ue::UObject* a) {
    ue::UFunction* f = c ? ue::find_function(ue::class_of(c), gate) : nullptr;
    if (!f) return false;
    ue::Params p(f);
    p.set<ue::UObject*>("Actor", a);
    ue::call(c, p);
    return p.ret<bool>();
  }
  // What the Analyze screen shows of an enemy, panel by panel, each behind the screen's own gate: its arcana
  // (GetUnitArcana); level, maximum HP and SP (one gate: BP_BtlGuiAnalyze's Set Status Number draws the level behind
  // CheckShowStatus; "??" until then); the affinity icons (GatAnalizeAttr per attack, 6 unknown; BP_BtlGuiAnalyze
  // ChangeResitText walks attr 0..9 and skips 7, Almighty); "Skill & attack type": how its plain attack hits (the
  // actor's GetAttackAttr) and its skills (GetSkillList's eight slots), "UNKNOWN" until shown; what it drops
  // (GetEnemyDropItem 0..3). Seen on a Cowardly Maya not yet analyzed (2026-11-11): Magician, HP 83, SP 20, Strike
  // Attack, skills unknown. `up` false while Analyze is not up: the component is the screen's.
  struct AnalyzePanel {
    bool up = false;
    int arcana = 0;                                   // 0: not shown
    bool status = false;
    int level = 0, max_hp = 0, max_sp = 0;
    std::vector<std::pair<int, std::string>> attrs;   // EBtlDataAnalyze, short name
    bool attack_shown = false, skills_shown = false, items_shown = false;
    std::string attack;
    std::vector<int> skills;
    std::vector<std::string> drops;
  };
  AnalyzePanel panel(ue::UObject* a) {
    AnalyzePanel out;
    ue::UObject* c = analyze_comp();
    ue::UObject* d = db();
    if (!c || !d || !a) return out;
    out.up = true;
    auto shows = [&](const char* gate) { return analyze_shows(c, gate, a); };
    if (shows("CheckShowArcana"))
      if (int arc = unit_int("GetUnitArcana", a); arc > 0 && arc < (int)std::size(strings::kArcana)) out.arcana = arc;
    if ((out.status = shows("CheckShowStatus"))) {
      out.level = unit_int("GetUnitLevel", a);
      out.max_hp = unit_int("GetUnitMaxHP", a);
      out.max_sp = unit_int("GetUnitMaxSP", a);
    }
    if (ue::UFunction* f = ue::find_function(ue::class_of(d), "GatAnalizeAttr"))
      for (int attr = 0; attr <= 9; ++attr) {
        if (attr == 7) continue;
        ue::Params p(f);
        p.set<ue::UObject*>("Actor", a);
        p.set<uint8_t>("attr", (uint8_t)attr);
        ue::call(d, p);
        out.attrs.push_back({p.ret<uint8_t>(), analyze_attr_name(attr)});
      }
    if ((out.attack_shown = shows("CheckShowAttackAttr"))) out.attack = attack_name(ue::call_ret<uint8_t>(a, "GetAttackAttr"));
    if ((out.skills_shown = shows("CheckShowSkill")))
      if (ue::UFunction* f = ue::find_function(ue::class_of(d), "GetSkillList")) {
        ue::Params p(f);
        p.set<ue::UObject*>("Actor", a);
        ue::call(d, p);
        if (auto* ids = p.at<ue::TArray<int32_t>>("Output")) {
          for (int i = 0; ids->data && i < ids->num && i < 8; ++i)
            if (ids->data[i] > 0) out.skills.push_back(ids->data[i]);
          if (ids->data) msg::game_free(ids->data);   // the game allocated the list
        }
      }
    if ((out.items_shown = shows("CheckShowItem")))
      if (ue::UFunction* f = ue::find_function(ue::class_of(d), "GetEnemyDropItem"))
        for (int i = 0; i < 4; ++i) {
          ue::Params p(f);
          p.set<ue::UObject*>("Actor", a);
          p.set<int32_t>("Index", i);
          ue::call(d, p);
          if (int id = p.ret<int32_t>(); id > 0)
            if (std::string n = cached_text(item_names_, "GetItemName", "ItemId", id); !n.empty()) out.drops.push_back(n);
        }
    return out;
  }
  // The target as Analyze's first line: its name, health as a share, ailments and buffs.
  std::string analyze_name(ue::UObject* t) {
    std::string s = unit_name(t);
    int hp = unit_int("GetUnitHP", t), mx = unit_int("GetUnitMaxHP", t);
    if (mx > 0) s += std::format(", {}%", core::health_share(hp, mx));
    return s + ailments(t) + buffs(t);
  }
  // The panel's top lines: "Arcana Hermit", "Level 5", "Max HP 83", "Max SP 20" (or each "unknown").
  std::vector<std::string> panel_status(const AnalyzePanel& p) {
    std::vector<std::string> out;
    out.push_back(p.arcana ? std::format("{} {}", strings::kArcanaWord, strings::kArcana[p.arcana]) : std::format("{} {}", strings::kArcanaWord, strings::kUnknown));
    auto num = [&](const std::string& what, int v) { return p.status ? std::format("{} {}", what, v) : std::format("{} {}", what, strings::kUnknown); };
    out.push_back(num(strings::kLevelCap.c_str(), p.level));
    out.push_back(num(std::format("{} {}", strings::kMaxWord, strings::kHP), p.max_hp));
    out.push_back(num(std::format("{} {}", strings::kMaxWord, strings::kSP), p.max_sp));
    return out;
  }
  // The detail buffer's lines on Analyze (detail()): the same panels, the affinities summed up
  // (core::analyze_affinities).
  std::vector<std::string> analysis(ue::UObject* a) {
    std::vector<std::string> out;
    AnalyzePanel p = panel(a);
    if (!p.up) return out;
    out = panel_status(p);
    for (auto& l : core::analyze_affinities(p.attrs)) out.push_back(l);
    if (!p.attack_shown && !p.skills_shown) out.push_back(strings::kSkillsAttackUnknown.c_str());
    if (p.attack_shown) out.push_back(p.attack.empty() ? std::string(strings::kAttackTypeUnknown) : std::format("{} {}", strings::kAttackType, p.attack));
    if (p.skills_shown) {
      std::string names;
      for (int id : p.skills) if (std::string n = skill_name(id); !n.empty()) names += (names.empty() ? "" : ", ") + n;
      if (!names.empty()) out.push_back(std::format("{}: {}", strings::kSkills, names));
    } else if (p.attack_shown) out.push_back(strings::kSkillsUnknown.c_str());
    if (!p.drops.empty()) {
      std::string names;
      for (auto& n : p.drops) names += (names.empty() ? "" : ", ") + n;
      out.push_back(std::format("{}: {}", strings::kDrops, names));
    }
    return out;
  }
  // What a unit is suffering, a line each with the turns it can still last: Down first. Empty for nothing.
  std::vector<std::string> ailment_lines(ue::UObject* a) {
    std::vector<std::string> out;
    if (has_ailment(a, 13)) out.push_back(strings::kAilments[13].c_str());
    for (int t = 0; t <= 11; ++t) {
      if (!has_ailment(a, t)) continue;
      int n = ailment_turns(a, t);
      out.push_back(n > 0 ? std::format("{}, {} {}", strings::kAilments[t], strings::kUpTo, core::turns_text(n)) : std::string(strings::kAilments[t]));
    }
    return out;
  }
  // A unit's buffs, debuffs, charges, shields, walls and breaks, a line each with its turns left. Empty for none.
  std::vector<std::string> effect_lines(ue::UObject* a) {
    std::vector<std::string> out;
    auto effect = [&](bool on, int type, const char* word) {
      if (!on) return;
      int n = support_turn(a, type);
      out.push_back(n > 0 ? std::format("{}, {}", word, core::turns_text(n)) : std::string(word));
    };
    // The HUD's stats (hud_buff), then what the info panel draws beside them, then the rest of EBtlDataSupportTable.
    for (int i = 0; i < 6; ++i) { int type = hud_buff(a, i); effect(type >= 0, type, strings::kBuffs[i]); }
    effect(has_support(a, 21), 21, strings::kCharged);
    effect(has_support(a, 22), 22, strings::kConcentrating);
    if (int n = revolution_turns(a)) out.push_back(std::format("{}, {}", strings::kCritWayUp, core::turns_text(n)));
    effect(has_support(a, 8), 8, strings::kCritUp);
    effect(has_support(a, 19), 19, strings::kPhysicalShield);
    effect(has_support(a, 20), 20, strings::kMagicShield);
    for (int i = 0; i < 4; ++i) effect(has_support(a, 15 + i), 15 + i, strings::kWalls[i]);
    for (int i = 0; i < 4; ++i) effect(has_support(a, 10 + i), 10 + i, strings::kBreaks[i]);
    effect(has_support(a, 14), 14, strings::kAilmentsDoubled);
    return out;
  }
  // Everything known about a unit, one line each: what the right stick (Ctrl+Up / Down) walks through. The first line
  // is who it is; what the game hides from a sighted player about a Shadow stays hidden (its stats, HP as a number).
  std::vector<std::string> details(ue::UObject* a) {
    std::vector<std::string> out;
    if (!a) return out;
    bool foe = ue::get_bool(a, "EnemyFlag");
    // GetUnitLevel is not a member's level ("Junpei, level 22" at level 9, 2026-11-06): the save data's, as on Stats.
    int level = unit_int("GetUnitLevel", a);
    party::Member m;
    if (!foe && party::member(unit_int("GetUnitID", a), m)) level = m.level;
    // On Analyze a Shadow's level, like its affinities, is the panel's (analysis), shown only once it is known.
    bool panel = foe && analyze_comp();
    out.push_back(panel ? unit_name(a) : std::format("{}, {} {}", unit_name(a), strings::kLevel, level));
    int hp = unit_int("GetUnitHP", a), mx = unit_int("GetUnitMaxHP", a);
    if (foe) { if (mx > 0) out.push_back(std::format("{} {}%", strings::kHP, core::health_share(hp, mx))); }
    else {
      out.push_back(std::format("{} {}", strings::kHP, strings::of(hp, mx)));
      out.push_back(std::format("{} {}", strings::kSP, strings::of(unit_int("GetUnitSP", a), unit_int("GetUnitMaxSP", a))));
    }
    auto ail = ailment_lines(a);
    if (ail.empty()) out.push_back(strings::kNoAilments.c_str());
    out.insert(out.end(), ail.begin(), ail.end());
    if (ue::call_ret<bool>(a, "IsGuard")) out.push_back(strings::kGuarding.c_str());
    auto eff = effect_lines(a);
    if (eff.empty()) out.push_back(strings::kNoEffects.c_str());
    out.insert(out.end(), eff.begin(), eff.end());
    if (!panel) for (auto& l : affinity_groups(a)) out.push_back(l);
    if (panel) for (auto& l : analysis(a)) out.push_back(l);
    if (!foe) {
      if (int pid = unit_int("GetPersonaEquipID", a); pid > 0) out.push_back(std::format("{} {}", strings::kPersonaWord, persona_name(pid)));
      static const char* stats[] = {"GetStatusStrength", "GetStatusMagic", "GetStatusEndurance", "GetStatusSpeed", "GetStatusLuck"};
      std::string line;
      for (int i = 0; i < 5; ++i) line += std::format("{}{} {}", i ? ", " : "", strings::kStatNames[i], unit_int(stats[i], a));
      out.push_back(line);
      int tp = unit_int("GetUnitTP", a), max_tp = unit_int("GetUnitMaxTP", a);
      if (max_tp > 0) out.push_back(std::format("{} {}", strings::kTheurgyCharge, strings::of(tp, max_tp)));
    }
    return out;
  }
  // ", attack up, ...": the HUD's six stat buffs and debuffs on a unit, then the marks the target panel draws beside
  // them (BP_BtlTargetInfo: CheckSupport 21 charged, 22 concentrating, 19 / 20 the physical and magic repel shields,
  // "RPL" on screen).
  std::string buffs(ue::UObject* a) {
    std::string out;
    for (int i = 0; i < 6; ++i) if (hud_buff(a, i) >= 0) out += std::string(", ") + strings::kBuffs[i];
    static const std::pair<int, const strings::Tr*> marks[] = {
        {21, &strings::kCharged}, {22, &strings::kConcentrating}, {8, &strings::kCritUp},
        {19, &strings::kPhysicalShield}, {20, &strings::kMagicShield}};
    for (auto& [type, word] : marks) {
      if (type == 8 && revolution_turns(a)) out += std::string(", ") + strings::kCritWayUp.c_str();   // before Rebellion's
      if (has_support(a, type)) out += std::string(", ") + word->c_str();
    }
    // What changes which attack works or what lands (2026-11-30: a Fire Break was only in the details): walls,
    // breaks and Stagnant Air's mark.
    for (int i = 0; i < 4; ++i) if (has_support(a, 15 + i)) out += std::string(", ") + strings::kWalls[i].c_str();
    for (int i = 0; i < 4; ++i) if (has_support(a, 10 + i)) out += std::string(", ") + strings::kBreaks[i].c_str();
    if (has_support(a, 14)) out += std::string(", ") + strings::kAilmentsDoubled.c_str();
    return out;
  }
  // An enemy: name, health as a share (the game shows a bar), and the affinities the player has found out.
  std::string enemy(ue::UObject* e) {
    std::string s = unit_name(e);
    int hp = unit_int("GetUnitHP", e), mx = unit_int("GetUnitMaxHP", e);
    if (mx > 0) s += std::format(", {}%", core::health_share(hp, mx));
    s += ailments(e);
    s += buffs(e);
    for (auto& l : affinity_groups(e)) s += ", " + l;
    return s;
  }
  // A unit as a list's row: an enemy's line, a member's name with HP and SP.
  std::string unit_line(ue::UObject* u) {
    return ue::get_bool(u, "EnemyFlag") ? enemy(u) : std::format("{}, {}", unit_name(u), hp_sp(u));
  }
  // The affinities the player has found out, a line per kind: "weak to Fire, Ice". The game's names are "Fire
  // Attack", "Ice Attack": the word is dropped (analyze_attr_name), it was said with every target (the user's call,
  // 2026-11-11).
  std::vector<std::string> affinity_groups(ue::UObject* e) {
    std::vector<std::string> out;
    ue::UObject* d = db();
    ue::UFunction* f = d ? ue::find_function(ue::class_of(d), "GatAnalizeAttr") : nullptr;
    if (!f) return out;
    std::vector<std::string> by[7];
    for (int attr = 0; attr <= 9; ++attr) {   // Slash .. Dark: the ones the analysis shows
      ue::Params p(f);
      p.set<ue::UObject*>("Actor", e);
      p.set<uint8_t>("attr", (uint8_t)attr);
      ue::call(d, p);
      int a = p.ret<uint8_t>();
      std::string name = a >= 1 && a <= 5 ? analyze_attr_name(attr) : std::string();
      if (!name.empty()) by[a].push_back(name);
    }
    static const int order[] = {4, 5, 1, 2, 3};   // weak, resists, nulls, repels, drains
    for (int a : order) {
      if (by[a].empty()) continue;
      std::string s = std::string(strings::kAffinity[a]) + " ";
      for (size_t i = 0; i < by[a].size(); ++i) s += (i ? ", " : "") + by[a][i];
      out.push_back(s);
    }
    return out;
  }
};
// The one BtlWords: its name caches are shared, so each unreleased text is fetched once for the whole mod.
inline BtlWords& btl_words() { static BtlWords w; return w; }
}  // namespace p3a::screens
