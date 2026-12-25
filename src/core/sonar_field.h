// Altered from Grim Dark (GD Access) by Austin Hicks; zlib, see LICENSES/. This is not the original software.
#pragma once
// The sonar as a field of per-thing metronomes. Every nearby thing repeats its OWN sound on its own clock; the period
// shrinks as it nears the player. A given rate always means the same distance, whatever the range. Things of
// different kinds sound independently, over one another if their moments meet (each kind is its own sound and comes
// from its own place). Grim Dark's stagger gives each id a stable start within its first beat and nudges
// matching sounds apart when their rhythms converge.
// Engine-free: the host hands (id, distance, kind) each frame and plays what `update` reports.
#include <cstddef>
#include <unordered_map>
#include <vector>

namespace p3a::core {

struct FieldParams {
  // Grim Dark's timing, using metres for its distance units.
  double period_near = 0.14;
  double period_far = 0.80;
  float dist_near = 2.0f;
  float dist_far = 25.0f;
  double collide_s = 0.04;     // minimum spacing between starts of the same kind
  double grace_s = 1.5;        // an id missing from the items keeps its place this long (the range's edge, a list
                               // rebuilt without it for a moment) before it is forgotten and counts as new again
  double gap_s = 0.03;         // silence after a brief cue at the fastest rate (live sonar plays whole sounds)
  double period_for(float dist) const;   // linear in log(distance)
};

// Gain applied to a more distant sonar pulse while something else is beside the player.
float background_gain(float nearest, float distance);

// Apply the same selection to scheduled, playing and new sonar voices. Two doors
// can share the same sample, so match the point itself. A standalone focus
// (list, sonar off or a point outside the field) has its own repeating voice.
struct SonarSolo {
  bool active = false;
  int point = -1;
  bool field = false;

  bool allows(int source, bool standalone) const {
    if (!active) return true;
    if (source < 0) return standalone;  // sound test
    return point == source && (field ? !standalone : standalone);
  }
};

class SonarField {
 public:
  struct Item { unsigned id; float dist; int kind; bool unlimited = false; };
  // The stick can follow a point beyond the normal range or with the sonar off.
  static SonarSolo stick_solo(const std::vector<Item>& audible, int point, int kind);
  // Apply the current range except for events and selected-only guidance.
  static void choose(std::vector<Item>& items, float range);
  struct Ping { unsigned id; int kind; double at; };   // at: when its sound starts (now, or within the horizon)
  // A new id reserves its first beat. Subsequent updates return starts through now_s + horizon_s so the mixer
  // can play them between frames. An absent id keeps its rhythm for grace_s before it is forgotten.
  std::vector<Ping> update(const std::vector<Item>& items, double now_s, double horizon_s = 0.0);
  void reset();
  FieldParams& params() { return params_; }
  const FieldParams& params() const { return params_; }
  std::size_t tracked() const { return slots_.size(); }

 private:
  FieldParams params_;
  struct Slot { double due, last_start, last_seen; int kind; };
  std::unordered_map<unsigned, Slot> slots_;
  double push_clear(double due, unsigned id, int kind) const;
};

}  // namespace p3a::core
