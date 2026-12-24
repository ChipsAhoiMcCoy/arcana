#include "core/settings_text.h"
#include <algorithm>
#include <cstdio>

namespace p3a::core {
void prepare_outputs(std::vector<OutputDevice>& devices) {
  std::ranges::sort(devices, [](const auto& a, const auto& b) {
    return a.name == b.name ? a.id < b.id : a.name < b.name;
  });
  for (size_t i = 0; i < devices.size();) {
    size_t end = i + 1;
    while (end < devices.size() && devices[end].name == devices[i].name) ++end;
    if (end > i + 1)
      for (size_t j = i; j < end; ++j) devices[j].name += " " + std::to_string(j - i + 1);
    i = end;
  }
  devices.insert(devices.begin(), OutputDevice{});
}

int output_index(const std::vector<OutputDevice>& devices, std::string_view id) {
  auto it = std::ranges::find(devices, id, &OutputDevice::id);
  return it == devices.end() ? -1 : (int)(it - devices.begin());
}

bool parse_setting(const char* line, std::string& key, int& value) {
  char k[128]; int v;
  if (sscanf(line, " %127[^= ] = %d", k, &v) != 2) return false;
  key = k;
  value = v;
  return true;
}

int value_index(const std::vector<int>& values, int value) {
  int at = 0;
  for (size_t i = 0; i < values.size(); ++i) if (values[i] == value) at = (int)i;
  return at;
}

int step_index(int at, int count, int delta) {
  if (count <= 0) return at;
  return delta == 0 ? (at + 1) % count : std::clamp(at + delta, 0, count - 1);
}
}  // namespace p3a::core
