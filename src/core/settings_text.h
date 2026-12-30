#pragma once
#include <string>
#include <string_view>
#include <vector>

namespace p3a::core {
// Keep sonar=1 as New for existing files. The menu orders Classic before New.
enum SonarMode { SonarOff, SonarNew, SonarClassic };
struct SonarPreference {
  static std::vector<int> choices() { return {SonarOff, SonarClassic, SonarNew}; }
  SonarMode last = SonarNew;
  // The previous menu stored the choice independently of the on/off switch.
  SonarMode restore(int saved, bool classic) {
    last = classic || saved == SonarClassic ? SonarClassic : SonarNew;
    return saved == SonarOff ? SonarOff : last;
  }
  void select(int mode) {
    if (mode == SonarClassic || mode == SonarNew) last = (SonarMode)mode;
  }
  SonarMode toggle(int mode) const { return mode == SonarOff ? last : SonarOff; }
};

// Device names can repeat and enumeration order can change. Only the endpoint ID goes in the file.
struct OutputDevice { std::string id, name; };
// Put the default first and distinguish identically named devices in a stable order.
void prepare_outputs(std::vector<OutputDevice>& devices);
// -1 means the saved endpoint is missing. Keep that preference until the player changes it.
int output_index(const std::vector<OutputDevice>& devices, std::string_view id);
// One line of the settings file, "key=12" (blanks before the key and around the "=" are fine; anything after the
// number is ignored): true with the key and the value, false for a line that is not one (no "=", no number, a key
// with a blank inside it).
bool parse_setting(const char* line, std::string& key, int& value);
// Where `value` is in the list of values an option offers; the first place when it is not there (the last of two
// equal ones).
int value_index(const std::vector<int>& values, int value);
// The place an option moves to from `at` in a list of `count` values: delta 0 steps forward and wraps past the end,
// +1 / -1 step and stop at the ends. The same place when nothing moves.
int step_index(int at, int count, int delta);
}  // namespace p3a::core
