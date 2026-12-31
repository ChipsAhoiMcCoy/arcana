#pragma once
#include "core/strings.h"
#include <cstdint>

namespace p3a::core {
// The game's six narration slots: 0-1 for a new link, 2-5 for MAX. The first passage
// in each poem covers two lines of the picture. A confirm completes one slot.
struct LinkPoem {
  int first, last;
  static constexpr LinkPoem for_mode(int mode) {
    return mode == 0 ? LinkPoem{0, 1} : mode == 2 ? LinkPoem{2, 5} : LinkPoem{-1, -1};
  }
  int page(const uint8_t* done) const {
    int i = first;
    while (i < last && done[i]) ++i;
    return i;
  }
  static std::string text(int page, int arcana) {
    if (page < 0 || page > 5 || arcana < 1 || arcana > 22) return {};
    auto name = lang::game_text(strings::kArcana[arcana].en);
    return std::vformat(lang::game_text(strings::kLinkPoem[page].en), std::make_format_args(name));
  }
};
}  // namespace p3a::core
