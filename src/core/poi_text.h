#pragma once
#include <functional>
#include <set>
#include <string>
#include <string_view>
#include <vector>
#include "core/boxes.h"

// The points of interest's own reasoning about names and lists: what a name says a thing is, how an actor's or a
// flag's name comes apart, which entries of a list are one thing seen twice. Engine-free.
namespace p3a::core {

// FontDrawEx can draw a sliding pickup at several positions. Speak it once until it leaves the HUD.
class PickupLines {
  std::set<std::string> shown_, current_;
public:
  bool first_draw(const std::string& line) {
    return current_.insert(line).second && !shown_.count(line);
  }
  void finish_frame() {
    shown_.swap(current_);
    current_.clear();
  }
};

// A camera-relative bearing in degrees (0 ahead, 90 right) as a clock hour, 1 to 12 (12 = ahead).
int clock_hour(float bearing_deg);
// A bearing clockwise from north in degrees as one of the compass' eight points, 0 north to 7 north-west
// (strings::kCompass).
int compass_point(float bearing_deg);

// An object's name split at its underscores ("FldNpcActor_105_102_Yukari_6" -> 5 parts; empty parts are kept).
std::vector<std::string> name_parts(const std::string& name);
// The person an NPC actor's name stands for: one of the cast by the romanised spelling the actor names carry
// ("Mituru" -> "Mitsuru", "Sanada" -> "Akihiko"), else the first part after the class that is not a number
// ("FldNpcActor_Jin" -> "Jin"). "" when the name has neither.
std::string person_from_actor_name(const std::string& actor_name);
// The scene a story trigger is named for: FldHitActor_<major>_<Scene>_H<n> -> "Scene" ("FldHitActor_299_Takaya_H0"
// -> "Takaya"). "" for an ordinary hit actor (FldHitActor_105_101_H3).
std::string story_scene(const std::string& actor_name);
// Whether a walk-in box with no name starts a full moon's boss fight, by its overlap blueprint's class: the box on the
// way to the large Shadow (BF_FldHit_MoonLightBridge FLDHIT_000: Fuuka's "Are you ready?", then FLD_START_BOSS(8)),
// one per operation whose script runs FLD_START_BOSS. A named one (the 10/4 station exit) is listed by its name.
// opening_walk: FLD_NOW_STATION_TO_DORMITORY is on (the first night's walk from the station to the dorm). The 10/4
// box stands in the same Dark Hour station and is then only the way out (BF_FldHit_IwatoStationArcade FLDHIT_000).
bool boss_trigger(const std::string& overlap_class, bool opening_walk = false);
// A walk-in fight in a fixed Monad Passage. The other boxes run tutorials and door scripts.
bool monad_boss(std::string_view overlap_class);

// The field behaviour selects both a sight block and an optional spoken ailment.
struct ShadowMood {
  const char* block;
  int ailment = -1;   // EBtlDataBadStatus, -1 for none
  std::string describe(std::string line) const;
};
ShadowMood shadow_mood(int enemy_type, int abnormal_state, bool force_upset);

// Whether a story trigger's walk-in box starts its scene: the H0 box (BP_FldHitActor_299_Jin_H0_Play_C). Its others
// only turn the party back (Jin's "stoper": "There's no time to look back."; Elizabeth's H1).
bool story_start(const std::string& overlap_class);
// Whether a named box's only script does nothing, by its walk-in blueprint's class: the 4/9 dorm escape's "Head
// Upstairs" on 2F (BP_FldHitActor_102_102_Shadow_H7_Play: BF_FldHit_Dormitory_EscapeToRoof FLDHIT_000, an empty
// procedure; it stands at the stairs down, beside the working "Hallway 3F"), and the 5/9 monorail's "Vending Machine"
// (BP_FldHitActor_302_102_H12_Play: a blueprint that runs nothing). The only named walk-in-only boxes in the game
// besides exits, people and one story door (a survey of the field levels, 2026-11-24).
bool dead_hit(const std::string& overlap_class);
// An unnamed staircase trigger: the floor it stands on and the floor it takes you to; false for anything else. The
// 7/7 operation's hotel (field 304 101) climbs its three floors through walk-in boxes with no name, whose scripts
// move the party within the field (BF_FldHit_HotelDungeon: FLDHIT_000_Stair1to2 to entry 2001, FLDHIT_001_Stair2to1
// to 1003, FLDHIT_002 to 3001, FLDHIT_003 to 2007; the entry's thousands are the floor; each box stands at the top or
// foot of its flight). FldHitActor_304_101_H<n>[_k] runs FLDHIT_<n>.
bool stairs(const std::string& actor_name, int& from, int& to);
// A walk-through box that moves the hero to another part of its field, by its walk-in blueprint's class: a thin slab
// across a stairway whose script only sets the field's part and changes the minimap (BF_f105_102 AC_003..005,
// BF_f103_111 AC_001/002, BF_f103_101 AC_008/009: SET_FIELD_PARTS_ID(n), CHANGE_MINIMAP; BP_FldAreaChange_<M>_<m>_H<n>
// runs AC_00n). They stand in pairs, one setting each side's part, a few metres apart up the flight. Returns the part
// it sets, 0 for anything else. The parts are the floors the place banner shows (the Iwatodai Strip Mall's three,
// Club Escapade's two, Paulownia Mall's two). Most key-free event copies of those levels and Episode Aigis's mall use
// the same blueprints; kfev175/kfev600 (the Strip Mall, Paulownia Mall) and kfev475 (Paulownia Mall) have their own,
// listed too. The August full moon's underground base walks down its depths through such slabs as well
// (BF_FldHit_MilitaryDungeon FLDHIT_019..022, BP_FldHitActor_305_101_H19..H24).
int part_box(const std::string& overlap_class);
// The underground base's (field 305 101) depth in meters for a field part (1 the entrance at 13 m, 2-5 the levels
// below, as its banner shows them; seen 2026-11-29), 0 for any other part.
int base_depth(int part);
// Which of a field's part boxes lead on from the part the hero is in: for each box that sets his part, the nearest box
// that sets another within kWayPairCm (its pair, at the other end of the same flight). Indices into `boxes`, each once.
struct PartBox { int part = 0; Vec3 at; };
inline constexpr float kWayPairCm = 600.0f;
std::vector<size_t> ways_from(const std::vector<PartBox>& boxes, int current);
// Of the stairways on from here, the ones that are walked into at a place of their own. A stairway is placed where
// the walk to its far slab first leaves the hero's floor; when the walk to one goes up or down another stairway first
// (the Strip Mall's other flights, from a landing on 2F: its two halves join only through 3F and 1F), both are walked
// into at the same place, and the sonar sounded that place twice at once (a player's report, 2026-11-28). Whatever
// floor the far slab sets: from the west landing the east flight down was walked into by the west flight up. One
// place is one flight: such a group keeps the stairway whose slab is nearest the place (the flight that is there).
// One with no place (`placed` false) is kept. Indices into `ways`, in their order.
struct WayLead { bool placed = false; Vec3 lead; Vec3 slab; };
inline constexpr float kSameLeadCm = 150.0f;
std::vector<size_t> distinct_ways(const std::vector<WayLead>& ways);

// A name that ends in "_<digits>" without a leading zero is, to Unreal, the name before it with a number one
// higher: "FOO_12" is FOO with number 13. True, with both parts, when `name` is such a name.
bool numbered_name(const std::string& name, std::string& base, int& number);

// What the icon floating over a person says about them, by the icon's kind (the middle of its class name,
// BP_UI_AccessIcon_<Kind>_C): "" for the plain Talk and Listen icons and for a kind not known.
const char* icon_state(std::string_view kind);
// The kind in an icon actor's class name: "BP_UI_AccessIcon_Talk_Read_C" -> "Talk_Read"; "" for another class.
std::string icon_kind(std::string_view class_name);

// What a hit under the plain Check icon is, by the name the game gives it: somewhere to buy, eat, work or spend
// time (a business's entrance, a vendor, a vending machine); a room's door to check; or a thing.
enum class CheckKind { Shop, Door, Thing };
CheckKind check_kind(int name_index);   // a hit's mNameIndex_
// The mall, its event copies, and the shared Tartarus / Episode Aigis entrance.
// The last carries Go To instead of Check, so this takes precedence over the icon.
constexpr bool velvet_room_door(int name_index) {
  return name_index == 10000207 || name_index == 3101012 || name_index == 10009017;
}

// A person whose talk opens a shop: an NPC by its script's character and variant (FldNpcActor mMajorID_ /
// mMinorID_) and the level it stands in (the event-day variant 700 sells only on New Year's, "..._Event_550").
// Those marked with the Shop icon are shops by the icon; this covers the ones under the Speak icon too.
bool npc_sells(int major, int minor, std::string_view level);

// The rows of the NPC name table (DT_FldNpcName, KIN_<8 digits>) to try for an NPC, best first: its own mNameIndex_
// (-1 when it has none), then, on a field level (LV_F<n>...), the rows its script ids name: major * 1000 + minor, then
// major * 1000 (the character's own row: 150 -> 150000 "Officer Kurosawa"). Shop and Velvet Room backdrop levels reuse
// other characters' ids, so they get only the index.
std::vector<int> npc_name_rows(int name_index, int major, int minor, std::string_view level);

// Club Escapade's order quiz (Mutatsu's Tower link, Event_fild_390_001): the customers are named by their looks
// ("Temperamental Woman", NPCs 683-686 variant 700) but the bartender asks by where they stand. The customer a
// question asks about (its NPC major id), 0 for any other line; and where a customer stands in his words, nullptr
// for anyone else (and for the man, whose question names no place).
int bar_customer_asked(std::string_view line);
const char* bar_customer_place(int major, int minor);

// A Tartarus chest's name by its dungeon object type: the rare and the gold ones by the mod's words, a locked one
// with what it costs ("..., 3 Twilight Fragments"), any other by the game's own name.
std::string chest_name(const std::string& type, const std::string& game_name);

// A point of interest is the one a prompt's label names: the same name, or the name with something in brackets
// after it ("Nozomi Suemitsu (Moon)" for the label "Nozomi Suemitsu").
bool is_named(const std::string& poi_name, const std::string& label);
// A way onward named as what you do there ("Go Elsewhere", "Head Up", "Return to Dorm"), not as a place.
bool named_as_action(int name_index, bool name2_shown);   // a hit's mNameIndex_, and whether its Name2 shows

// The category a list settles on: `current` when it has something (and `move` is false), else the next one in
// `delta`'s direction that has, wrapping round `count` categories. -1 when every category is empty.
int settle_category(int current, int count, int delta, bool move, const std::function<bool(int)>& has_any);

// Two entries are one thing listed twice: the same name within 150 cm (summed over the three axes).
bool same_thing(const std::string& name_a, const Vec3& at_a, const std::string& name_b, const Vec3& at_b);
// A door between two rooms is two exits a step apart, one on each side, each named for where it leads. Of a list
// sorted nearest first, the indices to keep: an exit within 2 m of a kept exit of another name is the far side.
struct Place { bool exit = false; std::string name; Vec3 at; };
std::vector<size_t> near_sides(const std::vector<Place>& sorted);

}  // namespace p3a::core
