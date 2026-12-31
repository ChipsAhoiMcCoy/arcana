#include "doctest.h"
#include "core/page_text.h"
#include <cstdint>
#include <string>
#include <vector>

using p3a::core::kIconByPlace;
using p3a::core::kIconGlyph;

TEST_CASE("A delayed reaction cannot claim a previous page's voice start") {
  using p3a::core::claim_voice_start;
  uint64_t used = 0;
  CHECK_FALSE(claim_voice_start(0, used));
  CHECK(claim_voice_start(3, used));
  CHECK_FALSE(claim_voice_start(3, used));
  CHECK_FALSE(claim_voice_start(2, used));
  CHECK(used == 3);
  CHECK(claim_voice_start(4, used));
}

TEST_CASE("Only a page that takes confirm can ask for an end cue") {
  using p3a::core::page_takes_confirm;
  CHECK(page_takes_confirm(false, "Message"));
  CHECK_FALSE(page_takes_confirm(true, "Message"));
  CHECK_FALSE(page_takes_confirm(true, "Mind"));
  CHECK_FALSE(page_takes_confirm(false, "Tutorial"));
  CHECK(page_takes_confirm(false, "System"));
  CHECK_FALSE(page_takes_confirm(false, "System", true));
  CHECK_FALSE(page_takes_confirm(true, "System"));
}

TEST_CASE("Side-by-side answers open for navigation and confirm together") {
  using p3a::core::choice_ready;
  CHECK_FALSE(choice_ready(true, 5, false));
  CHECK_FALSE(choice_ready(true, 6, true));
  CHECK(choice_ready(true, 6, false));
  CHECK_FALSE(choice_ready(true, 8, false));
  CHECK(choice_ready(false, 5, false));  // ordinary list opening, OK can still queue
  CHECK(choice_ready(false, 6, false));
  CHECK_FALSE(choice_ready(false, 5, true));
  CHECK_FALSE(choice_ready(false, 7, false));
}

TEST_CASE("Only an ordinary choice window's opening and closing use menu speed") {
  using p3a::core::choice_window_delta;
  constexpr float dt = 1.f / 60;
  CHECK(choice_window_delta(0, 0, dt, 16) == dt);
  CHECK(choice_window_delta(0, 1, dt, 16) == dt * 16);
  CHECK(choice_window_delta(1, 0, dt, 8) == dt * 8);
  CHECK(choice_window_delta(2, 0x31, dt, 16) == dt);  // open, cursor moving
  CHECK(choice_window_delta(2, 0x33, dt, 16) == dt * 16);
  CHECK(choice_window_delta(3, 0, dt, 4) == dt * 4);
  CHECK(choice_window_delta(4, 3, dt, 16) == dt);
  CHECK(choice_window_delta(1, 1, dt, 1) == dt);  // Off
  CHECK(choice_window_delta(3, 2, 0, 16) == 0);    // paused
}

TEST_CASE("A thought prompt's fixed-step close still runs its final game tick") {
  using p3a::core::thought_close_elapsed;
  constexpr float step = 1.f / 30;
  CHECK(thought_close_elapsed(0, 1) == 0);
  CHECK(thought_close_elapsed(step, 1) == step);
  CHECK(thought_close_elapsed(0, 4) + step >= 4 * step);
  CHECK(thought_close_elapsed(0, 16) < 4 * step);
  CHECK(thought_close_elapsed(4 * step, 16) == 4 * step);
}

TEST_CASE("A fusion unlock waits for the system window to take OK") {
  using p3a::core::system_notice_ready;
  CHECK_FALSE(system_notice_ready(9, false, false, 0));   // sliding in
  CHECK(system_notice_ready(10, false, false, 0));
  CHECK_FALSE(system_notice_ready(10, true, false, 0));
  CHECK_FALSE(system_notice_ready(10, false, true, 0));
  CHECK_FALSE(system_notice_ready(10, false, false, 1));  // yes/no without a question mark
  CHECK_FALSE(system_notice_ready(11, false, false, 0));  // already advanced
}

TEST_CASE("icon_key names a button for the keyboard or the controller") {
  using p3a::core::icon_key;
  CHECK(std::string(icon_key(113, false, false)) == "Space");
  CHECK(std::string(icon_key(113, true, false)) == "A");
  CHECK(std::string(icon_key(121, false, false)) == "I, J, K and L");
  CHECK(std::string(icon_key(119, true, false)) == "the right stick button");
  CHECK(icon_key(137, false, false) == nullptr);
  CHECK(icon_key(0, true, true) == nullptr);
}
TEST_CASE("icon_key: the keyboard's keys by place") {
  using p3a::core::icon_key;
  CHECK(std::string(icon_key(104, false, true)) == "W");
  CHECK(std::string(icon_key(104, false, false)) == "U");
  CHECK(std::string(icon_key(105, false, true)) == "S");
  CHECK(std::string(icon_key(105, false, false)) == "O");
  CHECK(std::string(icon_key(104, true, true)) == "D-pad up");
  CHECK(std::string(icon_key(112, false, false)) == "E");
  CHECK(std::string(icon_key(112, false, false, "opening the Menu with")) == "Tab");
  CHECK(std::string(icon_key(112, false, true, "opening the menu with")) == "E");   // in battle the words do not count
  CHECK(std::string(icon_key(112, true, false, "opening the menu with")) == "Y");
  CHECK(std::string(icon_key(114, false, false, "will display a map")) == "M");
  CHECK(std::string(icon_key(114, false, false, "the previous page")) == "Q");
  CHECK(std::string(icon_key(117, false, false, "during exploration")) == "Y");
  CHECK(std::string(icon_key(117, false, false, "to Auto-Recover")) == "Y");
  CHECK(std::string(icon_key(117, false, false, "the next page")) == "E");
}
TEST_CASE("icon_key: a battle tutorial's keys, wherever it is read (the game's own glyphs, 2026-11-15)") {
  using p3a::core::icon_key;
  CHECK(std::string(icon_key(108, false, false, "Pressing  during battle will let you Rush through combat")) == "Tab");
  CHECK(std::string(icon_key(108, false, false, "You can save from the menu or by pressing ")) == "H");
  CHECK(std::string(icon_key(117, false, false, "During battle, press  for an Assist")) == "F");
  CHECK(std::string(icon_key(117, false, true, "then press Q or  to change Personas")) == "E");
  CHECK(std::string(icon_key(117, false, false, "You can press  during an exploration to automatically recover HP")) == "Y");
  CHECK(std::string(icon_key(118, false, false, "Press  to activate your Theurgy")) == "T");
  CHECK(std::string(icon_key(118, false, false, "Hold  to dash")) == "Shift");
  CHECK(std::string(icon_key(104, false, false, "While in battle, press  to open the Tactics menu")) == "W");
  CHECK(std::string(icon_key(104, false, false, "Hold  to focus your view closer in on the protagonist")) == "U");
  CHECK(std::string(icon_key(109, false, false, "Press  while on the Analyze screen")) == "N");
  CHECK(std::string(icon_key(111, false, false, "You can swing your sword by pressing  while exploring")) == "Ctrl");
  CHECK(std::string(icon_key(111, false, true, "press  to use an item")) == "R");
  CHECK(std::string(icon_key(117, true, false, "During battle, press  for an Assist")) == "RB");
}
TEST_CASE("finish_icons names a button from its own sentence") {
  using p3a::core::finish_icons;
  std::string menu = std::string("Turn pages with ") + kIconByPlace + (char)114 + ". Pressing " + kIconByPlace + (char)114 + " will display a map.";
  CHECK(finish_icons(menu, false, false) == "Turn pages with Q. Pressing M will display a map.");
  CHECK(finish_icons(menu, true, false) == "Turn pages with LB. Pressing LB will display a map.");
  CHECK(finish_icons(menu, false, true) == "Turn pages with Q. Pressing Q will display a map.");
  CHECK(finish_icons("No icons here.", false, false) == "No icons here.");
  CHECK(finish_icons("", false, false) == "");
  std::string accent = std::string("Caf\xC3\xA9: open the menu with ") + kIconByPlace + (char)112;
  CHECK(finish_icons(accent, false, false) == "Caf\xC3\xA9: open the menu with Tab");
}
TEST_CASE("message emoji are always named alongside keyboard and controller buttons") {
  using namespace p3a::core;
  std::string page = "Win! ";
  CHECK(append_icon(page, 146));   // Game Parade
  page += " Have fun ";
  CHECK(append_icon(page, 137));
  page += " with friends! Press ";
  CHECK(append_icon(page, 113));
  page += " to play.";
  const auto keyboard = finish_icons(page, false, false);
  const auto pad = finish_icons(page, true, false);
  CHECK(clean_message(keyboard) == "Win! star Have fun smiling face with friends! Press Space to play.");
  CHECK(clean_message(pad) == "Win! star Have fun smiling face with friends! Press A to play.");
}
TEST_CASE("message emoji keep their order and repetitions, including emoji-only subjects") {
  using namespace p3a::core;
  std::string stars;
  for (int i = 0; i < 3; ++i) CHECK(append_icon(stars, 146));
  auto title = finish_icons(stars + " GAMES " + stars, false, false);
  CHECK(clean_message(title) == "star star star GAMES star star star");
  std::string icons;
  for (int id = 132; id <= 158; ++id) CHECK(append_icon(icons, id));
  CHECK(clean_message(icons) == "heart broken heart kiss mark up arrow thumbs up smiling face worried face with sweat "
        "surprised face sun cloud umbrella lightning bolt snowman rainbow star full moon crescent moon hamburger cup of coffee "
        "movie camera pill mail envelope gift yen sign house dog face cat face");
  std::string text = "Here's a ";
  CHECK(append_icon(text, 154));
  text += "!";
  CHECK(append_icon(text, 158));
  CHECK(clean_message(text) == "Here's a gift! cat face");
  CHECK(clean_message(text + kIconEmoji) == "Here's a gift! cat face");
}
TEST_CASE("finish_icons: an icon with no name") {
  using p3a::core::finish_icons;
  // Message rows are already joined with spaces here. A sentence ending isn't a word before a button.
  std::string lines = std::string("Win! ") + kIconGlyph + " Play again? " + kIconGlyph + " Good luck. " + kIconGlyph + " Thanks!";
  CHECK(finish_icons(lines, false, false) == "Win! Play again? Good luck. Thanks!");
  std::string prompt = "pressing ";
  CHECK_FALSE(p3a::core::append_icon(prompt, 999));
  CHECK(finish_icons(prompt + " will", false, false) == "pressing a key will");
  CHECK(finish_icons(std::string("a ") + kIconGlyph + "Twilight Fragment", false, false) == "a Twilight Fragment");
  CHECK(finish_icons(std::string("See you") + kIconGlyph, false, false) == "See you");
  CHECK(finish_icons(std::string("") + kIconGlyph + " " + kIconGlyph + " go", true, false) == "go");
  // Unknown pictures, unlike identified emoji, remain silent even in groups.
  const std::string g3(3, kIconGlyph);
  CHECK(finish_icons(g3 + " GAMES " + g3, false, false) == "GAMES");
  CHECK(finish_icons(std::string("press ") + kIconGlyph + kIconGlyph + " to go", false, false) == "press to go");
}
TEST_CASE("rows_as_list joins a page of names with commas") {
  using p3a::core::rows_as_list;
  CHECK(rows_as_list({"P4G EX BGM Set", "P5R EX BGM Set", "2 Costumes"}, "P4G EX BGM Set P5R EX BGM Set 2 Costumes") ==
        "P4G EX BGM Set, P5R EX BGM Set, 2 Costumes");
  CHECK(rows_as_list({"  First  ", "", "Second"}, "First Second") == "First, Second");   // rows are cleaned, empty ones dropped
  CHECK(rows_as_list({"\xC3\x89t\xC3\xA9", "Hiver"}, "\xC3\x89t\xC3\xA9 Hiver") == "\xC3\x89t\xC3\xA9, Hiver");
}
TEST_CASE("rows_as_list leaves prose and single rows alone") {
  using p3a::core::rows_as_list;
  CHECK(rows_as_list({"Only one"}, "Only one") == "");
  CHECK(rows_as_list({}, "") == "");
  CHECK(rows_as_list({"The door is", "locked."}, "The door is locked.") == "");          // punctuation
  CHECK(rows_as_list({"A long line that", "wraps here"}, "A long line that wraps here") == "");   // a row in lower case
  CHECK(rows_as_list({"Alpha", "Beta"}, "Alpha Beta Gamma") == "");                        // not what the page said
  CHECK(rows_as_list({"Alpha", "\xC3\xA9t\xC3\xA9"}, "Alpha \xC3\xA9t\xC3\xA9") == "");   // only ASCII capitals and digits open a row
}
TEST_CASE("declares_voice reads the voice function of a page's data") {
  using p3a::core::declares_voice;
  // FE F7 61: function 0x61 with six arguments; the first is 1 (02 01), the fourth the cue.
  const uint8_t voiced[] = {0xFE, 0xF7, 0x61, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x03, 0x01, 0x01, 0x01, 0x01, 0x01, 'H', 'i'};
  const uint8_t no_cue[] = {0xFE, 0xF7, 0x61, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 'H', 'i'};
  const uint8_t other[] = {0xFE, 0xF7, 0x61, 0x04, 0x01, 0x01, 0x01, 0x01, 0x01, 0x03, 0x01, 0x01, 0x01, 0x01, 0x01, 'H', 'i'};
  CHECK(declares_voice(voiced, sizeof voiced));
  CHECK_FALSE(declares_voice(no_cue, sizeof no_cue));
  CHECK_FALSE(declares_voice(other, sizeof other));          // another first argument: not a voiced line...
  CHECK(declares_voice(other, sizeof other, true));          // ...unless any first argument counts
  CHECK_FALSE(declares_voice(no_cue, sizeof no_cue, true));
}
TEST_CASE("declares_voice walks the functions before the voice one and stops at text") {
  using p3a::core::declares_voice;
  // FE F2 25 xx xx: a function with one argument, then the voice function.
  const uint8_t second[] = {0xFE, 0xF2, 0x25, 0x05, 0x01, 0xFE, 0xF7, 0x61, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 'A'};
  CHECK(declares_voice(second, sizeof second));
  const uint8_t text[] = {'H', 'e', 'l', 'l', 'o', 0};
  CHECK_FALSE(declares_voice(text, sizeof text));
  const uint8_t few_args[] = {0xFE, 0xF4, 0x61, 0x02, 0x01, 0x01, 0x01, 0x05, 0x01, 'A', 'B', 'C'};   // three arguments: no cue
  CHECK_FALSE(declares_voice(few_args, sizeof few_args));
  const uint8_t bad[] = {0xFE, 0x17, 0x61, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x03, 0x01};   // not a function header
  CHECK_FALSE(declares_voice(bad, sizeof bad));
  const uint8_t cut[] = {0xFE, 0xF7, 0x61, 0x02, 0x01};   // ends before the cue
  CHECK_FALSE(declares_voice(cut, sizeof cut));
  CHECK_FALSE(declares_voice(nullptr, 0));
  CHECK_FALSE(declares_voice(cut, 0));
}

TEST_CASE("declared_cue gives the voice function's cue") {
  using p3a::core::declared_cue;
  const uint8_t two[] = {0xFE, 0xF7, 0x61, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x03, 0x01, 0x01, 0x01, 0x01, 0x01, 'H', 'i'};
  CHECK(declared_cue(two, sizeof two) == 2);
  const uint8_t big[] = {0xFE, 0xF7, 0x61, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x0B, 0x03, 0x01, 0x01, 0x01, 0x01, 'H', 'i'};
  CHECK(declared_cue(big, sizeof big) == 10 + 2 * 256);   // the second byte is the high byte
  // Mitsuru on the Overhead Bridge (2026-11-15): bytes 0x11 0x28 are cue 10000, the cue the voice block played.
  const uint8_t radio[] = {0xFE, 0xF7, 0x61, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x11, 0x28, 0x01, 0x01, 0x01, 0x01, 'H', 'i'};
  CHECK(declared_cue(radio, sizeof radio) == 10000);
  const uint8_t none[] = {0xFE, 0xF7, 0x61, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 'H', 'i'};
  CHECK(declared_cue(none, sizeof none) == 0);
  CHECK(declared_cue(nullptr, 0) == 0);
}

TEST_CASE("declared_voice_type tells a reaction from a whole voiced line") {
  using p3a::core::declared_voice_type;
  using p3a::core::voices_whole_line;
  // AST_DNG_MONORAIL_10, Junpei's "Alright, bring on the big one!": type 3 (04 01), third argument 00 00, cue 2110
  // (47 09): a voice_singleword reaction.
  const uint8_t reaction[] = {0xFE, 0xF7, 0x61, 0x04, 0x01, 0x01, 0x01, 0x00, 0x00, 0x47, 0x09, 0x01, 0x01, 0x01, 0x01, 'A'};
  CHECK(declared_voice_type(reaction, sizeof reaction) == p3a::core::kReactionVoice);
  CHECK_FALSE(voices_whole_line(reaction, sizeof reaction));
  // Tartarus chatter: type 2 (03 01), a Voice_Dungeon line.
  const uint8_t chatter[] = {0xFE, 0xF7, 0x61, 0x03, 0x01, 0x01, 0x01, 0x02, 0x01, 0x47, 0x09, 0x01, 0x01, 0x01, 0x01, 'A'};
  CHECK(declared_voice_type(chatter, sizeof chatter) == 2);
  CHECK(voices_whole_line(chatter, sizeof chatter));
  // Story dialogue: type 1 (02 01).
  const uint8_t story[] = {0xFE, 0xF7, 0x61, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x03, 0x01, 0x01, 0x01, 0x01, 0x01, 'H', 'i'};
  CHECK(declared_voice_type(story, sizeof story) == 1);
  // No cue, no voice function, or another function first.
  const uint8_t no_cue[] = {0xFE, 0xF7, 0x61, 0x04, 0x01, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 'A'};
  CHECK(declared_voice_type(no_cue, sizeof no_cue) == -1);
  CHECK_FALSE(voices_whole_line(no_cue, sizeof no_cue));
  const uint8_t text[] = {'H', 'i', 0};
  CHECK(declared_voice_type(text, sizeof text) == -1);
  const uint8_t second[] = {0xFE, 0xF2, 0x25, 0x05, 0x01, 0xFE, 0xF7, 0x61, 0x04, 0x01, 0x01, 0x01, 0x00, 0x00, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 'A'};
  CHECK(declared_voice_type(second, sizeof second) == 3);
  CHECK(declared_voice_type(nullptr, 0) == -1);
}

TEST_CASE("a reused dungeon warning still has a voice start but needs its own text read") {
  using namespace p3a::core;
  // The clip is long enough for the short Monad question. Duration alone would suppress it.
  CHECK(voice_says_text(2584, "Are you ready for this fight?"));
  for (int cue : {5216, 5256, 5302, 5343}) {
    uint8_t page[] = {0xFE, 0xF7, 0x61, 2, 1, 1, 1, 2, 1, uint8_t(1 + cue % 256), uint8_t(1 + cue / 256), 1, 1, 1, 1};
    CHECK(declared_cue(page, sizeof page) == cue);
    CHECK_FALSE(page_voice(page, sizeof page).whole_line());
    CHECK_FALSE(voices_whole_line(page, sizeof page));
    page[3] = 3;   // the matching type 2 chatter
    CHECK(voices_whole_line(page, sizeof page));
    page[3] = 2;
    page[7] = 1;   // same number in an event
    CHECK(voices_whole_line(page, sizeof page));
  }
}

TEST_CASE("voice_says_text tells a short reaction from a voice that says the line") {
  using p3a::core::voice_says_text;
  // Fuuka on a border floor and in her support menu: Voice_Dungeon cues 20134 (807 ms) and 20131 (739 ms).
  CHECK_FALSE(voice_says_text(807, "A dead end. Looks like we can't progress any further for now..."));
  CHECK_FALSE(voice_says_text(739, "Did you need something?"));
  CHECK(voice_says_text(3000, "A dead end. Looks like we can't progress any further for now..."));
  CHECK(voice_says_text(400, "Hm?"));
  // A CJK character counts three, the full-width question mark one: 520 ms.
  CHECK(voice_says_text(800, "\xE4\xBD\x95\xE3\x81\x8B\xE7\x94\xA8\xE4\xBA\x8B\xEF\xBC\x9F"));
  CHECK_FALSE(voice_says_text(500, "\xE4\xBD\x95\xE3\x81\x8B\xE7\x94\xA8\xE4\xBA\x8B\xEF\xBC\x9F"));
}
