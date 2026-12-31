#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace p3a::core {

// A system notice can wait for OK even while the conversation behind it has Auto on.
// Exclude questions up front. The window's own input state is checked again before speaking.
inline bool page_takes_confirm(bool own_pace, std::string_view kind, bool question = false) {
  return !own_pace && kind != "Tutorial" && !(kind == "System" && question);
}

inline bool system_notice_ready(int state, bool input_disabled, bool input_locked, int answer_mode) {
  return state == 10 && !input_disabled && !input_locked && answer_mode == 0;
}

// Regular lists take moves during opening and queue OK. A side-by-side prompt
// can spend several seconds in state 5 before even a move registers.
inline bool choice_ready(bool side_by_side, int state, bool input_locked) {
  return !input_locked && (state == 6 || (!side_by_side && state == 5));
}

// The choice window starts each transition in the same tick that consumes its request.
// Status 2 without a close request is normal browsing, including cursor movement.
inline float choice_window_delta(uint8_t status, uint8_t requests, float delta, float scale) {
  bool opening = (status == 0 && (requests & 1)) || status == 1;
  bool closing = (status == 2 && (requests & 2)) || status == 3;
  return (opening || closing) && scale > 1.f ? delta * scale : delta;
}

// The thought bubble closes in four fixed steps. Leave the final step and
// completion to the game's tick, even at the highest menu speed.
inline float thought_close_elapsed(float elapsed, float scale) {
  constexpr float last_step = 3.f / 30.f;
  return scale >= 4.f && elapsed < last_step ? last_step : elapsed;
}

// A reaction can start after the page appears. A start already claimed by an older page
// is not this one's, even when two lines use the same clip.
inline bool claim_voice_start(uint64_t start, uint64_t& used) {
  if (start <= used) return false;
  used = start;
  return true;
}

// The engine-free rules of reading a message page: the names of the buttons it draws as icons, pages that are a list,
// and whether a page's data says the game will voice it.

// The name of a button icon (strings::kIconKeys), or null for an id with none. `pad`: the controller's buttons, else
// the keyboard's keys, which differ by place: W and S in battle for the D-pad's U and O, and in the field the key the
// words `around` the icon call for (the menu: Tab; the map: M; exploring or recovering: Y).
const char* icon_key(int id, bool pad, bool battle, std::string_view around = {});

// Append a placeholder for a message icon. False means the icon is unknown and worth logging.
bool append_icon(std::string& page, int id);

// A page rendered with placeholders, finished. kIconByPlace followed by the icon id's byte stands for a button whose
// key depends on its sentence (from the full stop before it to the one after): named with icon_key. kIconGlyph stands
// for an icon with no name: "a key" between words ("pressing [x] will"), nothing where it runs into a word (an item's
// glyph before its name) or ends the text (a picture closing a line).
inline constexpr char kIconByPlace = '\x02';
inline constexpr char kIconGlyph = '\x01';
std::string finish_icons(std::string page, bool pad, bool battle);

// Keep emoji as id pairs through finish_icons so a cached message can follow the current language.
inline constexpr char kIconEmoji = '\x03';
std::string clean_message(std::string_view page);

// A page whose rows are a list of names ("P4G EX BGM Set" / "P5R EX BGM Set" / ...), joined with commas; "" when it
// is not one. Rows are cleaned and empty ones dropped; a list has two rows or more, no punctuation in any, and every
// row after the first starts with a capital or a digit (prose wraps across rows too, but has its full stops). `joined`
// is the page as rendered, rows joined with spaces: the rows must say the same, or the answer is "".
std::string rows_as_list(const std::vector<std::string>& rows, std::string_view joined);

// Whether a page's BMD data declares a voice. The data opens with message functions: FE, a byte F0 | (1 + argument
// count), the function (table << 5 | index), then two bytes per argument, each stored plus one. The voice function is
// 0x61 (table 3, function 1) with four arguments or more: its first argument 1 (bytes 02 01) marks a voiced line, and
// its fourth is the cue, where 0 (bytes 01 01) means no voice. `any`: any first argument counts (support talk).
// Reads at most `size` bytes and the first 96 bytes' worth of functions.
constexpr int kReactionVoice = 3;   // voice_singleword, e.g. a grunt or laugh
struct PageVoice {
  int type = -1, bank = -1, cue = 0;
  bool whole_line() const {
    // DungeonTalk_Common supplies the type 2 recording. In both stories the floor
    // warnings, treasure hints, gatekeepers and Monad questions reuse it with type 1
    // and different text. Even a long clip need not say what the player sees.
    if (type == 1 && bank == 1 && (cue == 5216 || cue == 5256 || cue == 5302 || cue == 5343)) return false;
    return cue != 0 && type != kReactionVoice;
  }
};
PageVoice page_voice(const uint8_t* data, size_t size, bool any = false);
inline int declared_cue(const uint8_t* data, size_t size, bool any = false) {
  return page_voice(data, size, any).cue;
}
inline bool declares_voice(const uint8_t* data, size_t size, bool any = false) {
  return declared_cue(data, size, any) != 0;
}
inline int declared_voice_type(const uint8_t* data, size_t size) { return page_voice(data, size, true).type; }
inline bool voices_whole_line(const uint8_t* data, size_t size) { return page_voice(data, size, true).whole_line(); }
// Whether a voice `ms` long can say the whole of `text`. Types 1 and 2 play short reactions too: Fuuka's "A dead end.
// Looks like we can't progress any further for now..." on a border floor and her support menu's "Did you need
// something?" declare Voice_Dungeon cues 20134 and 20131, 0.81 s and 0.74 s (2026-12-02), and the lines went unread.
// The fastest whole line is taken as 25 characters a second (40 ms each, spaces not counted); a CJK or Hangul
// character, a syllable or more, counts three.
bool voice_says_text(int ms, std::string_view text);
}  // namespace p3a::core
