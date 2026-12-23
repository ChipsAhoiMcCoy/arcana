#pragma once
#include <cstddef>
#include <vector>

namespace p3a::core::ad {

// A hold inserts audio frames at a position in the original movie. Both are in 48 kHz samples.
// The release follows the actual position reached, including frame overshoot, against the cumulative
// audio timeline. Rounding each hold to game ticks separately would accumulate drift.
struct Hold { size_t at, extra; };
struct Holds {
  std::vector<Hold> points;
  size_t next = 0, added = 0;
  bool held = false;

  bool valid(size_t source, size_t total) const {
    if (points.empty() || total <= source) return false;
    size_t remaining = total - source, last = 0;
    for (auto h : points) {
      if (h.at <= last || h.at >= source || !h.extra || h.extra > remaining) return false;
      remaining -= h.extra;
      last = h.at;
    }
    return !remaining;
  }

  enum Action { None, Pause, Resume };
  Action step(size_t movie, size_t audio) {
    if (held && audio >= movie + added) {
      held = false;
      return Resume;
    }
    if (!held && next < points.size() && movie >= points[next].at) {
      added += points[next++].extra;
      if (audio < movie + added) {
        held = true;
        return Pause;
      }
    }
    return None;
  }
};
}  // namespace p3a::core::ad
