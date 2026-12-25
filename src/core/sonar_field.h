// Adapted from Dark Vision (WrathAccess, SonarSystem.cs and SonarField.cs) by Bradley Renshaw
// and Grim Dark (GD Access) by Austin Hicks. Both zlib, see LICENSES/. This is not the original software.
#pragma once
#include <cstddef>
#include <unordered_map>
#include <vector>

namespace p3a::core {

class SonarField {
 public:
  enum class Mode { Sweep, Pulse };
  // Lateral position in metres in the listener's frame. Sweep orders the centres
  // of objects. Pulse uses the nearest audible point for its starting phase.
  struct Item { unsigned id; float dist; int kind; bool unlimited = false; float right = 0; };
  static void choose(std::vector<Item>& items, float range);
  static double period_for(float dist, float range);
  static double gap_for(std::size_t count);
  static constexpr double rest = 0.4;

  // Returns the IDs due this frame. Resolve against the live sources before playing.
  const std::vector<unsigned>& update(const std::vector<Item>& items, double now, Mode mode, float range);
  void reset();
  std::size_t tracked() const { return mode_ == Mode::Sweep ? sweep_.size() : pulses_.size(); }

 private:
  Mode mode_ = Mode::Sweep;
  std::vector<Item> sweep_;
  std::size_t index_ = 0;
  double next_ = 0;
  struct Pulse { double due = 0; bool seen = false; };
  std::unordered_map<unsigned, Pulse> pulses_;
  std::vector<unsigned> fired_;
};

}  // namespace p3a::core
