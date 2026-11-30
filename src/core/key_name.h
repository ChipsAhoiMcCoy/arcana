#pragma once
#include <string>

namespace p3a::core {
// The name of a key from the game's key configuration, by the code the configuration holds for it: a sprite of the
// game's key-glyph sheet (digits 421-430, letters in keyboard rows from 431, Space 469, the mouse buttons 479-481 and
// 583-584, each layout's own keys up to 582). 0 is a row with no key. A code the sheet has no key for is "key code N".
std::string config_key_name(int code);
// The same for the Gamepad page, whose codes are the controller's glyphs of that sheet (0 is LB there).
std::string config_pad_name(int code);
// A punctuation key by its name ("Period" for VK_OEM_PERIOD), or nullptr for any other key: Windows names them by
// their character (".", "'"), which screen readers often leave silent.
const char* punct_key_name(unsigned vk);
}  // namespace p3a::core
