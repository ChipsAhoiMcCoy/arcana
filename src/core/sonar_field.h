// Altered from Grim Dark (GD Access) by Austin Hicks; zlib, see LICENSES/. This is not the original software.
#pragma once
// The sonar as a field of per-thing metronomes. Every nearby thing repeats its OWN sound on its own clock; the period
// shrinks as it nears the player. A given rate always means the same distance, whatever the range. Things of
// different kinds sound independently, over one another if their moments meet (each kind is its own sound and comes
// from its own place). Only two of one kind are kept apart: a sound does not start within `collide_s` of another of
// its kind, and of those of one kind due together the most overdue against its own period goes first. That is Grim
// Dark's field (2026-11-12, the user's call): from 2026-11-11 only one sound played at a time, and every thing waited
// for the line, so in a crowd the rhythms fell into a queue that sounded like a slow sweep.
// Engine-free: the host hands (id, distance, kind) each frame and plays what `update` reports.
#include <cstddef>
#include <unordered_map>
#include <vector>

namespace p3a::core {

struct FieldParams {
  // Give the player more beats on the way in, with a distinct but less frantic rhythm at the target.
  double period_near = 0.24;
  double period_far = 1.38;
  float dist_near = 1.0f;  // metres
  float dist_far = 20.0f;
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
  struct Item { unsigned id; float dist; int kind; bool unlimited = false; };
  // Apply the current range except for events and selected-only guidance.
  static void choose(std::vector<Item>& items, float range);
  struct Ping { unsigned id; int kind; double at; };   // at: when its sound starts (now, or within the horizon)
  // Advance to now_s over the current item set. Returns the things whose sound starts now (0 or more, at most one of
  // each kind). `horizon_s`: a sound due before now + horizon_s (the next update's time) is returned now with its own
  // start, so the beat falls where it is due and not on the next frame after it.
  // The ids there at the first update after a reset are each staggered within one near beat (so the field does
  // not open on all of them at once); an id that arrives later is due at once. An id absent from `items` keeps its
  // place for grace_s, after which it is forgotten.
  std::vector<Ping> update(const std::vector<Item>& items, double now_s, double horizon_s = 0.0);
  void reset();
  FieldParams& params() { return params_; }
  const FieldParams& params() const { return params_; }
  std::size_t tracked() const { return slots_.size(); }

 private:
  FieldParams params_;
  // want: when it next wants to sound (its last start plus its period now, or its seed).
  struct Slot { double want, last_start, last_seen; int kind; bool played; };
  std::unordered_map<unsigned, Slot> slots_;
  bool started_ = false;   // updated since the last reset: a new id is an arrival, not part of the opening set
};

}  // namespace p3a::core
