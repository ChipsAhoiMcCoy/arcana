#pragma once
#include <string>

namespace p3a::ad {
// Audio description of the animated story movies (src/ad.cpp): the movie clock, and the narrator that
// follows it. Game thread.
struct Clock {
  bool playing = false;
  bool paused = false;
  std::string movie;   // the movie file's name less ".usm", e.g. MS_Event_Main_100_030_M_Movi_VP9 (else the source's name)
  double time = 0;     // GetTime: seconds into the movie
  int frame = -1;      // GetFrameNumber
  int audio_track = -1;   // 0 Japanese voices, 1 English
  bool event = false;  // a scene played in the engine (its LevelSequence's clock; movie = the sequence's name)
  bool fast = false;   // the scene is fast-forwarded: still playing, but no description is said over it
  bool battle = false;   // a battle's own scene (a boss's entrance, a first summon): event too
  // a Theurgy's scene (battle too): timed like a movie, its descriptions between its shouts, under the movies' setting
  bool theurgy = false;
  bool atom = false;   // Event movies use Atom sound cues instead of a muxed soundtrack
};
// A description's box holds the movie or scene paused (or has just let it go): the pause is the mod's, not the
// player's (the movie screen says nothing of it).
bool holding();
bool extended_event();   // an extended movie is bound to its story sequence
bool movie_box_up();
bool box_up();       // a scene description's box is up (it waits for Enter, Space or A)
// A title design has no sequence clock. Hold its PressWait state until confirmation.
bool begin_title(const char* english);
bool title_up();
void cancel_title();
// The review key on a box: its description said again, by the screen reader or the narrator. False: no box up.
bool repeat_box();
// Most recent description actually played in the current scene, for sets without a field name.
std::string scene_description();
// The playing movie's or scene's clock.
Clock clock();
void tick();                                   // every frame: follow the movie, play its descriptions
std::string selftest(const std::string& filter);   // decode every packed clip and check its length (any thread)
void register_routes();
// The mod is being unloaded (any thread, before the DLL is freed): waits for the clip decoders' worker threads to
// end, so none is left running code that is about to go away.
void unload();
}  // namespace p3a::ad
