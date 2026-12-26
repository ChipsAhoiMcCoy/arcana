#pragma once
#include <string>
#include <vector>
#include "core/field_space.h"
#include "core/poi_category.h"
#include "ue/ue.h"

namespace p3a::poi {
// Points of interest in the current field: exits, people, shops and things to check, from the game's own hit
// actors (AFldHitCore: mType_, mCheckIcon_) and NPC actors, filtered to the visible streamed levels.
// Event: a box that starts something when walked into (a Gatekeeper's fight, a story scene): nothing to press.
// Fragment: a Twilight Fragment, a pickup in town or a crystal to strike in Tartarus: listed among the objects, with
// a sonar sound of its own.
// Way: a stairway to another floor of the same field (floors.cpp): walked up or down, nothing to press. Listed with the
// exits, with a sonar sound of its own.
// state: what the icon over a person says ("already spoken to", "Social Link"), said after the name; "" when it says nothing.
// objective: the minimap's objective mark (its "!") stands on it: said as "objective" after the name, and listed under
// Events as well as its own category.
// A thing's body: its trigger (the game's HitComp_, where the hero stands to use it or walks in).
// People use their talk sphere. Shadows and stairways (floors::lead) have no body here.
struct Body { core::Box box; bool has = false; };
// dist, bearing: to where the thing starts from the hero, the point of its body nearest him (a doorway's near edge,
// the part of a counter beside him), as its sound is placed; standing in it, 0 and the way to its middle. loc stays
// the actor's own place. loc and body are always physical.
struct Poi { ue::WeakObj obj; Kind kind; std::string name; ue::FVector loc; float dist; float bearing; std::string state; bool objective = false; Body body; };
Body body_of(ue::UObject* a, Kind k);
// Where a thing is heard and counted from, standing at `me`: the nearest point of its body, else its place; inside
// the body it is the hero himself, from no side.
using Place = core::FieldPlace;   // accessibility map coordinates
Place place_of(const ue::FVector& loc, const Body& b, const ue::FVector& me);
void place(Poi& p, const ue::FVector& me);   // sets dist and bearing from loc and body

// events_anywhere: events (story triggers, a Gatekeeper, a full moon's boss, the objective's mark) at any distance
// (the list's own scan always; the sonar asks for it).
std::vector<Poi> scan(float radius_cm = -1, bool events_anywhere = false);   // nearest first (game thread); -1 = the range setting
// The walk checks nearby physical exits for collision, independently of their perceived distance.
std::vector<Poi> scan_physical(float radius_cm, bool events_anywhere = false);
std::string clock(float bearing_deg);                   // "12 o'clock" etc. (camera-relative)
std::string scan_name(const Poi& p);                    // the name, current Shadow ailment and point state
std::string describe(const Poi& p);                     // "Iwatodai Station, 6 meters, 2 o'clock"; a state after the name

// The selection the review keys walk: next/previous within the current category (nearest first), categories cycle
// Exits -> Objects -> Events -> Shadows -> NPCs -> Shops, skipping empty ones. selected() re-resolves the object every call.
void next(int delta);
void next_category(int delta);   // selects and speaks the new category's nearest
void announce_list();            // the current category (or the next with something): the selection still in it, else its nearest
bool selected(Poi& out);
// Every point of interest of any category, nearest first: the first press selects the nearest (dir < 0: the farthest),
// the next ones move by dir while the selection is still this list's. Said as the list says it; its category becomes
// the list's. Out of the field or with nothing near, that is said.
void cycle_nearest(int dir);
// One category (0 Exits .. 5 Shops, as next_category orders them): the first press selects its nearest (dir < 0: its
// farthest), the next ones move by dir while the selection is in it. Its name is not said; an empty one says so.
void cycle_category(int cat, int dir);
bool in_selected_category(const Poi& p);   // p belongs to the category the review keys are on
std::string hit_name(ue::UObject* hit);   // a hit actor's display name ("Bed"), or ""
// The name of the person standing in a visible level under these script ids (FldNpcActor mMajorID_ / mMinorID_),
// as the list names them without any place; "" when nobody is.
std::string npc_named(int major, int minor);
std::string npc_name(ue::UObject* npc);   // an NPC's (FldNpcActor) or Social Link partner's (FldCmmActor) name as the list gives it
// A roaming Shadow by its kind, as the list names it ("Shadow", "Rare Shadow", "The Reaper"); comp may be null.
const char* shadow_name(ue::UObject* actor, ue::UObject* comp);
bool breakable_type(ue::UObject* dungeon_object);  // cheap class filter before reading positions
bool breakable(ue::UObject* dungeon_object);   // a FldDungeonObjectActor a strike can still break (not broken yet)
std::string prompt();      // the interaction prompt label showing now ("Treasure Chest"), or ""
bool prompt_settled();     // the prompt has finished appearing (its draw's state 2): the game takes the check now
void consume_prompt(const ue::WeakObj& target);   // auto-use pressed Space for the current prompt
// The story objective last shown in the field ("Head to the faculty office") with the lines stacked under it, or "".
std::string objectives();
std::string area_name();   // the current field area ("Iwatodai Station"), from the game's hit-name table
std::string area_name_of(int major, int minor);   // any field area's name in that table; empty when it has no row
bool arrival_pending();    // the hero has arrived somewhere (a field loaded, a new banner) and the area is not said yet
bool area_ids(int& major, int& minor);   // the field's ids from its visible hit actors' levels (LV_F102_121 = 102, 121)
int tartarus_floor();      // the dungeon floor the player is on (Tartarus, Episode Aigis' Abyss of Time), else 0
int banner_floor();        // the floor number the place banner shows (2 for "Hotel Hallway 2F"), else 0
// Game thread, while no screen or blocking message is up: item pickups, the Shadow cues (shadow::tick, while
// exploring), the interaction prompt and the objectives, and the area on arrival.
void tick();
void install();   // dev routes /hits and /poi
}  // namespace p3a::poi
