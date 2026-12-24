#pragma once
#include <span>
#include <vector>

namespace p3a::core {
// Degrees clockwise from north. Only the stick uses the spread bearings. Audio and
// navigation always use the original places. Input and output are in the same order.
std::vector<float> scan_centers(std::span<const float> bearings);
int scan_pick(std::span<const float> centers, float angle, int current = -1);

inline constexpr float kScanDeadzone = 0.55f;

// Up and up-left select All. The other six directions follow the list clockwise from up-right.
struct ScanWheel {
  // Resume is the first scan on leaving the layer with the stick still tilted.
  enum class Action { Idle, Choose, Hold, Resume, Scan };
  int sector = 0;
  Action update(bool layer, float radius, float angle);

 private:
  bool choosing = false;
};
}  // namespace p3a::core
