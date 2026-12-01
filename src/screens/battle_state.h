#pragma once
// The battle's state as its GUI objects hold it, shared by the battle screen (battle.cpp), its lists
// (battle_menus.cpp), the detail buffer (battle_details.cpp) and the victory screen (battle_result.cpp):
//   ABtlGuiStateManager.nowState      EBtlGuiState (TOP 1, SKILL 2, ITEM 3, TARGET 4, ...)
//   BP_BtlTargetManager_C             MainCharacter (whose turn), CursorTargets (the target the game's cursor is on)
//   BP_BtlGuiComponent_C              EnemyList (the wheel's sorted live targets), "Target Index" (the wheel's cursor)
//   UBtlCoreComponent                 CurrentPhase (a BtlPhaseResult once the battle is won), PlayerList, EnemyList
#include "screens/util.h"

namespace p3a::screens {
struct BattleObjects {
  Finder gui{"BtlGuiStateManager"}, target_mgr{"BP_BtlTargetManager_C"}, gui_comp{"BP_BtlGuiComponent_C"}, core{"BtlCoreComponent"};
};
inline BattleObjects& battle_objects() { static BattleObjects o; return o; }

// Confirms the skill list pressed on a skill its user cannot pay for (battle_menus.cpp counts them). The game answers
// with a banner ("Insufficient SP!"), but BP_BtlGuiIcon CreateJyokyoHelp makes none while one of the same msgNo is
// still up, so the battle screen (watch_help) says the live banner again for each one.
inline uint64_t& refused_confirms() { static uint64_t n = 0; return n; }

// The GUI's state: 0 when no battle menu is up (or no battle).
inline int gui_state() {
  ue::UObject* g = battle_objects().gui.get();
  return g ? ue::get<uint8_t>(g, "nowState") : 0;
}
// Whose turn it is.
inline ue::UObject* acting_member() {
  ue::UObject* m = battle_objects().target_mgr.get();
  return m ? ue::get<ue::UObject*>(m, "MainCharacter") : nullptr;
}
// The first of the target manager's targets: what the game's cursor is on (Analyze; the wheel before its list is built).
inline ue::UObject* cursor_target() {
  ue::UObject* m = battle_objects().target_mgr.get();
  auto* a = m ? ue::field<ue::TArray<ue::UObject*>>(m, "CursorTargets") : nullptr;
  return a && a->num > 0 ? a->data[0] : nullptr;
}
// The wheel's targets, in the order left and right go through them: sorted by where each stands on screen
// (BP_BtlGuiComponent SortByList, from the camera). Null until the turn's list is built: as a turn opens the game sets
// "Target Index" in the new, unsorted list (GetTargetEnemyList) and leaves EnemyList the last turn's until
// IsCreateEnemyList, so the two read together named the wrong enemy, or the right one with the wrong "1 of 3"
// (the review key and the details, 2026-11-30).
inline ue::TArray<ue::UObject*>* wheel_enemies() {
  ue::UObject* g = battle_objects().gui_comp.get();
  if (!g || !ue::get_bool(g, "IsCreateEnemyList")) return nullptr;
  return ue::field<ue::TArray<ue::UObject*>>(g, "EnemyList");
}
// The wheel's target: EnemyList["Target Index"], which only the player's left and right (and a new turn's list)
// move. CursorTargets also follows other things (it flickered between enemies while a battle opened, 2026-10-27).
inline ue::UObject* wheel_target() {
  ue::UObject* g = battle_objects().gui_comp.get();
  auto* l = wheel_enemies();
  int32_t* i = g ? ue::field<int32_t>(g, "Target Index") : nullptr;
  if (l && i && *i >= 0 && *i < l->num && l->data[*i]) return l->data[*i];
  return cursor_target();
}
// The battle's core component, there for as long as a battle exists (Tartarus keeps it between fights).
inline ue::UObject* battle_core() { return battle_objects().core.get(); }
// The GUI state Assist (13, BP_BtlGuiNavigation) went to with the navigator's suggestion: 2 the skill list, 3 items,
// 9 Shift, each opened on the suggestion; 0 none. Set by the battle screen as 13 ends, cleared once that state ends.
inline int& assist_opened() { static int s = 0; return s; }
// The result phase while it is the battle's current one (the battle is won), or null.
inline ue::UObject* result_phase() {
  ue::UObject* c = battle_core();
  ue::UObject* phase = c ? ue::get<ue::UObject*>(c, "CurrentPhase") : nullptr;
  return phase && ue::is_a(phase, "BtlPhaseResult") ? phase : nullptr;
}
// An All-Out Attack is finishing the battle: the fighting phase's All-Out controller (BP_BtlAlloutController_C, a new
// one for every All-Out Attack, SetupAlloutAttack; destroyed at its end, FinalizeAlloutAnnihilation) has played its
// finishing cut. BP_BtlPhaseFighting "On Switch Allout Cut 2" calls PlayAllout2ndSequence, which sets "LS Before
// Shuffle Actor", only when the attack leaves no enemy (CheckGeneralAttackAnnihilation, decided by DoGeneralAttack as
// the attack starts); Shuffle Time, where the battle has it (CheckShaffleTimeAllowed), and the results come after.
inline bool allout_finishing() {
  ue::UObject* c = battle_core();
  ue::UObject* phase = c ? ue::get<ue::UObject*>(c, "CurrentPhase") : nullptr;
  ue::UObject* ctrl = phase ? ue::get<ue::UObject*>(phase, "AlloutController") : nullptr;
  return ctrl && ue::get<ue::UObject*>(ctrl, "LS Before Shuffle Actor") != nullptr;
}
}  // namespace p3a::screens
