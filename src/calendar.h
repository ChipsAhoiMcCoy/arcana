#pragma once
#include <string>

namespace p3a::calendar {
// The game's date (UCldBpFuncLib) and the announcements of a new day or time of day. Game thread.
// `unknown`: Episode Aigis hides the date in places (AstreaFuncLib.IsDateUnknown: the field's date reads "?/?" and its
// time of day "Indeterminate", a save made there likewise); the getters still answer the last real date.
struct Now { int month = 0, day = 0, weekday = 0, time_zone = 0; bool holiday = false; int moon = 0; int total = -1; bool valid = false; bool unknown = false; };
Now now();
std::string describe(const Now& n);               // "April 6, Monday, Late Night" (core/calendar_text + the game's time of day); "Date unknown"
bool shows_moon();                                // the date shows the moon (and its full-moon countdown): not in Episode Aigis
std::string moon_phase(int age);                  // ECldMoonAge -> "Full moon"
std::string moon_mark(int age);                   // the phases the calendar grid marks (quarters, full, new), else ""
int days_to_full_moon(int total_day);             // days from this one to the next full moon (0 on one), -1 unknown
void tick();                                      // announces a new day (the day change) or time of day (the time change)
void install();                                   // /calendar/change dev route
}  // namespace p3a::calendar
