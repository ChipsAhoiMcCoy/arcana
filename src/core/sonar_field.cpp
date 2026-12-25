// Altered from Grim Dark (GD Access) by Austin Hicks; zlib, see LICENSES/. This is not the original software.
#include "core/sonar_field.h"
#include "core/sonar_cues.h"
#include <algorithm>
#include <array>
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

void SonarField::allocate_rates(const std::vector<Item>& items) {
  rates_.clear();
  if (items.empty()) { nearest_.reset(); return; }
  std::array<int, (int)SonarCue::Count + 1> counts{}; // also the stairs
  const Item* nearest = &items.front();
  const Item* previous = nullptr;
  double demand = 0;
  for (const auto& it : items) {
    if (it.dist < nearest->dist || (it.dist == nearest->dist && it.id < nearest->id)) nearest = &it;
    if (nearest_ == it.id) previous = &it;
    if ((size_t)it.kind < counts.size()) ++counts[it.kind];
    double hz = 1.0 / std::max(params_.period_for(it.dist), 0.01);
    demand += hz;
    rates_.push_back({rates_.size(), hz, 0});
  }
  // Keep a near tie stable as the player passes between two points. Entering a trigger wins immediately.
  if (previous && previous->dist <= nearest->dist + 0.25f && (nearest->dist > 0 || previous->dist == 0))
    nearest = previous;
  nearest_ = nearest->id;
  if (demand <= params_.budget_hz || params_.budget_hz <= 0) return;

  // Reserve the nearest and selected rhythms. Give each remaining point a recurring share, even
  // when two protected points already take almost the entire budget. Bound that reserve in huge fields.
  double remaining = params_.budget_hz;
  const double floor_hz = std::min(0.5, params_.budget_hz * 0.5 / items.size());
  double weight = 0;
  for (Rate& r : rates_) {
    const auto& it = items[r.index];
    if (&it == nearest || it.selected || r.hz <= floor_hz) {
      remaining -= r.hz;
      continue;
    }
    remaining -= floor_hz;
    int copies = (size_t)it.kind < counts.size() ? counts[it.kind] : 1;
    r.priority = r.hz * (1 + 0.6 * it.approach) / std::sqrt((double)copies);
    weight += r.priority * (r.hz - floor_hz);
  }
  // The highest priorities hit their normal rate first. Pass any unused share down the list.
  std::sort(rates_.begin(), rates_.end(), [](const Rate& a, const Rate& b) { return a.priority > b.priority; });
  for (Rate& r : rates_) {
    if (r.priority == 0) break;
    double extra = r.hz - floor_hz;
    double share = extra * r.priority;
    double grant = std::min(extra, std::max(0.0, remaining) * (share / std::max(weight, share)));
    r.hz = floor_hz + grant;
    remaining -= grant;
    weight -= share;
  }
}

std::vector<SonarField::Ping> SonarField::update(const std::vector<Item>& items, double now, double horizon) {
  const double until = now + (horizon > 0.0 ? horizon : 0.0);
  std::vector<Ping> out;
  const bool running = started_;
  started_ = true;
  struct Due { const Item* it; double overdue; };
  std::vector<Due> due;
  allocate_rates(items);
  for (const Rate& r : rates_) {
    const Item& it = items[r.index];
    double T = 1.0 / r.hz;
    auto [found, added] = slots_.try_emplace(it.id);
    Slot& s = found->second;
    if (added) {
      double spread = r.priority > 0 ? std::min(T, items.size() / params_.budget_hz) : std::min(T, params_.period_near);
      s = Slot{running ? now : now + hash01(it.id) * spread, -1e9, now, T, it.kind, false, false};
    } else {
      s.last_seen = now;
      s.kind = it.kind;
      if (s.played) {
        // Preserve progress through a background beat as shares change, so turning doesn't
        // restart a group of whistles together. A promoted point follows distance immediately.
        // Finish the current beat this way even when the crowd clears.
        s.sharing = (r.priority > 0 || s.sharing) && !it.selected && it.id != nearest_;
        if (s.sharing) {
          double anchor = std::max(now, s.last_start);
          if (s.want > anchor) s.want = anchor + (s.want - anchor) * T / s.period;
          s.want = std::max(s.want, s.last_start + params_.period_for(it.dist));
        } else s.want = s.last_start + T;
      } else if (r.priority == 0) s.want = std::min(s.want, now + params_.period_near);
      s.period = T;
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
    s.played = true; s.sharing = false; s.last_start = start; s.want = start + s.period;
    out.push_back({d.it->id, d.it->kind, start});
  }
  return out;
}

void SonarField::reset() { slots_.clear(); nearest_.reset(); started_ = false; }

}  // namespace p3a::core
