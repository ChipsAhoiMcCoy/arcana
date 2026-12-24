#pragma once
#include "core/list_window.h"
#include "core/strings.h"
#include <cstdint>

namespace p3a::core {
// Be Blue V and fusion inheritance use the same six-row window. The two costs
// are amounts for this character. The skill table gives the HP percentage.
struct PersonaSkillChoice {
  uint16_t id, hp, sp, chosen;

  std::string cost() const {
    if (hp) return std::format("{} {}", hp, strings::kHP);
    if (sp) return std::format("{} {}", sp, strings::kSP);
    return {};
  }
};
static_assert(sizeof(PersonaSkillChoice) == 8);

struct PersonaSkillList {
  const PersonaSkillChoice* data = nullptr;
  int count = 0, row = -1, top = 0;
  static constexpr int visible = 6;

  int index() const {
    if (row < 0 || row >= visible || top < 0 || top >= count || row >= count - top) return -1;
    return top + row;
  }
  int skill(int i) const { return i >= 0 && i < count ? data[i].id : 0; }
  int top_for(int i) const { return scroll_top(i, top, visible, count); }
};
}  // namespace p3a::core
