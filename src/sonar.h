#pragma once
#include <string>
#include "poi.h"
#include "settings.h"

namespace p3a::sonar {
// The sonar: every point of interest near the hero repeats its kind's sound from where it is, faster and louder the
// closer it is, so the place can be heard without asking for the list. The model is Grim Dark's (a field of
// per-thing metronomes, core/sonar_field); what differs here is the third-person view:
//  - the listener is the hero facing the way the camera looks (where pushing forward walks), through the HRTF with
//    height, so turning the camera turns the whole field;
//  - towns are crowded (a school corridor holds a dozen students), so only the nearest few things sound, and no more
//    than two of one kind;
//  - floors of one building are stacked: another floor's things are left out unless the navmesh walks there
//    (poi::scan's rule).
// It works with the points of interest list ("the radar"): the selected point
// always has a place among those that sound; choosing a point in the list plays its sound once from where it is,
// however far; and the "Sonar plays" setting narrows the field to the list's category or to the selected point alone
// (heard at any distance: a homing sound). Shadows have their own sounds (shadow.cpp).
void tick();                       // game thread
void toggle();                     // the key: on or off, said
// The focus: one thing heard alone. Its sound repeats from where it is, at its distance's rhythm, while every other
// placed sound of the mod (the field, the wall tones, a Shadow's growl) is silenced (audio::solo).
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
// The settings menu's sound test: kind 0 exit, 1 door, 2 person, 3 shop, 4 object, 5 event, 6 fragment, from ahead
// or from behind (lower when that setting is on), on the sonar's volume.
void demo(int kind, bool behind = false);
inline constexpr int kDemoStairs = 7;   // demo's kind for a stairway to another floor (after the seven sonar kinds)
void install();                    // dev route /sonar
}  // namespace p3a::sonar
