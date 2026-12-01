#pragma once
#include <string>
#include "ue/ue.h"

namespace p3a::stats {
// The hero's social stats, in the game's order: 0 Academics, 1 Charm, 2 Courage (game thread).
// next: the points still needed for the next rank (the game's own table, as the panel's gauge fills), -1 at the top.
struct Stats { int points[3] = {}; int level[3] = {}; int next[3] = {-1, -1, -1}; ue::UObject* names = nullptr; };
bool read(Stats& out);
std::string rank_name(const Stats& s, int stat);   // "Slacker"
std::string describe();                             // "Academics Slacker, Charm Plain, Courage Timid. 3000 yen"
int money();                                        // the wallet, or -1
int unread_mail();                                  // mail received and not yet opened, or -1 (this build's layout)
// A mail arrived and is not said yet: true once, then it counts as said (the area's arrival line carries it).
bool take_new_mail();
// A notice said this gain itself (the item notice's yen): the wallet's change by that much is not said again.
void money_told(int amount);
// While a script shows the money panel with a payment planned (a shop's "Buy it?"): "Price 2980 yen, you have 4800
// yen"; else "".
std::string price_line();
void tick();                                        // announces a stat going up or ranking up, and yen gained or spent
int last_up();                                      // the stat whose points rose last and no Stats up! panel has shown, or -1
void up_shown();                                    // a Stats up! panel has shown it
void install();                                     // finds GetHeroParameterHandle, hooks the money notice's flowscript command; /stats dev route
}  // namespace p3a::stats
