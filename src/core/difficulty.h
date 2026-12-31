#pragma once
#include "core/bmd.h"
#include "core/text_clean.h"

namespace p3a::core {
// Both New Game and the clear-data flow open the same list. Step 1 has the
// starting cursor, step 2 accepts input, and step 3 lingers after confirmation.
constexpr bool difficulty_active(int step, int cursor, bool title_new_game, bool from_clear_data) {
  return (title_new_game || from_clear_data) && (step == 1 || step == 2) && cursor >= 0 && cursor < 5;
}

// The main game's BMD_DataInheritance has nine dialogs. The warning and list
// are 6 and 7. Leave 8 (the actual decision) to the game's message window.
// Episode Aigis has a different file of the same name with unrelated dialogs.
inline std::string merciless_warning(const bmd::File& file) {
  if (!file.ok || file.dialogs.size() != 9) return {};
  const auto& warning = file.dialogs[6].pages;
  const auto& list = file.dialogs[7].pages;
  if (warning.empty() || list.empty() || !has_words(warning[0].text) || !has_words(list[0].text)) return {};
  return clean_lines(warning[0].text + "\n" + list[0].text);
}

// Review already includes the focused row and its first sentence.
inline std::string difficulty_details(std::string_view description) {
  description.remove_prefix(first_sentence(description).size());
  if (description.starts_with(' ')) description.remove_prefix(1);
  return std::string(description);
}
}  // namespace p3a::core
