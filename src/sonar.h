#pragma once
#include <string>
#include "core/sonar_cues.h"
#include "poi.h"
#include "settings.h"

namespace p3a::sonar {
// The sonar: every point of interest near the hero repeats its kind's sound from where it is, faster and louder the
// closer it is, so the place can be heard without asking for the list. The model is Grim Dark's (a field of
// per-thing metronomes, core/sonar_field); what differs here is the third-person view:
//  - the listener is the hero facing the way the camera looks (where pushing forward walks), through the HRTF with
//    height, so turning the camera turns the whole field;
//  - every point in range sounds, even in crowds. Identical cues start a little apart;
//  - floors of one building are stacked: another floor's things are left out unless the navmesh walks there
//    (poi::scan's rule).
// It works with the points of interest list ("the radar"): the selected point
// always has a place among those that sound; choosing a point in the list plays its sound once from where it is,
// however far; and the "Sonar plays" setting narrows the field to the list's category or to the selected point alone
// (heard at any distance: a homing sound). Shadows have their own sounds (shadow.cpp).
void tick();                       // game thread
void set_classic(bool classic);     // settings load and live changes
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
// The stick keeps a sounding point on its existing beat through the ping unless Classic sonar is on.
// A list selection or a point outside the field starts repeating after the ping.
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
