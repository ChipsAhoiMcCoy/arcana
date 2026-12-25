#pragma once
#include <string>
#include "core/sonar_cues.h"
#include "poi.h"
#include "settings.h"

namespace p3a::sonar {
// Dark Vision's left-to-right sweep or independent distance pulses (core/sonar_field).
// Both use the same floor and reachability rules and place sounds at the nearest
// interaction edge in the listener's frame. Focus has its own solo pulse.
// The Plays setting can narrow the field to the list's category or to the
// selected point at any distance. Shadows have their own sounds (shadow.cpp).
void tick();                       // game thread
void toggle();                     // the key: on or off, said
// The focus solos this point among sonar pulses. Shadow warnings and wall tones continue.
void selected(const poi::Poi& p);  // the list chose this point: the focus until the layer closes, a few seconds after a
                                   // key, or the hero walks off
std::vector<poi::Poi> stick_points();  // the full list plus points the sonar can reach beyond its range
void stick(const poi::Poi* p);     // the right stick's scan points at p (null: at nothing): the focus while it is held,
                                   // whatever the settings
void stick_off();                  // the stick let go
// Grim Dark's route ping (its world.cpp ping_reviewed), played once from where p is whenever something is focused (the
// list, Shift+Semicolon, the right stick), sonar on or off: review_straight.wav when the hero can see it and walk
// straight there, review_path.wav when the walk goes round something, review_unreachable.wav when there is no way.
// selected() and stick() play it; the focus's own sound starts once it has ended.
void ping(const poi::Poi& p);
// The settings menu changed `id`: the sound that shows the change (a kind's own, or one at the new volume), played
// straight ahead. False when the option has no sound to show.
bool preview(settings::Id id);
// The settings menu's sound test: in SonarCue order followed by stairs, from ahead
// or from behind (lower when that setting is on), on the sonar's volume.
void demo(int kind, bool behind = false);
inline constexpr int kDemoStairs = (int)core::SonarCue::Count;
void install();                    // dev route /sonar
}  // namespace p3a::sonar
