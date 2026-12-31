#pragma once
#include "core/text_clean.h"

namespace p3a::core {
// Both New Game and the clear-data flow open the same list. Step 1 has the
// starting cursor, step 2 accepts input, and step 3 lingers after confirmation.
constexpr bool difficulty_active(int step, int cursor, bool title_new_game, bool from_clear_data) {
  return (title_new_game || from_clear_data) && (step == 1 || step == 2) && cursor >= 0 && cursor < 5;
}

// A canceled Merciless prompt can leave only the mouse path locked.
enum class DifficultyInput { blocked, keys, direct };
constexpr DifficultyInput difficulty_input(int step, bool enabled, bool locked, bool mouse_locked) {
  if (step != 2 || !enabled || locked) return DifficultyInput::blocked;
  return mouse_locked ? DifficultyInput::keys : DifficultyInput::direct;
}

// Review already includes the focused row, which ends with the first sentence.
inline std::string difficulty_details(std::string_view description) {
  description.remove_prefix(first_sentence(description).size());
  if (description.starts_with(' ')) description.remove_prefix(1);
  return std::string(description);
}
}  // namespace p3a::core
