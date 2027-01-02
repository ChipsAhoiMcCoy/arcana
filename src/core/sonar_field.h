// Altered from Grim Dark (GD Access) by Austin Hicks; zlib, see LICENSES/. This is not the original software.
#pragma once
// The sonar as a field of per-thing metronomes. Every nearby thing repeats its OWN sound on its own clock; the period
// shrinks as it nears the player. A given rate always means the same distance, whatever the range. Things of
// different kinds sound independently, over one another if their moments meet (each kind is its own sound and comes
// from its own place). Stagger the opening set and give the most overdue point of each kind priority.
// Engine-free: the host hands (id, distance, kind) each frame and plays what `update` reports.
#include <cstddef>
#include <unordered_map>
#include <vector>

namespace p3a::core {

struct FieldParams {
  double period_near = 0.15;
  double period_far = 1.90;
  float dist_near = 1.0f;
  float dist_far = 20.0f;
  double collide_s = 0.06;     // minimum spacing between starts of the same kind
  double grace_s = 1.5;        // an id missing from the items keeps its place this long (the range's edge, a list
                               // rebuilt without it for a moment) before it is forgotten and counts as new again
  double gap_s = 0.04;         // silence after a brief cue at the fastest rate (live sonar plays whole sounds)
  double period_for(float dist) const;
  float background_gain(float nearest, float distance) const;
  double focus_period(float dist) const;
};

// During focus, silence even the selected point's queued field pulses.
// Its own repeats start after the route ping. Previews have no point ID.
struct SonarSolo {
  bool active = false;
  int point = -1;

  bool allows(int source, bool focus) const {
    return !active || (focus && (source < 0 || point == source));
  }
};

class SonarField {
 public:
  struct Item { unsigned id; float dist; int kind; bool unlimited = false; };
  // Apply the current range except for events and selected-only guidance.
  static void choose(std::vector<Item>& items, float range);
  struct Ping { unsigned id; int kind; double at; };   // at: when its sound starts (now, or within the horizon)
  // Return starts through now_s + horizon_s so the mixer
  // can play them between frames. An absent id keeps its rhythm for grace_s before it is forgotten.
  std::vector<Ping> update(const std::vector<Item>& items, double now_s, double horizon_s = 0.0);
  void reset();
  const FieldParams& params() const { return params_; }
  std::size_t tracked() const { return slots_.size(); }

 private:
  FieldParams params_;
  struct Slot { double due, last_start, last_seen; int kind; };
  std::unordered_map<unsigned, Slot> slots_;
  bool started_ = false;
};

}  // namespace p3a::core
