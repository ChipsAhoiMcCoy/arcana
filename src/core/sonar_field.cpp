// Adapted from Dark Vision (WrathAccess, SonarSystem.cs and SonarField.cs) by Bradley Renshaw
// and Grim Dark (GD Access) by Austin Hicks. Both zlib, see LICENSES/. This is not the original software.
#include "core/sonar_field.h"
#include "core/spatializer.h"
#include <algorithm>
#include <cmath>

namespace p3a::core {

void SonarField::choose(std::vector<Item>& items, float range) {
  std::erase_if(items, [range](const Item& p) { return !p.unlimited && p.dist > range; });
}

double SonarField::period_for(float dist, float range) {
  const double near_m = kRefDistanceM;
  const double far_m = std::max<double>(range, near_m + 0.01);
  const double d = std::clamp<double>(dist, near_m, far_m);
  return 0.3 + 0.3 * std::log(d / near_m) / std::log(far_m / near_m);
}

double SonarField::gap_for(std::size_t count) {
  return std::clamp(0.75 / std::max<std::size_t>(1, count), 0.1, 0.2);
}

const std::vector<unsigned>& SonarField::update(const std::vector<Item>& items, double now, Mode mode, float range) {
  if (mode != mode_) {
    reset();
    mode_ = mode;
  }
  fired_.clear();
  if (mode == Mode::Sweep) {
    if (now < next_) return fired_;
    if (index_ == sweep_.size()) {
      sweep_ = items;
      std::sort(sweep_.begin(), sweep_.end(), [](const Item& a, const Item& b) {
        return a.right != b.right ? a.right < b.right : a.id < b.id;
      });
      index_ = 0;
    }
    if (index_ < sweep_.size()) {
      const Item& p = sweep_[index_++];
      // A point which disappeared or moved out of range leaves a silent slot.
      if (std::ranges::any_of(items, [&](const Item& i) { return i.id == p.id && i.kind == p.kind; }))
        fired_.push_back(p.id);
    }
    next_ = now + (index_ == sweep_.size() ? rest : gap_for(sweep_.size()));
    return fired_;
  }

  for (const Item& p : items) {
    auto [slot, added] = pulses_.try_emplace(p.id);
    Pulse& pulse = slot->second;
    pulse.seen = true;
    double& due = pulse.due;
    if (!added && now < due) continue;
    const double period = period_for(p.dist, range);
    if (added) {
      const float pan = std::clamp(p.right / std::max(kPanWidthM, p.dist), -1.0f, 1.0f);
      due = now + (pan + 1.0) * 0.5 * period;
    } else {
      fired_.push_back(p.id);
      // Skip missed beats after a stall, keeping the original phase.
      do { due += period; } while (due <= now);
    }
  }
  // Forget absent points each frame without searching the crowd once per pulse.
  std::erase_if(pulses_, [](const auto& entry) { return !entry.second.seen; });
  for (auto& entry : pulses_) entry.second.seen = false;
  return fired_;
}

void SonarField::reset() {
  sweep_.clear();
  index_ = 0;
  next_ = 0;
  pulses_.clear();
  fired_.clear();
}

}  // namespace p3a::core
