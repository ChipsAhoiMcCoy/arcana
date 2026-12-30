// Altered from Grim Dark (GD Access) by Austin Hicks, itself ported from Dark Vision (WrathAccess) by Bradley Renshaw; both zlib, see LICENSES/. This is not the original software.
#pragma once
// The mod's own sounds (wall-tone loops and positional cues): a small mixer on miniaudio's
// selected playback device.
#include "core/boxes.h"
#include "core/settings_text.h"
#include "core/spatializer.h"
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>
namespace p3a::core { struct SonarSolo; }
namespace p3a::audio {
bool init();
// At startup before init(), then on the game thread. Empty ID follows the Windows default.
std::vector<core::OutputDevice> outputs();
void select_output(std::string id);
const std::string& output_id();   // the preference, even while falling back
bool using_fallback();
bool output_ready();
void shutdown();
void tick();             // game thread: reopens the output after the device was lost or missing at launch
// The clock a sound's start is given in (steady_clock seconds: the sonar's own clock too).
double now_s();
// Game thread: how long the mod's ticks have been apart lately (seconds, 5 to 50 ms): the next tick comes about this
// much later, so a rhythm queues a sound due before then with its exact start, and the wall tones look this far ahead.
double tick_interval_s();
double schedule_horizon_s();  // next game frame plus one mixer block, for sample-timed repeats
void install_routes();   // the dev server's /audio, /audiomute and /audio/render
// Where a sound is, from the listener (the hero, facing the camera's yaw; world::spot makes one): a unit direction
// and the distance in metres. pan is the stereo fallback (the sine of the bearing).
// `placed`: the sound has a fixed accessibility map position in cm; while it plays, `follow` moves it in
// the listener's ears as the hero walks and the camera turns. Without it the sound stays where it started.
// flat_m: the distance across the ground alone (-1: not known, taken from dist_m and up).
// falloff: its level follows its distance by the distance curve (core::distance_gain) for as long as it plays, on top
// of the volume it was given: walked toward, a sound still playing grows louder.
struct Spot { float right = 0, up = 0, ahead = 1, dist_m = 0, pan = 0; bool placed = false; core::Vec3 map{}; float flat_m = -1; core::Falloff falloff = core::Falloff::None; };
// A Spot whose level follows its distance (see falloff).
inline Spot fading(Spot s, core::Falloff curve = core::Falloff::Standard) { s.falloff = curve; return s; }
// Once a frame (game thread): every playing sound with a place is heard from where the listener is now. `where`
// turns an already mapped place into a Spot from the current listener.
void follow(const std::function<Spot(core::Vec3)>& where);
// A sound from a place is heard through Dark Vision's stereo model (core/spatializer: capped level and time
// differences, darker behind). It was one of three placements to choose from; the other two are no longer offered.
// Dev: a beep rendered offline through the HRTF from `at` into a stereo 16-bit WAV (false = HRTF unavailable).
bool render_beep_wav(float freq, int ms, const Spot& at, const std::string& path);
// Looping sample channels (the wotr wall tones): a WAV decoded to mono at the mixer rate, looped
// seamlessly at a fixed pan, volume driven per frame (clamped 0..1, applied directly like wotr).
bool load_loop(int id, const std::string& wav_path, float pan);
void set_loop_volume(int id, float volume);
void set_loop_gain(int id, float gain);   // static trim multiplied with the volume (not clamped; loudness matching)
// Directory of this DLL (assets live next to it), with a trailing backslash.
std::string module_dir();
void set_master_volume(float v);   // the player's Master volume: scales every bus
// Buses: every sound plays on one, and each bus has its own volume (0..1, changes glide over one 10 ms block).
// Cues = the mod's signals (signal, signal_here); Walls = the looping channels. The master scales all of them; a new kind of sound gets
// its own bus (an entry here, a slider in settings.cpp). All voices' own volume changes glide (~5 ms) and the
// output goes through a limiter rather than a hard clip, so nothing clicks or crackles.
enum class Bus { Cues, Walls, Narration, Sonar, Count };
void set_bus_volume(Bus b, float v);
// A one-shot sample from a place: mono at the mixer rate (sample_rate), starting and ending on silence. Through the
// HRTF (panned without it). rate != 1 plays it faster or slower, pitch and length together.
using Pcm = std::shared_ptr<const std::vector<float>>;
// focus: a standalone focus sound or preview. A stick scan can also isolate a field sound by point.
// start_s: when it starts (now_s's clock), placed to the sample inside the mixer's block, so a rhythm queued a little
// ahead keeps its beat instead of falling on the game's frames and the mixer's 10 ms blocks; 0 or a time gone by: at
// once.
// point identifies a sonar source even after its sound has started.
void play(Pcm pcm, float volume, const Spot& at, Bus bus, float rate = 1.0f, bool focus = false, double start_s = 0, int point = -1);
// A held sound from a place, on the Cues bus: `pcm` looped seamlessly for as long as the caller asks for it again
// every frame (game thread); after 250 ms unasked, or release_hold, it fades out and ends. One per `id` (not 0):
// asking again moves it and glides it to the new volume, tone and wobble; `rate` changes take at once. `tone` 0..1:
// its brightness (1 as recorded; lower runs it through a low-pass, down to 350 Hz at 0: muffled). `wobble` 0..1: a
// tremolo's depth, its loudness swelling and dipping 6 times a second. Neither changes the pitch.
// `hold_ms`: how long it plays on unasked (the sound test holds one for its whole length in one call).
void hold(int id, Pcm pcm, float volume, const Spot& at, float rate, float tone, float wobble, int hold_ms = 250);
void release_hold(int id);
// Solo the selected sonar point. Shadow warnings, wall tones and narration continue.
void solo(core::SonarSolo selection);
int sample_rate();
// One of the mod's signals (core/sonar_cues.h: the Shadow's growl, the ambush ticks, the layer's
// tick) from a place, on the Cues bus. `signal` is the SignalCue's number.
void signal(int signal, float volume, const Spot& at, float rate = 1.0f, bool focus = false, double start_s = 0);
// The same from no place at all: in the middle of the head, both ears alike (a cue about the player, not a thing).
void signal_here(int signal, float volume, double start_s = 0);
// The narrator (audio description): a mono clip decoded at the mixer rate (decode_mono: WAV or MP3, any thread),
// played centred on the Narration bus. narrate replaces whatever was playing and returns its id; stop fades out.
// narration() reports the current clip: `played` == `total` with `ended` set means it played in full.
bool decode_mono(const std::string& path, std::vector<float>& out);
int narrate(std::shared_ptr<const std::vector<float>> pcm);
// Short stereo reflections from the movie on the same crossfading mixer as narration.
int transition(Pcm stereo, float movie_volume);
void stop_transition(int id);
void narrate_pause(bool paused);
void narrate_stop();
struct Narration { int id = -1; bool active = false, paused = false, ended = false; size_t played = 0, total = 0; };
Narration narration();
std::string status();   // dev: buses, voice counts, the limiter, the HRTF slots
void reset_stats();     // dev: the callback's max time and the HRTF fallback count start over
bool mute_process(bool mute);  // WASAPI session mute for this process (Windows keeps it for the next launch)
void release_dev_mute();       // unmute only if the mod's own mute (a dev launch's) is still set
}  // namespace p3a::audio
