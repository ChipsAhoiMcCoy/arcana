#include "core/radial_scan.h"
#include "core/poi_text.h"
#include <algorithm>
#include <cmath>
#include <numeric>

namespace p3a::core {
std::vector<float> scan_centers(std::span<const float> bearings) {
  const int n = (int)bearings.size();
  std::vector<float> centers(bearings.begin(), bearings.end());
  if (n < 2) return centers;
  std::vector<int> order(n);
  std::iota(order.begin(), order.end(), 0);
  for (float& b : centers) b -= 360.0f * std::floor(b / 360.0f);
  std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return centers[a] < centers[b]; });

  // Give even coincident points room to aim. Keep at least a quarter turn free for
  // natural gaps on very busy maps. Subtracting i * gap turns the spacing constraint
  // into ordinary ascending order. Pool adjacent violations at their mean to move
  // the crowded points as little as possible (least squares).
  const double gap = std::min(5.0, 270.0 / n);
  struct Group { double mean; int size; };
  std::vector<Group> groups;
  // Include a turn on either side so a cluster across north is treated like any
  // other. A merged group spans at most one turn, since n * gap < 360.
  for (int i = 0; i < 3 * n; ++i) {
    Group g{centers[order[i % n]] + 360.0 * (i / n - 1) - i * gap, 1};
    while (!groups.empty() && groups.back().mean > g.mean) {
      const auto prev = groups.back();
      groups.pop_back();
      g.mean = (prev.mean * prev.size + g.mean * g.size) / (prev.size + g.size);
      g.size += prev.size;
    }
    groups.push_back(g);
  }
  int i = 0;
  for (auto g : groups) {
    for (int end = i + g.size; i < end; ++i)
      if (i >= n && i < 2 * n) centers[order[i - n]] = (float)(g.mean + i * gap);
  }
  // In a stack, give the nearest point first choice of the new slots. With
  // three points due north, a fresh push straight up should still find it.
  for (int start = 0; start < n;) {
    int end = start + 1;
    const float at = bearings[order[start]];
    while (end < n && std::remainder(bearings[order[end]] - at, 360.0f) == 0) ++end;
    if (end - start > 1) {
      std::vector<float> slots;
      for (int j = start; j < end; ++j) slots.push_back(centers[order[j]]);
      std::stable_sort(slots.begin(), slots.end(), [at](float a, float b) {
        return std::fabs(std::remainder(a - at, 360.0f)) < std::fabs(std::remainder(b - at, 360.0f));
      });
      for (int j = start; j < end; ++j) centers[order[j]] = slots[j - start];
    }
    start = end;
  }
  return centers;
}

static float separation(float a, float b) { return std::fabs(std::remainder(a - b, 360.0f)); }

int scan_pick(std::span<const float> centers, float angle, int current) {
  int best = -1;
  float error = 361;
  for (int i = 0; i < (int)centers.size(); ++i) {
    float d = separation(centers[i], angle);
    if (d < error) { best = i; error = d; }
  }
  if (best < 0 || current < 0 || current >= (int)centers.size() || best == current) return best;
  // Resist hand jitter at the boundary, but never hold past a neighbor's center.
  float margin = std::min(4.0f, 0.4f * separation(centers[current], centers[best]));
  return separation(centers[current], angle) <= error + margin ? current : best;
}

ScanWheel::Action ScanWheel::update(bool layer, float radius, float angle) {
  if (!layer) {
    const bool resume = choosing;
    choosing = false;
    if (radius < kScanDeadzone) return Action::Idle;
    return resume ? Action::Resume : Action::Scan;
  }
  // Take a deliberate return toward center to end a wheel gesture.
  if (radius < (choosing ? 0.40f : kScanDeadzone)) {
    choosing = false;
    return Action::Idle;
  }
  // Keep the original directions and extend All over the former Doors sector.
  // Crossing between up and up-left must not repeat the announcement.
  if (choosing && (separation(angle, sector * 45.0f) <= 26.0f ||
                   (sector == 0 && separation(angle, -45.0f) <= 26.0f))) return Action::Hold;
  choosing = true;
  const int direction = compass_point(angle);
  sector = direction == 7 ? 0 : direction;
  return Action::Choose;
}
}  // namespace p3a::core
