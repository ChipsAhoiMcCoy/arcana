#pragma once
#include <string>
#include <vector>
#include "ue/ue.h"

namespace p3a::nav {
// Getting somewhere without sight: the mod walks the player along the navmesh path to the selected point of interest by holding the game's own
// WASD keys (camera-relative 8-way chords), and stops on arrival, on any real movement key, or when stuck.
// use: on arriving, press Space (check, talk, open) once the game's prompt for it is up (within 1.5 s; nothing when
// none comes, as at an exit, or when the player moves meanwhile).
void walk_to(const ue::WeakObj& target, const std::string& name, bool use = false);
void stop(bool announce = true);
bool walking();
bool waiting_to_use();
void tick();   // game thread
std::string status();
// The path to a field target, projecting onto the ground beside its trigger if the marker is off the navmesh.
std::vector<ue::FVector> path_to(const ue::FVector& me, ue::UObject* thing, const ue::FVector& at,
                                 bool& partial, bool* projected = nullptr);
// A navmesh path (from world::find_path) ends at the thing at `at`: in its trigger box, with the leeway a box floating
// off the navmesh needs, or within 3 m of it on its floor. The walk and the sonar's route ping judge a path alike.
bool path_ends_at(const std::vector<ue::FVector>& path, ue::UObject* thing, const ue::FVector& at);
// The walk to a thing off the navmesh (a teleporter's trigger) goes straight in from `me`, not along the navmesh: it
// is within 5 m and the hero's body walks straight on into its trigger over the ground. The route ping says so too.
bool straight_in(ue::UObject* thing, const ue::FVector& me);
void install();
void unload();   // the mod is being unloaded: let go of the walk's keys (any thread)
}  // namespace p3a::nav
