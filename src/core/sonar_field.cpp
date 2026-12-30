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
  // Classic shortens the period by the same factor each time the distance halves.
  if (classic) return period_near * std::pow(period_far / period_near, u);
  return std::lerp(period_near, period_far, u);
}

double FieldParams::focus_period(float dist) const {
  const double period = period_for(dist);
  return classic ? std::max(period, 0.25) : period;
}

float FieldParams::background_gain(float nearest, float distance) const {
  if (classic) return nearest <= 2.5f && distance > nearest + 1.0f ? std::pow(10.0f, -10.0f / 20.0f) : 1.0f;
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
  if (params_.classic) return update_classic(items, now, until);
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

std::vector<SonarField::Ping> SonarField::update_classic(const std::vector<Item>& items, double now, double until) {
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

void SonarField::set_classic(bool classic) {
  if (params_.classic == classic) return;
  reset();
  params_ = FieldParams(classic);
}

void SonarField::reset() { slots_.clear(); started_ = false; }

}  // namespace p3a::core
