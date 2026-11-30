#pragma once
#include <string>
#include <string_view>

namespace p3a::core::tutorial {
// What a tutorial window's picture shows (tutorial_entries.inc), by its texture's name ("T_UI_Tutorial_Daily_280"),
// in the mod's language; "" for a picture with no description.
std::string picture(std::string_view texture);
int pictures();   // how many are described
}  // namespace p3a::core::tutorial
