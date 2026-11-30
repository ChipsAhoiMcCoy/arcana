#include "doctest.h"
#include "core/key_name.h"
#include "core/log_index.h"

TEST_CASE("config_key_name: the game's defaults") {
  using p3a::core::config_key_name;
  CHECK(config_key_name(432) == "W");
  CHECK(config_key_name(442) == "S");
  CHECK(config_key_name(441) == "A");
  CHECK(config_key_name(443) == "D");
  CHECK(config_key_name(452) == "C");
  CHECK(config_key_name(431) == "Q");
  CHECK(config_key_name(433) == "E");
  CHECK(config_key_name(454) == "B");
  CHECK(config_key_name(469) == "Space");
}
TEST_CASE("config_key_name: the ends of each keyboard row and codes with no name") {
  using p3a::core::config_key_name;
  CHECK(config_key_name(440) == "P");
  CHECK(config_key_name(449) == "L");
  CHECK(config_key_name(450) == "Z");
  CHECK(config_key_name(456) == "M");
  CHECK(config_key_name(-1) == "key code -1");
  CHECK(config_key_name(420) == "key code 420");
  CHECK(config_key_name(585) == "key code 585");
}
TEST_CASE("config_key_name: every other key of the glyph sheet by what it is") {
  using p3a::core::config_key_name;
  CHECK(config_key_name(0) == "no key");
  CHECK(config_key_name(421) == "1");
  CHECK(config_key_name(430) == "0");
  CHECK(config_key_name(457) == "Minus");
  CHECK(config_key_name(470) == "Backspace");
  CHECK(config_key_name(473) == "Left Shift");
  CHECK(config_key_name(476) == "Right Ctrl");
  CHECK(config_key_name(482) == "Enter");
  CHECK(config_key_name(483) == "Numpad 1");
  CHECK(config_key_name(492) == "Numpad 0");
  CHECK(config_key_name(583) == "Left mouse button");
  CHECK(config_key_name(584) == "Right mouse button");
  CHECK(config_key_name(479) == "Middle mouse button");
  CHECK(config_key_name(481) == "Mouse button 5");
  CHECK(config_key_name(528) == "Left Shift");   // German "Umsch"
  CHECK(config_key_name(539) == "Enter");        // Spanish "Entrar"
  CHECK(config_key_name(498) == "\xC3\xA9");     // French e acute
  CHECK(config_key_name(540) == "\xD0\xB9");     // Russian short i, the first Cyrillic key
  CHECK(config_key_name(571) == "\xD1\x8E");     // Russian yu, the last
}
TEST_CASE("log_record_index counts a log row from the newest record") {
  using p3a::core::log_record_index;
  // Six entries in the game's log, six records: row for row.
  CHECK(log_record_index(5, 6, 0, 6) == 5);
  CHECK(log_record_index(0, 6, 0, 6) == 0);
  // The game's log is longer than this session's records: its oldest rows have none.
  CHECK(log_record_index(5, 6, 0, 2) == 1);
  CHECK(log_record_index(4, 6, 0, 2) == 0);
  CHECK(log_record_index(3, 6, 0, 2) == -1);
  // The page on screen is recorded but not yet in the game's log: one record is skipped.
  CHECK(log_record_index(5, 6, 1, 7) == 5);
  CHECK(log_record_index(0, 6, 1, 7) == 0);
  CHECK(log_record_index(5, 6, 1, 1) == -1);
  // One entry, no records, and a row past the end.
  CHECK(log_record_index(0, 1, 0, 1) == 0);
  CHECK(log_record_index(0, 1, 0, 0) == -1);
  CHECK(log_record_index(6, 6, 0, 6) == -1);
}

TEST_CASE("punct_key_name: punctuation keys by name, others left to Windows") {
  using p3a::core::punct_key_name;
  CHECK(std::string(punct_key_name(0xBE)) == "Period");
  CHECK(std::string(punct_key_name(0xDE)) == "Apostrophe");
  CHECK(std::string(punct_key_name(0xDB)) == "Left bracket");
  CHECK(punct_key_name('K') == nullptr);
  CHECK(punct_key_name(0x70) == nullptr);   // F1
}
TEST_CASE("config_pad_name: the Gamepad page's glyphs") {
  using p3a::core::config_pad_name;
  CHECK(config_pad_name(0) == "LB");
  CHECK(config_pad_name(5) == "Left stick");
  CHECK(config_pad_name(10) == "A");
  CHECK(config_pad_name(11) == "B");
  CHECK(config_pad_name(15) == "Menu button");
  CHECK(config_pad_name(364) == "D-pad up");
  CHECK(config_pad_name(17) == "D-pad down");
  CHECK(config_pad_name(367) == "D-pad left");
  CHECK(config_pad_name(3) == "D-pad right");
  CHECK(config_pad_name(313) == "Cross");
  CHECK(config_pad_name(999) == "key code 999");
}
