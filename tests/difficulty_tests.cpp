#include "doctest.h"
#include "core/difficulty.h"

using p3a::core::difficulty_active;

TEST_CASE("declining Merciless restores key and pad navigation while mouse selection is locked") {
  using namespace p3a::core;
  CHECK(difficulty_input(1, true, false, false) == DifficultyInput::blocked);
  CHECK(difficulty_input(2, true, false, false) == DifficultyInput::direct);
  CHECK(difficulty_input(2, false, false, true) == DifficultyInput::blocked);
  CHECK(difficulty_input(2, true, false, true) == DifficultyInput::keys);
  CHECK(difficulty_input(2, true, true, true) == DifficultyInput::blocked);
  CHECK(difficulty_input(3, true, false, true) == DifficultyInput::blocked);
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
