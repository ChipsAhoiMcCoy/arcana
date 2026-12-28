#pragma once
#include <string>
#include "core/item_catalog.h"

namespace p3a::items {
using Info = core::ItemInfo;
bool find(int id, Info& out);                       // by the full game item id (game thread; cached)
std::string gear_line(int id, int against = -1);    // name, stats compared with worn gear, and effect
std::string stats(const Info& in);                // ", attack 60, accuracy 95" (only the stats the item has), then effect()
std::string effect(const Info& in);               // the Effect panel: ", effect +30 HP, Strength +1", empty for none
std::string name_of(int id);                      // an item's display name by id, empty if unknown
int owned(const Info& in);                         // how many the player carries, -1 if unknown
std::string help(int id);                          // its help line (BMD_Item<category>Help; a skill card: its skill's, and cost), empty if unknown;
                                                   // an outfit's ends with outfit_look
std::string outfit_look(int id);                   // what an outfit (Costume item) looks like (core/outfit_text), "" for anything else
int card_skill(int id);                            // the battle skill a skill card teaches, 0 if the id is not a skill card
std::string labelled(int id, const std::string& name);   // a skill card's name as one ("Maragi skill card")
std::string labelled_pickup(const std::string& name);    // a drawn pickup's name, labelled by the ids queued last (game thread)
void install();                                    // registers the item database with the object watcher; /item dev route
}  // namespace p3a::items
