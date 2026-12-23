#pragma once
#include <algorithm>
#include <cmath>

namespace p3a::core::ad {
// Movie seconds. The native player can coast a frame after Pause so the return starts
// at the actual held position. Always recover full level before the next spoken line.
struct Fade {
  double at, down, up;
  bool valid(double previous_end, double length) const {
    return std::isfinite(at) && down > 0 && up > 0 && at - down > previous_end && at + up < length;
  }
  static float ease(double x) {
    x = std::clamp(x, 0., 1.);
    return float(x * x * (3 - 2*x));
  }
  float leaving(double t) const { return ease((at - t) / down); }
  float returning(double t, double start) const {
    if (start >= at + up) return 1;
    return ease((t - start) / (at + up - start));
  }
};
}  // namespace p3a::core::ad
