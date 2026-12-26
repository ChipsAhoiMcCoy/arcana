#pragma once
// Wording and small rules of the battle screens, Shuffle Time and the shops that need nothing from the game: the
// screens read the numbers, these say them.
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace p3a::core {
// Health as a share of the maximum, rounded up (1 HP left is never 0%). `max` is positive.
constexpr int health_share(int hp, int max) { return (hp * 100 + max - 1) / max; }
// "1 turn" / "3 turns".
std::string turns_text(int n);
// The game's attack names are "Fire Attack", "Ice Attack": the word is dropped ("weak to Fire, Ice").
std::string short_attack(std::string name);
// DatSkillNormal.sptype and actual SP before and after the hit. Omit the chosen target's name.
constexpr int kSpDrain = 13;
std::string sp_drain_line(int sp_type, bool caster, int before, int after, std::string_view name);
// One result per action target. A repelled attack puts its popup on the attacker, leaving the original target
// with only a return hit. A negative target in the output means the unit under the popup itself.
struct HitTarget {
  bool under_popup;
  uint16_t result;
  bool reflected;
  bool absorbed_return = false;   // this popup is on the attacker and the return hit drained
};
struct HitWord {
  int target;
  const char* word;
};
std::vector<HitWord> hit_words(int popup, const std::vector<HitTarget>& targets, bool first_return);
// Analyze's affinity panel as lines, from each attack's EBtlDataAnalyze (0 normal, 1 nulls, 2 repels, 3 drains, 4 weak,
// 5 resists, 6 unknown) and its short name, in the panel's order: "Weak to Fire, Ice", "Resists Slash", then whichever
// of the normal and the unknown ones is shorter to name, the other as the rest: "Unknown: Dark", "The rest normal".
// Nothing found yet: "Affinities unknown"; everything found and nothing special: "No weaknesses or resistances".
std::vector<std::string> analyze_affinities(const std::vector<std::pair<int, std::string>>& attrs);
// Full Analysis completion only. Keep manual affinity review and the party shortcut independent.
std::string full_analysis(const std::vector<std::pair<int, std::string>>& attrs, const std::string& navigator_sp);
// Enemies that fell together, in one line: "2 Cowardly Maya, Muttering Tiara defeated". The names in the order they
// first fell; one that fell several times has its count before it.
std::string defeated_line(const std::vector<std::string>& names);
// A countdown's time in words, from its seconds (whole seconds, rounded down as its digits show them): "29 minutes 12
// seconds", "1 minute", "45 seconds". `exact` false says minutes alone from a minute up ("29 minutes"), for a line
// heard every turn.
std::string countdown_text(float seconds, bool exact);
// The mark a countdown passed going from `was` to `now` seconds: every 5 minutes, then 1 minute, 30 and 10 seconds
// (the lowest one passed when it passed several), or -1 for none.
int countdown_mark(float was, float now);
// A target key in a battle GUI state (1 the command wheel, 8 Analyze): -1 the press lowers the game's target index,
// +1 raises it, 0 not a target key there. The wheel: Left / A lower, Right / D raise. Analyze: E / D lower (its next
// target), Q / A raise.
int target_key_step(int gui_state, uint32_t vk);
// The skills in `now` that `was` does not hold (two lists of eight ids, 0 = an empty slot), in `now`'s order.
std::vector<int> new_skills(const uint16_t* now, const uint16_t* was);
// What a Shuffle Time card's face shows, from its type (2 a Major Arcana, 3 a suit card), its rank and the dialog of
// its effect page: "Fool", "Cups 3" (a suit card's number is its rank + 1). "" for a Persona card, whose page names
// it, and for a dialog that is no card's.
std::string card_face(int type, int rank, int dialog);
// A shop's top menu entry by its mode (1-4 the weapon shop's buy lists, 0xC Sell, 7 / 9 / 10 the antique shop's).
std::string shop_mode_name(int mode);
// Why a buy row cannot be bought now: nothing left of its stock, the player carries the maximum (99), or it costs
// more than the player has (`yen` below 0: not known); else just "not now".
const char* cannot_buy_reason(int stock, int have, int price, int yen);
// A battle banner (jyokyohelp_*, by its message name) that repeats what is said already: an ailment taken ("Inflicted
// with Freeze!": the unit's own line says who), an ailment ending ("Status ailment recovered!": the unit's own "is no
// longer charmed" says who and what), and the blank and test entries.
bool banner_said_elsewhere(std::string_view name);
// A command menu's own refusal ("Insufficient SP!", "No target", "Cannot escape!"): BP_BtlGuiComponent,
// BP_BtlGuiShiftSelect, BP_BtlTargetSelect and BP_BtlStrategyInstruct raise them as JyokyoHelp(1, 1, msgNo) whoever is
// acting (message numbers 36 38 193 195 214 232 234 238 434 435), so the unit they carry is nobody's.
bool banner_is_menu_refusal(std::string_view name);
}  // namespace p3a::core
