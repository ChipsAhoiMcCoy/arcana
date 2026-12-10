// Altered from Grim Dark (GD Access) by Austin Hicks; zlib, see LICENSES/. This is not the original software.
#pragma once
#include <string>
#include <cstdint>
#include <string_view>
#include <vector>
#include "ring.h"
#include "core/speech_turns.h"
namespace p3a::speech {
bool init();            // loads prism, picks the best available backend
void shutdown();
// Where a line comes from decides whether it cuts off what is being said (core::SpeechTurns has the rule and its
// reasons): Player answers a press or a focus move and interrupts; Game is brought by the game itself (a notice, a
// screen it opens, a state change) and interrupts only when the player moved on since the last line; Callout (battle
// hits, a Shadow turning, an objective, a small notice alongside other speech: money, mail, Auto on) and Follow (the
// rest of a line just said: a landing after its title, "Next") queue. A Protected line (a scene
// description, a cut-in, a level-up) is cut by the next Game line only after a real button or key press, not a
// trigger pull. The log names each line's reason: [speak!player], [speak game-queued], ...
using Source = core::LineSource;
inline constexpr Source Player = Source::Player, Game = Source::Game, Callout = Source::Callout, Follow = Source::Follow;
enum class Mark : uint8_t { Plain, Protected };
inline constexpr Mark Protected = Mark::Protected;
void speak(std::string_view utf8, Source from, Mark mark = Mark::Plain);
// Distinct facts read as a list (a status line: the date, the area, the money): each its own utterance, so the
// screen reader pauses between them as it does between lines; one long string runs them together (the player's ear,
// 2026-11-14). The first part comes `from` where the list does, the rest follow it; empty parts are skipped.
void speak_parts(const std::vector<std::string>& parts, Source from, Mark mark = Mark::Plain);
void stop();
// The player pressed a button or key: what is being said stops, as a screen reader stops its speech on a key, so a
// confirm does not leave a description reading into what comes next (the player on a controller, 2026-11-15). A key
// stops speech only on a speech engine (SAPI, OneCore): a screen reader does that itself. It counts for moved_on.
// Walking (the left stick, the movement keys while exploring) is not a press: its callers do not count it.
void player_pressed(bool keyboard);
// Whether the player moved on (a press or a trigger pull) since the last line was spoken.
bool moved_on();
// A trigger pulled past the game's threshold: it counts for moved_on without stopping the speech (RT opens Theurgy in
// battle). One pulled while the other is held opens the mod layer and does not count.
void trigger_pulled(bool other_held);
// The mod layer opened (both triggers held): the first trigger's pull is taken back, unless a line answered it.
void layer_opened();
uint64_t count();      // lines spoken so far (a reader can tell whether anything else spoke since its last line)
int speaking();         // 1 speaking, 0 quiet, -1 the backend cannot tell (or muted)
const char* backend_name();
void set_muted(bool m);  // muted: nothing reaches the backend, but history still records
bool muted();
std::string timing();   // the backend's slowest speak call (/health)
std::vector<uint64_t> bench(int n);   // dev: n interrupting calls with a single space, each call's microseconds
LineRing& history();     // the last 500 lines passed to speak(), for the dev server
}  // namespace p3a::speech
