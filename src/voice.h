#pragma once
#include <cstdint>
#include <string>

namespace p3a::voice {
// The game's voice players: when a voiced line starts (the setting "Voiced dialogue" keeps the screen reader quiet
// for it). Game thread.
void tick();                                   // every mod tick, before msg::tick
// The newest start of a voice with this cue, as a count of voice starts (1 for the first; 0: none of the last 16
// starts had it). A later start has a higher number.
uint64_t started(int cue);
// Whether the event voice sheets loaded now (Voice_Event_*) have this cue: 1 yes, 0 none of them has it (the line
// will not be voiced), -1 no event sheet loaded or none answered. Game thread.
int event_has_cue(int cue);
// The length of this cue in milliseconds, the longest among the voice sheets loaded now (Voice_*, voice_*); -1 when
// none has it. Game thread.
int cue_ms(int cue);
// Whether a field voice sheet loaded now (Voice_Dungeon: the party's and the navigator's lines while exploring) has
// this cue and no event sheet does. Game thread.
bool field_cue(int cue);
bool playing();
// The setting VoiceEndSound's cue from the game's system cue sheet, through USoundApp::PlayComSE (none for "Next"
// or off).
void play_end_sound();
// A cue of the game's system sheet (the menus' own sounds), through USoundApp::PlayComSE. Game thread.
enum SystemCue { CueCursor = 0, CueDecide = 1, CueCancel = 2, CueMenuOpen = 3, CueMenuClose = 4, CuePage = 5, CueBuzzer = 8, CueMessage = 9, CueWindowOpen = 21, CueOption = 28 };
void play_system_sound(int cue);
void install();                                // dev route /voice
}  // namespace p3a::voice
