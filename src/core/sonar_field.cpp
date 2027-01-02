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
  double u = std::log((double)d / lo) / std::log((double)hi / lo);
  // Each halving of distance shortens the period by the same factor.
  return period_near * std::pow(period_far / period_near, u);
}

double FieldParams::focus_period(float dist) const {
  return std::max(period_for(dist), 0.25);
}

float FieldParams::background_gain(float nearest, float distance) const {
  return nearest <= 2.5f && distance > nearest + 1.0f ? std::pow(10.0f, -10.0f / 20.0f) : 1.0f;
}

static double hash01(unsigned id) {   // a stable fraction in [0, 1) per id: neighbouring ids land far apart
  unsigned h = id * 2654435761u; h ^= h >> 15; h *= 2246822519u; h ^= h >> 13;
  return (double)(h & 0xffffffu) / (double)0x1000000u;
}

std::vector<SonarField::Ping> SonarField::update(const std::vector<Item>& items, double now, double horizon) {
  const double until = now + std::max(horizon, 0.0);
  struct Due { const Item* item; double overdue; };
  std::vector<Due> due;
  for (const Item& it : items) {
    const double period = params_.period_for(it.dist);
    auto [found, added] = slots_.try_emplace(it.id);
    Slot& s = found->second;
    // Stagger the opening set. A new arrival in a running field sounds immediately.
    if (added) s = Slot{started_ ? now : now + hash01(it.id) * period, -1e9, now, it.kind};
    s.last_seen = now;
    s.kind = it.kind;
    // Once heard, a point can speed up mid-beat as the player approaches.
    if (s.last_start >= 0) s.due = s.last_start + period;
    if (s.due <= until) due.push_back({&it, (now - s.due) / period});
  }
  started_ = true;
  std::erase_if(slots_, [&](const auto& entry) { return now - entry.second.last_seen > params_.grace_s; });

  // Prioritize missed fractions of a beat, then nearer points. A collision leaves
  // the losing point due so it competes again next frame.
  std::sort(due.begin(), due.end(), [](const Due& a, const Due& b) {
    return a.overdue != b.overdue ? a.overdue > b.overdue : a.item->dist < b.item->dist;
  });
  std::vector<Ping> out;
  for (const Due& d : due) {
    const Item& it = *d.item;
    Slot& s = slots_.at(it.id);
    const double start = std::max(s.due, now);
    const bool collision = std::any_of(slots_.begin(), slots_.end(), [&](const auto& entry) {
      const Slot& other = entry.second;
      return entry.first != it.id && other.kind == it.kind && std::abs(start - other.last_start) < params_.collide_s;
    });
    if (collision) continue;
    s.last_start = start;
    out.push_back({it.id, it.kind, start});
  }
  return out;
}

void SonarField::reset() { slots_.clear(); started_ = false; }

}  // namespace p3a::core
