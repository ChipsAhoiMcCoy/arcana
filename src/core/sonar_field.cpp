// Altered from Grim Dark (GD Access) by Austin Hicks; zlib, see LICENSES/. This is not the original software.
#include "core/sonar_field.h"
#include <algorithm>
#include <cmath>

namespace p3a::core {

void SonarField::choose(std::vector<Item>& items, float range) {
  // The scan looks past the range so a point can start as the player approaches.
  // Keep every point in range. update() spaces out starts of the same sound.
  std::erase_if(items, [range](const Item& p) { return !p.unlimited && p.dist > range; });
}

double FieldParams::period_for(float dist) const {
  float lo = dist_near > 0.01f ? dist_near : 0.01f;
  float hi = dist_far > lo ? dist_far : lo + 0.01f;
  float d = std::clamp(dist, lo, hi);
  double u = (d - lo) / (hi - lo);
  return std::lerp(period_near, period_far, u);
}

float background_gain(float nearest, float distance) {
  // Keep neighbours together. Ease the reduction in over distance on both sides of
  // the comparison so passing a doorway never knocks every other sound down by 10 dB.
  float close = std::clamp((2.5f - nearest) / 2.5f, 0.0f, 1.0f);
  float farther = std::clamp((distance - nearest - 1.0f) / 3.0f, 0.0f, 1.0f);
  return 1.0f - 0.35f * close * farther;
}

static double hash01(unsigned id) {   // a stable fraction in [0, 1) per id: neighbouring ids land far apart
  unsigned h = id * 2654435761u; h ^= h >> 15; h *= 2246822519u; h ^= h >> 13;
  return (double)(h & 0xffffffu) / (double)0x1000000u;
}

std::vector<SonarField::Ping> SonarField::update(const std::vector<Item>& items, double now, double horizon) {
  const double until = now + (horizon > 0.0 ? horizon : 0.0);
  std::vector<Ping> out;
  const bool running = started_;
  started_ = true;
  struct Due { const Item* it; double overdue; };
  std::vector<Due> due;
  for (const Item& it : items) {
    double T = std::max(params_.period_for(it.dist), 0.01);
    auto [found, added] = slots_.try_emplace(it.id);
    Slot& s = found->second;
    if (added) {
      // New arrivals are heard immediately. On entry stagger the field by at most
      // one near beat, so a distant point cannot spend its whole approach waiting.
      s = Slot{running ? now : now + hash01(it.id) * std::min(T, params_.period_near), -1e9, now, it.kind, false};
    } else {
      s.last_seen = now;
      s.kind = it.kind;
      if (s.played) s.want = s.last_start + T;
    }
    if (until >= s.want) due.push_back({&it, (now - s.want) / T});
  }
  // Keep an absent point's beat during a brief range crossing without rebuilding
  // the map (and allocating a node for every point) on every frame.
  std::erase_if(slots_, [&](const auto& entry) { return now - entry.second.last_seen > params_.grace_s; });
  // Most overdue first, then nearest. Reserve the first free sample in
  // this horizon instead of waiting until a frame after the gap has elapsed.
  std::sort(due.begin(), due.end(), [](const Due& a, const Due& b) {
    return a.overdue != b.overdue ? a.overdue > b.overdue : a.it->dist < b.it->dist;
  });
  for (const Due& d : due) {
    Slot& s = slots_.at(d.it->id);
    double start = std::max(s.want, now);
    for (const auto& [id, slot] : slots_)
      if (id != d.it->id && slot.kind == d.it->kind)
        start = std::max(start, slot.last_start + params_.collide_s);
    if (start > until) continue;
    s.played = true; s.last_start = start;
    out.push_back({d.it->id, d.it->kind, start});
  }
  return out;
}

void SonarField::reset() { slots_.clear(); started_ = false; }

}  // namespace p3a::core
