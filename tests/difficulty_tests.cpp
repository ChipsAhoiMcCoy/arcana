#include "doctest.h"
#include "core/difficulty.h"

using p3a::core::difficulty_active;

TEST_CASE("Merciless previews the localized carryover list without asking for confirmation") {
  using namespace p3a::core;
  bmd::File file;
  file.ok = true;
  file.dialogs.resize(9);
  file.dialogs[6].pages.push_back({"Solo se conserva lo siguiente:\n", {}});
  file.dialogs[8].pages.push_back({"Proceed?", {}});
  CHECK(merciless_warning(file).empty());
  file.dialogs[7].pages.push_back({"Trajes\nRecuerdos\nTiempo de juego\n", {}});
  CHECK(merciless_warning(file) == "Solo se conserva lo siguiente: Trajes. Recuerdos. Tiempo de juego");
  file.dialogs.resize(12);  // Episode Aigis
  CHECK(merciless_warning(file).empty());
}

TEST_CASE("difficulty review adds the rules without repeating the combat summary") {
  using namespace p3a::core;
  std::string full = "Challenging combat. You cannot return. Choose carefully.";
  CHECK(tidy_joins(first_sentence(full) + ". " + difficulty_details(full)) == full);
  CHECK(difficulty_details("One sentence.").empty());
  CHECK(difficulty_details("").empty());
  CHECK(difficulty_details("First\xE3\x80\x82Next") == "Next");
}

TEST_CASE("New Game+ difficulty opens without a title actor") {
  CHECK(difficulty_active(1, 4, false, true));
  CHECK(difficulty_active(2, 4, false, true));
  CHECK_FALSE(difficulty_active(3, 4, false, true));
  CHECK_FALSE(difficulty_active(2, 4, false, false));
}

TEST_CASE("New Game difficulty waits for a valid starting cursor and leaves on confirmation") {
  CHECK_FALSE(difficulty_active(0, 0, true, false));
  CHECK(difficulty_active(1, 2, true, false));
  CHECK(difficulty_active(2, 0, true, false));
  CHECK_FALSE(difficulty_active(2, -1, true, false));
  CHECK_FALSE(difficulty_active(2, 5, true, false));
  CHECK_FALSE(difficulty_active(3, 2, true, false));
}
