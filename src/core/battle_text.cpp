#include "core/battle_text.h"
#include "core/strings.h"
#include <format>
#include <map>
#include <string_view>

namespace p3a::core {
std::string turns_text(int n) { return strings::count(n, strings::kTurn, strings::kTurns); }

std::string countdown_text(float seconds, bool exact) {
  int s = seconds > 0 ? (int)seconds : 0, m = s / 60;
  s %= 60;
  auto unit = [](int n, strings::Tr one, strings::Tr many) { return strings::count(n, one, many); };
  if (m == 0) return unit(s, strings::kSecond, strings::kSeconds);
  std::string t = unit(m, strings::kMinute, strings::kMinutes);
  if (exact && s > 0) t += " " + unit(s, strings::kSecond, strings::kSeconds);
  return t;
}

int countdown_mark(float was, float now) {
  if (!(now < was)) return -1;
  int mark = -1;
  auto passed = [&](int t) { if (was > t && now <= t) mark = t; };
  for (int t = ((int)was / 300) * 300; t >= 300; t -= 300) passed(t);
  for (int t : {60, 30, 10}) passed(t);
  return mark;
}

std::string short_attack(std::string name) {
  static constexpr std::string_view tail = " Attack";
  if (name.size() > tail.size() && name.ends_with(tail)) name.resize(name.size() - tail.size());
  return name;
}

std::string sp_drain_line(int sp_type, bool caster, int before, int after, std::string_view name) {
  // Type 13 transfers SP. The caster's cost is a separate decrease, and their recovery
  // can be smaller than the target's loss when they reach maximum SP.
  if (sp_type != kSpDrain || before < 0 || after < 0) return {};
  if (caster && after > before) return strings::fmt(strings::kRecoveredSpFmt, name, after - before);
  if (caster || after >= before) return {};
  return name.empty() ? strings::fmt(strings::kSpDrainedFmt, before - after)
                      : strings::fmt(strings::kLostSpFmt, name, before - after);
}

std::vector<HitWord> hit_words(int popup, const std::vector<HitTarget>& targets, bool first_return) {
  std::vector<HitWord> words;
  uint16_t result = 0;
  for (int i = 0; i < (int)targets.size(); ++i) {
    const auto& t = targets[i];
    if (t.under_popup) result = t.result;
    // The attacker's green HP popup can belong to a reflected hit. Use its own result,
    // never the outgoing affinity or another target's damage popup.
    if (t.absorbed_return && popup == 3) result = 0x400;
    if (first_return && t.reflected) words.push_back({i, strings::kHitRepel});
  }
  // ABtlActor's resolved hit, not the unit's base affinity. A drain looks like healing even at full HP.
  // The return hit's own popup still counts: the attacker can null it, resist it or be weak to it.
  if (result == 0x100) words.push_back({-1, strings::kHitWords[4]});
  else if (result == 0x400) words.push_back({-1, strings::kHitDrain});
  else if (popup >= 5 && popup <= 9) words.push_back({-1, strings::kHitWords[popup - 5]});
  return words;
}

std::vector<std::string> analyze_affinities(const std::vector<std::pair<int, std::string>>& attrs) {
  std::vector<std::string> by[7];
  for (auto& [a, name] : attrs)
    if (a >= 0 && a <= 6 && !name.empty()) by[a].push_back(name);
  auto join = [](const std::vector<std::string>& v) {
    std::string s;
    for (size_t i = 0; i < v.size(); ++i) s += (i ? ", " : "") + v[i];
    return s;
  };
  std::vector<std::string> out;
  if (by[6].size() == attrs.size()) { out.push_back(strings::kAffinitiesUnknown.c_str()); return out; }
  static const int order[] = {4, 5, 1, 2, 3};   // weak, resists, nulls, repels, drains
  for (int a : order)
    if (!by[a].empty()) out.push_back(std::string(strings::kAffinityCap[a]) + " " + join(by[a]));
  const auto &normal = by[0], &unknown = by[6];
  if (unknown.empty()) {
    if (out.empty()) out.push_back(strings::kNoAffinitiesCap.c_str());
    else if (!normal.empty()) out.push_back(strings::kRestNormal.c_str());
  } else if (normal.empty()) {
    out.push_back(out.empty() ? std::string(strings::kAffinitiesUnknown) : std::string(strings::kRestUnknown));
  } else if (unknown.size() <= normal.size()) {
    out.push_back(std::string(strings::kUnknownCap) + ": " + join(unknown));
    out.push_back(strings::kRestNormal.c_str());
  } else {
    out.push_back(std::string(strings::kNormalCap) + ": " + join(normal));
    out.push_back(strings::kRestUnknown.c_str());
  }
  return out;
}

std::string full_analysis(const std::vector<std::pair<int, std::string>>& attrs, const std::string& navigator_sp) {
  std::string s;
  for (const auto& line : analyze_affinities(attrs)) s += (s.empty() ? "" : ". ") + line;
  if (!navigator_sp.empty()) s += ". " + navigator_sp;
  return s;
}

std::string defeated_line(const std::vector<std::string>& names) {
  std::map<std::string, int> count;
  std::vector<std::string> order;
  for (auto& n : names) if (!count[n]++) order.push_back(n);
  std::string s;
  for (auto& n : order) s += (s.empty() ? "" : ", ") + (count[n] > 1 ? std::format("{} {}", count[n], n) : n);
  return std::format("{} {}", s, strings::kDefeated);
}

int target_key_step(int gui_state, uint32_t vk) {
  constexpr uint32_t kLeft = 0x25, kRight = 0x27;   // VK_LEFT, VK_RIGHT
  if (gui_state == 1) return vk == kLeft || vk == 'A' ? -1 : vk == kRight || vk == 'D' ? 1 : 0;
  if (gui_state == 8) return vk == 'E' || vk == 'D' ? -1 : vk == 'Q' || vk == 'A' ? 1 : 0;   // R1 / L1 on the keyboard
  return 0;
}

std::vector<int> new_skills(const uint16_t* now, const uint16_t* was) {
  std::vector<int> out;
  for (int i = 0; now && i < 8; ++i) {
    uint16_t id = now[i];
    bool had = false;
    for (int j = 0; j < 8; ++j) had |= was[j] == id;
    if (id && !had) out.push_back(id);
  }
  return out;
}

// The effect pages' dialogs in the game's message file, in order: 4 Sword, 5 Coin, 6..25 Cup, 26 Wand, 27..39 Fool to
// Hanged Man, 92..98 Temperance to Judgement (there is no Death card).
std::string card_face(int type, int rank, int dialog) {
  int d = dialog;
  if (type == 2) {
    int arcana = d >= 27 && d <= 39 ? d - 26 : d >= 92 && d <= 98 ? d - 77 : 0;
    return arcana ? strings::kArcana[arcana] : "";
  }
  if (type != 3) return {};
  const char* suit = d == 4 ? strings::kSuitSwords : d == 5 ? strings::kSuitCoins : d >= 6 && d <= 25 ? strings::kSuitCups :
                     d == 26 ? strings::kSuitWands : nullptr;
  return suit ? std::format("{} {}", suit, rank + 1) : std::string();
}

std::string shop_mode_name(int mode) {
  switch (mode) {
    case 1: case 2: case 3: case 4: return strings::kWeaponShopMenu[mode - 1].c_str();
    case 0xC: return strings::kWeaponShopMenu[4].c_str();
    case 7: return strings::kAntiqueMenu[0].c_str();
    case 9: return strings::kAntiqueMenu[1].c_str();
    case 10: return strings::kAntiqueMenu[2].c_str();
    default: return std::format("{} {}", strings::kOption, mode);
  }
}

const char* cannot_buy_reason(int stock, int have, int price, int yen) {
  return !stock ? strings::kOutOfStock : have >= 99 ? strings::kCarryingMax
       : price > 0 && yen >= 0 && yen < price ? strings::kNotEnoughYen : strings::kCannotBuy;
}

bool banner_said_elsewhere(std::string_view name) {
  return name.starts_with("jyokyohelp_SET_BAD_") || name == "jyokyohelp_BADSTATUS_REC" || name.starts_with("jyokyohelp_BLANK") ||
         name.starts_with("jyokyohelp_LOCALIZATION");
}

bool banner_is_menu_refusal(std::string_view name) {
  for (std::string_view n : {"jyokyohelp_HP_PLAYER", "jyokyohelp_SP_PLAYER", "jyokyohelp_NO_TARGET", "jyokyohelp_NO_SHIFT",
                             "jyokyohelp_EXCESS", "jyokyohelp_ALREADY", "jyokyohelp_DONTUSE", "jyokyohelp_ESCAPE_IMPOSS",
                             "jyokyohelp_TRG_ORGIAM_SH", "jyokyohelp_TRG_ORGIAM_AI"})
    if (name == n) return true;
  return false;
}
}  // namespace p3a::core
