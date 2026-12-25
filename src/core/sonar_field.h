// Adapted from Dark Vision (WrathAccess, SonarSystem.cs and SonarField.cs) by Bradley Renshaw
// and Grim Dark (GD Access) by Austin Hicks. Both zlib, see LICENSES/. This is not the original software.
#pragma once
#include <cstddef>
#include <unordered_map>
#include <vector>

namespace p3a::core {

class SonarField {
 public:
  // The nearest audible point's lateral position in metres sets the first pulse.
  struct Item { unsigned id; float dist; float right = 0; bool unlimited = false; };
  static void choose(std::vector<Item>& items, float range);
  static double period_for(float dist, float range);
  // Returns the IDs due this frame. Resolve against the live sources before playing.
  const std::vector<unsigned>& update(const std::vector<Item>& items, double now, float range);
  void reset();
  std::size_t tracked() const { return pulses_.size(); }

 private:
  struct Pulse { double due = 0; bool seen = false; };
  std::unordered_map<unsigned, Pulse> pulses_;
  std::vector<unsigned> fired_;
};

}  // namespace p3a::core
