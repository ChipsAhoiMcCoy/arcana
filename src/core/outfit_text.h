#pragma once
#include <string>

namespace p3a::core::outfit {
// Written descriptions of the outfits the party can wear (the Equip menu's Outfit slot: the Costume items), from
// renders of the game's own 3D models of each member in each outfit (body, hair and face as the game's DT_Costume
// pairs them). Engine-free. `item` is the outfit's place in the Costume item list (its item id & 0xFFF); both stories
// use the same places for the same outfits, Episode Aigis adding its own.
std::string describe(int item);   // in the mod's language; "" when the item is not an outfit with a description
// For the tests.
int count();
int item_at(int i);
const char* english(int i);
}  // namespace p3a::core::outfit
