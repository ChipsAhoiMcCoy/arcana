#include "sonar.h"
#include "audio.h"
#include "core/boxes.h"
#include "core/sonar_cues.h"
#include "core/sonar_field.h"
#include "core/spatializer.h"
#include "core/strings.h"
#include "devserver.h"
#include "doors.h"
#include "floors.h"
#include "input.h"
#include "log.h"
#include "nav.h"
#include "speech.h"
#include "world.h"
#include <windows.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <format>
#include <map>
#include <memory>
#include <vector>

namespace p3a::sonar {
namespace {
using core::SonarCue;
using world::FVector;

constexpr int kKinds = (int)SonarCue::Count;
// Each kind of sound, in SonarCue's order: its name (the log, /sonar), the setting that switches it, and the points
// of interest it sounds for.
struct KindInfo { const char* name; settings::Id setting; poi::Kind poi; };
constexpr KindInfo kKind[kKinds] = {
  {"exit", settings::SonarExits, poi::Kind::Exit},
  {"person", settings::SonarPeople, poi::Kind::Person},  {"shop", settings::SonarShops, poi::Kind::Shop},
  {"object", settings::SonarThings, poi::Kind::Thing},   {"event", settings::SonarEvents, poi::Kind::Event},
  {"fragment", settings::SonarFragments, poi::Kind::Fragment},
};
static_assert((int)SonarCue::Exit == 0 && (int)SonarCue::Person == 1 && (int)SonarCue::Shop == 2 &&
              (int)SonarCue::Thing == 3 && (int)SonarCue::Event == 4 && (int)SonarCue::Fragment == 5, "kKind is in SonarCue's order");
constexpr float kBehindRate = 0.84f;   // a sound behind plays lower: three semitones down
constexpr ULONGLONG kRescanMs = 250;   // how often the list of things is read again (their sounds are placed per pulse)
constexpr float kLookAheadCm = 300.0f; // how far past the range that reading looks

// Per-kind level trims in dB (the cues are made at one RMS; a kind that still stands out is trimmed here; dev:
// /sonar?trim=kind,dB).
// One more sound than the kinds with a switch of their own: a stairway to another floor of the same place (poi::Kind::Way,
// floors.cpp). It is an exit to the list and to the settings (the Exits switch), with its own sound: the Kingdom Hearts
// mod's ladder (four wooden knocks climbing like rungs; assets/audio/sonar/stairs.wav), at the rhythm of everything
// else, from where the stairway is walked into (floors::lead; the user's call, 2026-11-25: a line of tones across its
// width was tried first; one point is what a player walks at to be sure of going in).
constexpr int kStairs = kDemoStairs;
constexpr int kSounds = kKinds + 1;
const char* kind_name(int kind) { return kind == kStairs ? "stairs" : kKind[kind].name; }
float g_trim_db[kSounds] = {};
constexpr settings::Id kVolume[] = {
  settings::SonarExitVolume, settings::SonarPersonVolume, settings::SonarShopVolume, settings::SonarObjectVolume,
  settings::SonarEventVolume, settings::SonarFragmentVolume, settings::SonarStairsVolume
};
static_assert(std::size(kVolume) == kSounds);

// Shared by field pulses, focused points, previews and Sound test. The mixer still applies Sonar and Master.
float level(int kind) {
  return kind >= 0 && kind < kSounds ? settings::get(kVolume[kind]) / 100.0f : 0.0f;
}

// A thing's body (poi::Body, read at each rescan): its sound comes from the body's point nearest the hero, placed
// again for every pulse (poi::place_of).
using poi::Body;
using poi::Place;
using poi::place_of;
float dist_m(const FVector& a, const FVector& b) {
  return std::sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z)) / 100.0f;
}

struct Source { ue::WeakObj obj; int kind; FVector loc; bool selected; Body body; };
// Where a thing is now, from `me`: a stairway's place is where it is walked into from where the hero stands
// (floors::lead), which moves on ahead of him as he climbs; the list's reading of it, four times a second, would
// fall behind him on the stairs.
FVector place_now(const ue::WeakObj& obj, int kind, const FVector& loc, const FVector& me);

// Focus solos a point among sonar pulses. Danger cues stay audible. Held while
// a point is chosen in the list (until the controller's layer closes, or
// kFocusMs after a key, or once the hero walks off) and while the right stick points somewhere.
struct Focus { ue::WeakObj obj; int kind = -1; bool shadow = false; FVector loc{}; bool has = false; Body body; };
Focus g_focus;
core::SonarSolo g_solo;
ULONGLONG g_focus_until = 0;     // the list's choice, by key: held this long
bool g_focus_layer = false;      // the list's choice with the controller's layer open: held until it closes
bool g_focus_stick = false;      // the right stick is on a direction
FVector g_focus_from{};          // where the hero was at the list's choice
double g_focus_last = 0;        // previous pulse, or zero until the route ping finishes
double g_focus_next = 0;        // Classic fixes the next interval at the start of each pulse
constexpr ULONGLONG kFocusMs = 3000;
constexpr float kFocusWalkM = 1.0f;          // the hero walked this far from the choice: the field comes back
std::vector<Source> g_sources;
std::vector<core::SonarField::Item> g_audible;
core::SonarField g_field;
ULONGLONG g_scan_at = 0;
long long g_fired = 0;
bool g_trace = false;   // dev: /sonar?trace=1 logs every sound with where it was heard from

FVector place_now(const ue::WeakObj& obj, int kind, const FVector& loc, const FVector& me) {
  FVector at = loc;
  if (kind == kStairs) floors::lead(obj.resolve(), me, at);
  return at;
}
constexpr int cue_of(poi::Kind k) {
  if (k == poi::Kind::Way) return kStairs;
  const auto kind = poi::review_kind(k);
  for (int i = 0; i < kKinds; ++i) if (kKind[i].poi == kind) return i;
  return -1;   // Shadows: their own sounds
}
static_assert(cue_of(poi::Kind::Door) == (int)SonarCue::Exit &&
              kKind[cue_of(poi::Kind::Door)].setting == settings::SonarExits);
static_assert(cue_of(poi::Kind::Shop) == (int)SonarCue::Shop &&
              kKind[cue_of(poi::Kind::Shop)].setting == settings::SonarShops);

bool kind_on(int kind) {
  if (kind == kStairs) return settings::on(settings::SonarExits);
  return kind >= 0 && kind < kKinds && settings::on(kKind[kind].setting);
}

// The sounds, made once at the mixer's rate. A kind with a file in assets/audio/sonar (<its name>.wav) plays the
// file: Grim Dark's sonar sounds for their nearest kin here (the user, 2026-11-13) -- its dungeon entrance for the
// exits and doors, its interactable (chests, levers, notes) for the objects, its ruined shrine (used, it starts a fight) for the
// events, its loot for the fragments. The rest (people, shops) have no counterpart there and keep the sounds
// made in core/sonar_cues. Always the whole sound at its own pitch, as Grim Dark plays it: up close a sound longer
// than its rhythm starts again over its own tail, and the rhythm keeps following the distance. Tried and dropped
// (the user, 2026-11-13): the brief forms (cut to under 0.09 s for a thing too near for the whole one to fit its
// rhythm) cut the files short; holding the rhythm back for the whole sound kept the exit's 0.4 s
// sound from getting faster inside about 3.5 m; playing it faster to fit raised its pitch.
audio::Pcm cue(int kind) {
  static audio::Pcm made[kSounds];
  if (kind < 0 || kind >= kSounds) return nullptr;
  audio::Pcm& p = made[kind];
  if (p) return p;
  const int rate = audio::sample_rate();
  std::vector<float> file;
  const std::string path = audio::module_dir() + "assets\\audio\\sonar\\" + kind_name(kind) + ".wav";
  if (GetFileAttributesA(path.c_str()) != INVALID_FILE_ATTRIBUTES && audio::decode_mono(path, file)) file = core::file_cue(std::move(file), rate);
  if (!file.empty()) {
    log::writef("sonar: {} plays {} ({:.0f} ms)", kind_name(kind), path, 1000.0 * file.size() / rate);
    p = std::make_shared<const std::vector<float>>(std::move(file));
  } else {
    // the stairs' file missing: the exit's made sound stands in
    p = std::make_shared<const std::vector<float>>(core::sonar_cue(kind == kStairs ? SonarCue::Exit : (SonarCue)kind, rate));
  }
  return p;
}

// A thing's sound as it plays from `at`: lower, so longer, from behind.
struct Voice { audio::Pcm pcm; float rate = 1.0f; };
Voice voice(int kind, const audio::Spot& at) {
  Voice v;
  // Lower behind: in the top-down mode too (behind is the south there). The stereo model's darkening behind barely reaches
  // the thump of exits and doors, so without it they sounded the same north and south.
  v.rate = at.ahead < -0.2f ? kBehindRate : 1.0f;
  v.pcm = cue(kind);
  return v;
}

core::Falloff falloff() {
  return g_field.params().classic ? core::Falloff::Classic : core::Falloff::Standard;
}

// Classic recalculates the next beat as the player moves, up to one frame ahead.
double horizon_s() {
  return g_field.params().classic ? audio::tick_interval_s() : audio::schedule_horizon_s();
}

float range_m() { return (float)settings::get(settings::SonarRange); }
// The mixer follows distance throughout each sound. start_s is on audio::now_s.
void emit(int kind, const FVector& me, core::Vec3 at, bool focus = false, float background = 1.0f, double start_s = 0, int id = -1, bool inside = false) {
  const float gain = level(kind);
  if (gain <= 0) return;
  audio::Spot s = inside ? audio::Spot{} : audio::fading(world::map_spot(me, at), falloff());   // inside it: ahead and centred, at full level, and it stays so
  Voice v = voice(kind, s);
  if (!v.pcm) return;
  float vol = gain * background * std::pow(10.0f, g_trim_db[kind] / 20.0f);
  audio::play(std::move(v.pcm), vol, s, audio::Bus::Sonar, v.rate, focus, start_s, id);
  if (g_trace) log::writef("sonar trace: {} #{} yaw {:.0f} me ({:.0f}, {:.0f}, {:.0f}) map ({:.0f}, {:.0f}, {:.0f}) right {:+.2f} ahead {:+.2f} up {:+.2f} {:.1f} m vol {:.2f} rate {:.2f}",
                          kind_name(kind), id, world::north_up() ? world::move_yaw() : world::camera_yaw(), me.x, me.y, me.z, at.x, at.y, at.z, s.right, s.ahead, s.up, s.dist_m, vol * core::distance_gain(s.dist_m, s.falloff), v.rate);
  ++g_fired;
}

// The field is heard while the player walks it: a hero, no message window, no menu, no battle, no story scene, and
// the hero the player's to move (not opening a door or picking something up).
bool in_field() { return world::in_control(); }

// Collect candidates a little beyond the range. Choose the audible ones from their current distances each frame.
void rescan() {
  g_sources.clear();
  poi::Poi sel;
  bool has_sel = poi::selected(sel) && cue_of(sel.kind) >= 0;
  const int scope = settings::get(settings::SonarScope);
  if (scope == settings::ScopeSelected) {
    if (has_sel) g_sources.push_back({sel.obj, cue_of(sel.kind), sel.loc, true, sel.body});
    return;
  }
  for (const poi::Poi& p : poi::scan(range_m() * 100.0f + kLookAheadCm, true)) {
    int kind = cue_of(p.kind);
    bool is_sel = has_sel && p.obj == sel.obj;
    if (!is_sel && (!kind_on(kind) || (scope == settings::ScopeCategory && !poi::in_selected_category(p)))) continue;
    g_sources.push_back({p.obj, kind, p.loc, is_sel, p.body});
  }
}

double now_s() {
  using namespace std::chrono;
  return duration<double>(steady_clock::now().time_since_epoch()).count();
}
void silence() { g_field.reset(); g_sources.clear(); g_audible.clear(); g_scan_at = 0; }

// ---- the route ping (Grim Dark's world.cpp: route_kind, play_route_sound) ----
// Its rule in this game's centimetres: no complete navmesh path, or one ending away from the thing, is unreachable; a
// path no longer than the straight line * 1.2 + 1 m to a thing in sight is straight; anything else goes round. The
// mod's own ways of reaching things count as they do for the walk (nav.cpp): a closed door between is unreachable, the
// body's way round a room's furniture (or to something near with no navmesh path) is a path.
constexpr float kRouteFloorCm = 250.0f;      // in height: more is another floor (nav::path_ends_at's own leeway)
constexpr float kRouteDirectRatio = 1.2f;    // Grim Dark's kRouteDirectRatio
constexpr float kRouteDirectSlackCm = 100.0f;   // Grim Dark's kRouteDirectSlack (1 unit)
constexpr float kRouteBodyCm = 2500.0f;      // nav.cpp's kBodyReach: the walk finds its own way this near
double g_ping_end = 0;   // only a standalone focus waits for the route ping

float flat_cm(const FVector& a, const FVector& b) { return std::hypot(a.x - b.x, a.y - b.y); }

// The hero sees it: a line from his eyes to it meets nothing but the thing (people are looked past, as doors.cpp does).
bool in_sight(ue::UObject* thing, const FVector& me, const FVector& at) {
  FVector a{me.x, me.y, me.z + 60.0f}, b{at.x, at.y, at.z + 50.0f};
  float len = std::sqrt((b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y) + (b.z - a.z) * (b.z - a.z));
  std::vector<ue::UObject*> people;
  world::Hit hit = world::line(a, b, "Pawn", &people);
  return !hit.hit || (thing && hit.actor == thing) || hit.distance > len - 100.0f;
}

const char* route_kind(const poi::Poi& p, const FVector& me) {
  ue::UObject* t = p.obj.resolve();
  const FVector at = t ? world::actor_location(t) : p.loc;
  if (t) {
    doors::Way way = doors::walk_way(t, me, at);
    if (way == doors::Way::behind) return "unreachable";
    if (way == doors::Way::in_room || way == doors::Way::other_side) return "path";
  }
  bool partial = false, projected = false;
  auto path = nav::path_to(me, t, at, partial, &projected);
  // The hero can walk straight into a teleporter even when the path to its nearest navmesh goes round the back.
  if ((path.empty() || projected) && nav::straight_in(t, me)) return "straight";
  const bool close_by = flat_cm(me, at) < kRouteBodyCm && std::fabs(me.z - at.z) < kRouteFloorCm;   // on this floor
  // A partial path that ends at the thing reaches it, as for the list and the walk (poi.cpp walkable, nav.cpp): a
  // hit's box floats over the floor, off the navmesh. Tartarus' stairs, teleporter and Gatekeeper pinged
  // "unreachable" from past 25 m, and the walk went there (Arqa 28F, 2026-11-25). The end test below decides.
  if (path.empty()) return close_by ? "path" : "unreachable";
  if (!nav::path_ends_at(path, t, at)) return close_by ? "path" : "unreachable";   // the walk's own test
  float len = 0;
  FVector prev = me;
  for (const FVector& q : path) { len += flat_cm(prev, q); prev = q; }
  if (len <= flat_cm(me, at) * kRouteDirectRatio + kRouteDirectSlackCm && in_sight(t, me, at)) return "straight";
  return "path";
}

audio::Pcm ping_sound(const char* kind) {
  static std::map<std::string, audio::Pcm> made;
  audio::Pcm& p = made[kind];
  if (p) return p;
  std::vector<float> file;
  const std::string path = audio::module_dir() + "assets\\audio\\review_" + kind + ".wav";
  if (!audio::decode_mono(path, file) || file.empty()) { log::writef("sonar: no route ping at {}", path); return nullptr; }
  p = std::make_shared<const std::vector<float>>(std::move(file));
  return p;
}

// List focus and targets without an existing field rhythm start after the route ping.
void sound_focus(const FVector& me) {
  if (!g_focus.has || g_solo.field) return;
  const Place pl = place_of(place_now(g_focus.obj, g_focus.kind, g_focus.loc, me), g_focus.body, me);
  const double now = now_s();
  const auto& params = g_field.params();
  const double period = params.focus_period(pl.dist_m);
  double due = g_ping_end;
  if (g_focus_last) due = params.classic ? g_focus_next : g_focus_last + period;
  if (due > now + horizon_s()) return;
  const double start = std::max(due, now);
  if (g_focus.shadow) audio::signal((int)core::SignalCue::Shadow, 1.0f, audio::fading(world::map_spot(me, pl.at)), 1.0f, true, start);
  else emit(g_focus.kind, me, pl.at, true, 1.0f, start, g_focus.obj.index, pl.inside);
  g_focus_last = start;
  g_focus_next = start + period;
}

// A scan with no target still silences background sonar until the stick returns to center.
void focus_on(const poi::Poi* p, bool stick) {
  g_focus_stick = stick;
  g_focus = {};
  if (p) {
    g_focus = {p->obj, cue_of(p->kind), p->kind == poi::Kind::Enemy, p->loc, false, p->body};
    g_focus.has = g_focus.kind >= 0 || g_focus.shadow;
  }
  // Classic and list selections start a separate rhythm after the route ping.
  // Otherwise the stick can isolate a playing point, including its queued beats.
  const bool keep_field = stick && !g_field.params().classic;
  g_solo = keep_field && settings::on(settings::Sonar)
      ? core::SonarField::stick_solo(g_audible, g_focus.obj.index, g_focus.kind)
      : core::SonarSolo{true, g_focus.obj.index, false};
  audio::solo(g_solo);
  if (!keep_field) silence();
  g_focus_last = 0;
  FVector me;
  if (!g_solo.field && world::player_location(me)) sound_focus(me);
}

// Whether the focus holds this frame. The list's hold ends when the layer closes, its time is up, or the hero walks
// off; the stick's when it is let go.
bool focus_held() {
  if (g_focus_layer && !input::layer_open()) g_focus_layer = false;
  if (g_focus_layer || GetTickCount64() < g_focus_until) {
    FVector me;
    if (world::player_location(me) && dist_m(me, g_focus_from) > kFocusWalkM) { g_focus_layer = false; g_focus_until = 0; }
  }
  return g_focus_stick || g_focus_layer || GetTickCount64() < g_focus_until;
}

void focus_off() {
  if (!g_solo.active) return;
  g_solo = {};
  g_focus = {};
  g_focus_stick = g_focus_layer = false;
  g_focus_until = 0;
  audio::solo(g_solo);
}

// Classic starts the field over after either kind of focus. By default the
// stick keeps all clocks running so the same beat continues on release.
bool focus_tick() {
  if (!g_solo.active) return false;
  if (!in_field() || !focus_held()) { focus_off(); return false; }
  if (g_solo.field && !settings::on(settings::Sonar)) {
    g_solo.field = false;
    audio::solo(g_solo);
  }
  const bool suspend = !g_focus_stick || g_field.params().classic;
  if (g_solo.field || !g_focus.has) return suspend;
  FVector me;
  if (!world::player_location(me)) return true;
  poi::Poi sel;   // the list's choice is followed where it goes (a person walking)
  if (!g_focus_stick && poi::selected(sel) && sel.obj == g_focus.obj) {
    g_focus.loc = sel.loc;
    g_focus.body = sel.body;
  }
  sound_focus(me);
  return suspend;
}
}  // namespace

void set_classic(bool classic) {
  if (g_field.params().classic == classic) return;
  focus_off();
  g_field.set_classic(classic);
  g_audible.clear();
  g_scan_at = 0;
}

void tick() {
  if (focus_tick()) return;
  if (!settings::on(settings::Sonar) || !in_field()) { silence(); return; }
  FVector me;
  if (!world::player_location(me)) { silence(); return; }
  ULONGLONG now = GetTickCount64();
  static uint64_t side = 0;
  if (side != doors::side_stamp() || now - g_scan_at >= kRescanMs) {
    side = doors::side_stamp();
    g_scan_at = now;
    rescan();
  }
  auto& items = g_audible;
  items.clear();
  const bool any_distance = settings::get(settings::SonarScope) == settings::ScopeSelected;
  float nearest = 1e9f;
  for (const Source& s : g_sources) {
    if (level(s.kind) <= 0 || !s.obj.resolve()) continue;   // a muted nearby point must not duck the others
    const float d = place_of(place_now(s.obj, s.kind, s.loc, me), s.body, me).dist_m;
    items.push_back({(unsigned)s.obj.index, d, s.kind, any_distance || s.kind == (int)SonarCue::Event});
  }
  core::SonarField::choose(items, range_m());
  // Keep the same clock if the player backs out of range while holding the stick.
  // The stick's list can reach beyond the field's scan, even after a rescan.
  const bool beyond = g_solo.field && g_focus.obj.resolve() &&
      std::none_of(items.begin(), items.end(), [](const auto& item) { return item.id == (unsigned)g_solo.point; });
  Place held{};
  if (beyond) {
    held = place_of(place_now(g_focus.obj, g_focus.kind, g_focus.loc, me), g_focus.body, me);
    items.push_back({(unsigned)g_solo.point, held.dist_m, g_focus.kind, true});
  }
  for (const auto& item : items) nearest = std::min(nearest, item.dist);
  // What sounded last tick and no longer does is forgotten; a thing's first sound is logged with its distance (how
  // early the player could have heard it).
  static std::vector<unsigned> heard;
  std::erase_if(heard, [&](unsigned id) { return std::none_of(items.begin(), items.end(), [&](const auto& it) { return it.id == id; }); });
  for (const core::SonarField::Ping& p : g_field.update(items, now_s(), horizon_s())) {
    if (beyond && p.id == (unsigned)g_solo.point) {
      emit(g_focus.kind, me, held.at, false, 1.0f, p.at, g_solo.point, held.inside);
      continue;
    }
    for (const Source& s : g_sources)
      if ((unsigned)s.obj.index == p.id) {
        // Something is beside the hero and this is not it (a metre's leeway: two things side by side both stay).
        const Place pl = place_of(place_now(s.obj, s.kind, s.loc, me), s.body, me);
        float background = g_field.params().background_gain(nearest, pl.dist_m);
        emit(s.kind, me, pl.at, false, background, p.at, s.obj.index, pl.inside);
        if (g_solo.allows((int)p.id, false) && std::find(heard.begin(), heard.end(), p.id) == heard.end()) {
          heard.push_back(p.id);
          log::writef("sonar: {} #{} first sounds at {:.1f} m{}", kind_name(s.kind), s.obj.index, pl.dist_m,
                      s.body.has ? std::format(" (its middle {:.1f} m)", place_of(s.loc, {}, me).dist_m) : std::string());
        }
        break;
      }
  }
}

void toggle() {
  settings::set(settings::Sonar, !settings::on(settings::Sonar));
  speech::speak(settings::on(settings::Sonar) ? strings::kSonarOn.c_str() : strings::kSonarOff.c_str(), speech::Player);
}

void ping(const poi::Poi& p) {
  FVector me;
  if (!world::exploring() || !world::player_location(me)) return;
  const char* kind = route_kind(p, me);
  audio::Pcm pcm = ping_sound(kind);
  if (!pcm) return;
  const Place pl = place_of(p.loc, p.body, me);
  const double len = (double)pcm->size() / audio::sample_rate();
  // Dark Vision's review ping: the sonar's own distance curve and pan (SonarSystem.PlayPathCue).
  audio::play(std::move(pcm), 1.0f, pl.inside ? audio::Spot{} : audio::fading(world::map_spot(me, pl.at), falloff()), audio::Bus::Cues, 1.0f, true);
  g_ping_end = now_s() + len;
  log::writef("sonar: route ping {} for {} at {:.1f} m", kind, p.name, pl.dist_m);
}

void selected(const poi::Poi& p) {
  ping(p);
  if (!settings::on(settings::Sonar) || !world::exploring()) return;
  FVector me;
  if (!world::player_location(me)) return;
  g_focus_from = me;
  g_focus_layer = input::layer_open();
  g_focus_until = GetTickCount64() + kFocusMs;
  focus_on(&p, false);
}

std::vector<poi::Poi> stick_points() {
  auto points = poi::scan();
  if (!settings::on(settings::Sonar)) return points;
  // The list can be set shorter than the sonar. Include points within sonar range too.
  auto include = [&](poi::Poi& p) {
    if (std::none_of(points.begin(), points.end(), [&](const auto& q) { return q.obj == p.obj; }))
      points.push_back(std::move(p));
  };
  const auto listed = points.size();
  const float end_cm = range_m() * 100.0f;
  if (settings::get(settings::SonarScope) == settings::ScopeSelected) {
    poi::Poi sel;
    if (poi::selected(sel) && cue_of(sel.kind) >= 0) include(sel);
  } else if (end_cm > settings::get(settings::PoiRange) * 100.0f) {
    for (auto& p : poi::scan(end_cm, true))
      if (p.dist <= end_cm || p.kind == poi::Kind::Event) include(p);
  }
  if (points.size() == listed) return points;
  std::sort(points.begin(), points.end(), [](const auto& a, const auto& b) {
    if (a.dist != b.dist) return a.dist < b.dist;
    return a.obj.key() < b.obj.key();
  });
  return points;
}

void stick(const poi::Poi* p) {
  if (!world::exploring()) return;
  if (p && g_focus_stick && g_focus.obj == p->obj) {
    g_focus.loc = p->loc;
    g_focus.body = p->body;
    return;
  }
  if (p) ping(*p);
  // A list announcement just before the stick took over mustn't prolong its solo.
  g_focus_layer = false;
  g_focus_until = 0;
  focus_on(p, true);
}

void stick_off() {
  if (!g_focus_stick) return;
  g_focus_stick = false;
  if (!focus_held()) focus_off();
}

bool preview(settings::Id id) {
  int kind = id == settings::SonarVolume ? (int)SonarCue::Thing : -1;
  for (int k = 0; k < kKinds; ++k) if (kKind[k].setting == id) kind = k;
  for (int k = 0; k < kSounds; ++k) if (kVolume[k] == id) kind = k;
  if (kind < 0) return false;
  if (id == settings::SonarVolume && level(kind) <= 0)
    for (int k = 0; k < kSounds; ++k) if (level(k) > 0) { kind = k; break; }
  demo(kind);
  return true;
}

void demo(int kind, bool behind) {
  const float gain = level(kind);
  if (gain <= 0) return;
  audio::Spot s{};   // straight ahead
  s.dist_m = 2.0f;
  if (behind) s.ahead = -1;
  audio::play(cue(kind), gain, s, audio::Bus::Sonar, behind ? kBehindRate : 1.0f, true);
}

void install() {
  // File decoding and loudness matching must be finished before the first
  // approach, including when a point is first found with the right stick.
  for (int kind = 0; kind < kSounds; ++kind) cue(kind);
  for (const char* route : {"path", "straight", "unreachable"}) ping_sound(route);
  dev::route("/sonar", [](const dev::Request& r, int&) {
    // /sonar | ?play=person (its sound, ahead) | ?trim=person,-3 (a kind's level in dB)
    std::string play = dev::arg(r, "play"), trim = dev::arg(r, "trim");
    if (dev::has(r, "trace")) g_trace = dev::arg(r, "trace") == "1";
    return dev::on_game([play, trim] {
      for (int k = 0; k < kSounds; ++k) {
        if (play == kind_name(k)) demo(k);
        if (size_t c = trim.find(','); c != std::string::npos && trim.substr(0, c) == kind_name(k)) g_trim_db[k] = (float)atof(trim.c_str() + c + 1);
      }
      std::string s = std::format("sonar on={} scope={} range={} m in_field={} sources={} tracked={} fired={}\ntrims dB:", settings::on(settings::Sonar),
                                  settings::get(settings::SonarScope), settings::get(settings::SonarRange), in_field(), g_audible.size(), g_field.tracked(), g_fired);
      for (int k = 0; k < kSounds; ++k) s += std::format(" {}={:+.1f}", kind_name(k), g_trim_db[k]);
      s += "\n";
      FVector me;
      if (world::player_location(me))
        for (const Source& src : g_sources) {
          if (std::none_of(g_audible.begin(), g_audible.end(), [&](const auto& it) { return it.id == (unsigned)src.obj.index; })) continue;
          const Place pl = place_of(place_now(src.obj, src.kind, src.loc, me), src.body, me);
          float d = pl.dist_m;
          audio::Spot at = pl.inside ? audio::Spot{} : world::map_spot(me, pl.at);
          std::string body = src.body.has ? std::format("  body {:.1f} x {:.1f} m, middle {:.1f} m{}", src.body.box.extent.x / 50.0f,
                                                        src.body.box.extent.y / 50.0f, place_of(src.loc, {}, me).dist_m, d == 0.0f ? ", inside" : "")
                                          : std::format("  no body (box {:.1f} x {:.1f} m)", src.body.box.extent.x / 50.0f, src.body.box.extent.y / 50.0f);
          s += std::format("  {:<7} {:5.1f} m  every {:.2f} s  gain {:.2f}  right {:+.2f} ahead {:+.2f} up {:+.2f}{}{}  #{}\n", kind_name(src.kind), d,
                           g_field.params().period_for(d), core::distance_gain(d, falloff()), at.right, at.ahead, at.up, body, src.selected ? "  selected" : "", src.obj.index);
        }
      return s;
    });
  }, "?play=kind ?trim=kind,dB the sonar: what sounds now, each kind's sound and level");
}
}  // namespace p3a::sonar
