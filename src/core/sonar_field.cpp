// Altered from Grim Dark (GD Access) by Austin Hicks; zlib, see LICENSES/. This is not the original software.
#include "core/sonar_field.h"
#include <algorithm>
#include <cmath>

namespace p3a::core {

SonarSolo SonarField::stick_solo(const std::vector<Item>& audible, int point, int kind) {
  const bool field = point >= 0 && kind >= 0 && std::any_of(audible.begin(), audible.end(), [&](const Item& item) {
    return item.id == (unsigned)point && item.kind == kind;
  });
  return {true, point, field};
}

void SonarField::choose(std::vector<Item>& items, float range) {
  // The scan looks past the range so a point can start as the player approaches.
  // Keep every point in range. update() spaces out starts of the same sound.
  std::erase_if(items, [range](const Item& p) { return !p.unlimited && p.dist > range; });
}

double FieldParams::period_for(float dist) const {
  float lo = dist_near > 0.01f ? dist_near : 0.01f;
  float hi = dist_far > lo ? dist_far : lo + 0.01f;
  float d = std::clamp(dist, lo, hi);
  double u = std::log((double)d / lo) / std::log((double)hi / lo);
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

// Reserve the next beat between matching sounds. Bound the search in a dense crowd.
double SonarField::push_clear(double due, unsigned id, int kind) const {
  const double gap = params_.collide_s;
  for (int pass = 0; pass < 16; ++pass) {
    const double before = due;
    for (const auto& [other, slot] : slots_) {
      if (other == id || slot.kind != kind) continue;
      if (due > slot.due - gap && due < slot.due + gap) due = slot.due + gap;
    }
    if (due == before) break;
  }
  return due;
}

std::vector<SonarField::Ping> SonarField::update(const std::vector<Item>& items, double now, double horizon) {
  const double until = now + std::max(horizon, 0.0);
  std::vector<Ping> out;
  for (const Item& it : items) {
    const double period = std::max(params_.period_for(it.dist), 0.01);
    auto [found, added] = slots_.try_emplace(it.id);
    Slot& s = found->second;
    if (added || s.kind != it.kind) {
      s = Slot{push_clear(now + hash01(it.id) * period, it.id, it.kind), -1e9, now, it.kind};
      // A short first offset can already fall inside the next mixer block.
      if (horizon <= 0) continue;
    }
    s.last_seen = now;
    if (s.due > until) continue;

    // After a stall or a brief absence several reservations can be overdue together.
    // Respect starts already handed to the mixer, including those later in this block.
    double start = std::max(s.due, now);
    for (const auto& [other, slot] : slots_)
      if (other != it.id && slot.kind == it.kind)
        start = std::max(start, slot.last_start + params_.collide_s);
    if (start > until) continue;
    out.push_back({it.id, it.kind, start});
    s.last_start = start;
    // Keep the beat on its own grid. Skip missed periods without replaying them.
    double beats = 1.0 + std::floor((start - s.due) / period);
    if (s.due + beats * period < start + params_.collide_s) ++beats;
    s.due = push_clear(s.due + beats * period, it.id, it.kind);
  }
  std::erase_if(slots_, [&](const auto& entry) { return now - entry.second.last_seen > params_.grace_s; });
  return out;
}

void SonarField::reset() { slots_.clear(); }

}  // namespace p3a::core
