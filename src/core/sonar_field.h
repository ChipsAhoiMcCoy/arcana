// Altered from Grim Dark (GD Access) by Austin Hicks; zlib, see LICENSES/. This is not the original software.
#pragma once
// The sonar as a field of per-thing metronomes. Every nearby thing repeats its OWN sound on its own clock; the period
// shrinks as it nears the player. Crowds slow the background to leave room for the closest point and selection. Things of
// different kinds sound independently, over one another if their moments meet (each kind is its own sound and comes
// from its own place). Only two of one kind are kept apart: a sound does not start within `collide_s` of another of
// its kind, and of those of one kind due together the most overdue against its own period goes first. That is Grim
// Dark's field (2026-11-12, the user's call): from 2026-11-11 only one sound played at a time, and every thing waited
// for the line, so in a crowd the rhythms fell into a queue that sounded like a slow sweep.
// Engine-free: the host hands (id, distance, kind) each frame and plays what `update` reports.
#include <cstddef>
#include <optional>
#include <unordered_map>
#include <vector>

namespace p3a::core {

struct FieldParams {
  // One beat every 150 ms within a metre, then 35 ms longer per metre out to 20 m.
  double period_near = 0.15;
  double period_far = 0.815;
  float dist_near = 1.0f;  // metres
  float dist_far = 20.0f;
  double budget_hz = 14.0;    // target for the sum of recurring pulses, excluding first arrivals
  double collide_s = 0.06;     // two sounds of one kind never start closer together than this (Grim Dark's 0.04, a
                               // little more for our longer sounds)
  double grace_s = 1.5;        // an id missing from the items keeps its place this long (the range's edge, a list
                               // rebuilt without it for a moment) before it is forgotten and counts as new again
  double gap_s = 0.04;         // the breath a sound needs after it before it repeats (what core/sonar_cues' brief
                               // forms were made to fit; the sonar plays whole sounds, over each other up close)
  double period_for(float dist) const;   // linear in distance
};

// Gain applied to a more distant sonar pulse while something else is beside the player.
float background_gain(float nearest, float distance);

class SonarField {
 public:
  struct Item {
    unsigned id;
    float dist;
    int kind;
    bool unlimited = false;
    bool selected = false;
    float approach = 0;   // 0 stationary or moving away, 1 walking straight toward it
  };
  // Apply the current range except for events and selected-only guidance.
  static void choose(std::vector<Item>& items, float range);
  struct Ping { unsigned id; int kind; double at; };   // at: when its sound starts (now, or within the horizon)
  // Advance to now_s over the current item set. Returns the things whose sound starts now (0 or more, at most one of
  // each kind). `horizon_s`: a sound due before now + horizon_s (the next update's time) is returned now with its own
  // start, so the beat falls where it is due and not on the next frame after it.
  // Stagger the opening set, giving a busy background more space. An id that arrives later is due at once.
  // An id absent from `items` keeps its place for grace_s, after which it is forgotten.
  std::vector<Ping> update(const std::vector<Item>& items, double now_s, double horizon_s = 0.0);
  void reset();
  FieldParams& params() { return params_; }
  const FieldParams& params() const { return params_; }
  std::size_t tracked() const { return slots_.size(); }
  double period(unsigned id) const { return slots_.at(id).period; } // current target for a tracked point

 private:
  FieldParams params_;
  struct Rate { std::size_t index; double hz, priority; };
  std::vector<Rate> rates_;  // reused across frames
  std::optional<unsigned> nearest_;
  void allocate_rates(const std::vector<Item>& items);
  struct Slot { double want, last_start, last_seen, period; int kind; bool played, sharing; };
  std::unordered_map<unsigned, Slot> slots_;
  bool started_ = false;   // updated since the last reset: a new id is an arrival, not part of the opening set
};

}  // namespace p3a::core
