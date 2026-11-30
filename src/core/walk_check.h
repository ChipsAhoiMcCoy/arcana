#pragma once
// The menu walk's checks (the dev server's /walk and /widgets; tools/a11y_audit.py): what the mod would say for every
// item of a menu, and what is wrong with it. Engine-free: the host fills WalkItems from its navigator.
#include <string>
#include <string_view>
#include <vector>

namespace p3a::core {

// One navigable item of a menu, as the walk saw it.
struct WalkItem {
  std::string id;            // the node's structural id
  std::string stop;          // its Tab-stop's key
  std::string region;        // its section within the stop, or empty
  std::string label;         // its first announcement part (the control's own name)
  std::string line;          // what a move onto it says, from the item before it in its stop (the first: as a landing)
  int index = 0, count = 0;  // the auto-stamped "n of m", 0 when none
  bool focused = false;      // the menu's focus is on it now
  bool activates = false;    // Enter does something of the mod's own (on_activate)
  bool adjusts = false;      // Left / Right change a value of the mod's own (on_adjust)
  bool has_value = false;    // it declares a value part (announcement kind "value")
  bool value_empty = false;  // ... which says nothing now
  bool has_details = false;  // the review key or the detail buffer has more for it
  std::vector<std::string> flags;   // filled by check_walk
};

// What is suspicious in one spoken line: "empty", "placeholder {0}", "raw id ITEM_NAME_01", "markup <...>",
// "unknown ???", "null word None". Empty when the line looks fine.
std::vector<std::string> text_flags(std::string_view text);

// Flags every item: text_flags on its label and line, "duplicate of #n" for an item whose label repeats an earlier one
// in the same stop and region, "value row says no value" for a declared value part that is empty.
void check_walk(std::vector<WalkItem>& items);

// The lines of `visible` (what the screen shows: widget text, drawn text) that no line of `spoken` covers. Compared
// loosely: case, spacing and punctuation are ignored, and a visible line counts as spoken when it appears inside any
// spoken line. Lines with no letters or digits (decoration) are left out.
std::vector<std::string> unspoken(const std::vector<std::string>& visible, const std::vector<std::string>& spoken);

// A loose comparison key: lowercase letters and digits, single spaces between words.
std::string loose(std::string_view s);

// The walk as text, one item per line ("> " marks the focus, "!" a flagged item), then a summary line.
std::string format_walk(const std::vector<WalkItem>& items);
}  // namespace p3a::core
