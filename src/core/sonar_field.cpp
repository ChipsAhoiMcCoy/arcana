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

const std::vector<unsigned>& SonarField::update(const std::vector<Item>& items, double now, float range) {
  fired_.clear();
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
  pulses_.clear();
  fired_.clear();
}

}  // namespace p3a::core
