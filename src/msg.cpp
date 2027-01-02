// Message windows. Layout (P3R community RE, rirurin/p3rpc.nativetypes Xrd777.cs, verified live 2026-10-27):
//   UMsgManager.ProcList (reflected)  TArray<UMsgProcItem*>
//   UMsgProcItem +0x48 pMsgItem, +0x50 pSelItem (both reflected)
//   UMsgItem     +0x28 FCurrentBmdPage* CurrentPage, +0x30 CurrentSpeaker, +0x88 mpMsgProcWindow (reflected)
//   FCurrentBmdPage +0x28 FCurrentBmdCharacterOverview* CharacterData; overview +0x48 Next = the first line
//   USelItem     +0x40 selIndex (the cursor's row on screen), +0x48 selCount, +0x50 TArray<SelBoxStruct2*> entries,
//                +0x60 its ListCursor (the answer under the cursor: row + top)
//   BmdPageToFString(FString* out, first line) renders a page to plain text (the game allocates out's buffer).
#include "msg.h"
#include "msg_render.h"
#include "core/bmd.h"
#include "poi.h"
#include "core/page_text.h"
#include "core/poi_text.h"
#include "core/speech_text.h"
#include "core/text_clean.h"
#include "core/dat_pick.h"
#include "core/tutorial_text.h"
#include "watch.h"
#include "core/strings.h"
#include "devserver.h"
#include "hooks.h"
#include "screens/util.h"
#include "screens/screen.h"
#include "party.h"
#include "stats.h"
#include "input.h"
#include "log.h"
#include "seh.h"
#include "settings.h"
#include "speech.h"
#include "ue/scan.h"
#include "ue/ue.h"
#include "audio.h"
#include "voice.h"
#include "world.h"
#include <format>
#include <map>
#include <set>
#include <utility>
#include <algorithm>
#include <memory>
#include <mutex>
#include <vector>

namespace p3a::msg {
using namespace ue;
static void** g_gmalloc;   // FMalloc** (GMalloc)
static int g_free_slot = -1;
static std::mutex g_mu;
static Current g_current;
// The last page outlives its window for review. Keep it apart from the backlog, which
// omits notices and tutorials and includes choices and scene descriptions.
static std::string g_last_page;
void remember_review(const std::string& line) { g_last_page = line; }
std::string last_page() { return g_last_page; }
// What the mod has read of one window. `page` is the address of the page read last, only ever compared with the
// window's current one; `sel_obj` is the choice list read last (index -1: none).
struct Seen { void* page = nullptr; WeakObj sel_obj, choice_prompt; uint64_t seq = 0; std::string spoken, chosen; std::set<std::string> said;
              int tut_page = -1; std::string tut_picture, tutorial_line, assist_name; };
// What a window said is forgotten when it closes (tick): the game reuses its proc and page for the next notice (the
// camp Persona list's "already equipped", the same text each Enter, was read only the first time, 2026-10-31).
static std::map<WeakObj::Key, Seen> g_seen;   // by UMsgProcItem (its index and name, not its address)
static uint64_t g_pages_spoken = 0;

// The list goes away before the question starts closing. Keep the exact window
// with its page so a following line on the same message proc keeps normal time.
bool is_choice_prompt(UObject* window) {
  for (const auto& [key, s] : g_seen)
    if (s.choice_prompt.resolve() == window) return true;
  return false;
}

// A page is compared with its digits blanked (core::no_digits): a countdown rewrites its page every second ("Settings
// will revert in 9 seconds.", the display settings prompt, 2026-10-28) and must be read once, not on every tick.
using core::no_digits;
using core::spoken_line;
// The last line said (digits blanked), until the message session ends: a notice read twice as one window opens is
// said once (the countdown prompt was read twice as it opened); the same notice opened again later is a new one.
static std::string g_last_key;
static bool just_said(const std::string& t) { return no_digits(t) == g_last_key; }
static void mark_said(const std::string& t) { g_last_key = no_digits(t); }

std::string take_fstring(FString& s) {
  std::string out = s.data ? to_utf8(s) : std::string();
  game_free(s.data);
  s.data = nullptr;
  return out;
}
void game_free(void* p) {
  if (!p || !g_gmalloc || !*g_gmalloc || g_free_slot < 0) return;
  void* m = *g_gmalloc;
  using Free_t = void (*)(void*, void*);
  ((Free_t)(*(void***)m)[g_free_slot])(m, p);
}
// FMalloc's vtable: FExec's destructor and Exec, then Malloc(size, alignment) at slot 2 (TryMalloc at slot 3 jumps
// to it; read 2026-10-28).
void* game_malloc(size_t n) {
  if (!g_gmalloc || !*g_gmalloc) return nullptr;
  void* m = *g_gmalloc;
  using Malloc_t = void* (*)(void*, size_t, uint32_t);
  return ((Malloc_t)(*(void***)m)[2])(m, n, 0);
}

static UObject* manager() {
  static const int id = watch::want("MsgManager");
  return watch::get(id);
}

// "Yes, 1 of 2": every list in the mod speaks its position this way. An answer's own full stop goes ("Nice to meet
// you., 1 of 3" read as a dot, 2026-10-29); an ellipsis stays, and an answer of "......" alone is named, as the
// list's own moves name it (it opened as "...... 1 of 2", 2026-11-24).
static std::string choice_line(const std::vector<std::string>& ch, size_t i) {
  return core::answer_line(ch[i], i + 1, ch.size());
}

static std::string window_kind(UObject* item) {
  UObject* win = get<UObject*>(item, "mpMsgProcWindow");
  std::string k = win ? name_of(class_of(win)) : name_of(class_of(item));
  if (k.rfind("MsgProcWindow_", 0) == 0) k = k.substr(14);
  return k;
}


// The game's log (B) lists every page of dialogue and thought and each answer chosen. Its storage is native and
// unmapped, so the mod keeps its own record of this session in the same order (game thread).
static std::vector<std::string> g_history;
static void remember(const std::string& kind, const std::string& line) {
  if (kind == "System" || kind == "Tutorial" || line.empty()) return;
  if (!g_history.empty() && g_history.back() == line) return;
  g_history.push_back(line);
  if (g_history.size() > 500) g_history.erase(g_history.begin());
}
const std::vector<std::string>& history() { return g_history; }
void remember_line(const std::string& line) { remember("Description", line); }


// Voiced dialogue (setting VoicedLines): a page that declares a voice (declares_voice) is never read (or only its
// speaker is named) and nothing waits for the voice: there is no fallback reading when none plays (the user's call,
// 2026-11-03). The page stays pending only to claim its voice's start for the end cue. The voice is the page's own by
// its cue: the page's voice function names the cue (core::declared_cue) and the sound manager's voice block holds the
// cue it was asked to play (voice::started). It can begin before the page has its text or some 350 ms after; a start
// counts once, and never one older than the last a page claimed.
struct Pending { std::string line, who; void* page = nullptr; uint64_t shown = 0; bool active = false, cue = false; int voice_cue = 0; };
static Pending g_pending;
static uint64_t g_voice_used = 0;   // the voice start a page already claimed (the next page must not claim it too)
// A page that waits for a key, once its voice (or the mod's reading of an unvoiced line: thoughts, everyday NPC talk)
// has ended: then "Next" or a game sound says so (setting VoiceEndSound).
static void* g_wait_page = nullptr;
static ue::WeakObj g_sel;   // the choice list up now (USelItem), from the last tick
static bool g_wait_speech = false;   // the mod read the page: its reading has to end before an end sound
static bool g_wait_spoke = false;    // the speech backend has reported that reading under way
static int g_wait_voice = 0;   // a short reaction can start after the reader has already been given the text
static void wait_for_key(void* page, bool after_speech, int voice = 0) {
  g_wait_page = page;
  g_wait_speech = after_speech;
  g_wait_spoke = false;
  g_wait_voice = voice;
}
// The page whose voice began (cleared by the next page), and whether that voice has ended since (Current::voice_done).
static void* g_voiced_page = nullptr;
static bool g_voiced_done = false;
// A hot reload's carry-over (save_history / load_history): the page whose voice had begun before the unload and whether
// it had ended. The first reading after the load is that page again, and keeps that state once (the log's skip).
static void* g_carried_page = nullptr;
static bool g_carried_done = false;
// The speaker is named only when the speaker changes: Junpei's second line in a row is read without "Junpei:". A line
// with no speaker (narration, a notice) ends the run, and so does the end of the message session outside a story scene
// (a new conversation). A scene's description read between two lines does not (the user's call, 2026-11-22). A scene closes its window between two speakers'
// lines, which ends the session: the run lasts while the scene plays (Junpei named on each of his windows, 2026-11-21).
static std::string g_last_speaker;
static std::string g_last_who;   // the last named speaker in this session: a window titled with it is that window's title
static bool may_be_voiced(const std::string& kind) {
  return settings::get(settings::VoicedLines) != settings::VoicedRead && kind != "System" && kind != "Tutorial" && kind != "Select";
}
// A scene's description (a story cut-in, a full-screen picture) queues behind what is being said and is protected: the
// dialogue page after it follows it unless the player pressed a button or key since. Every page is a line the game
// brings (speech::Game): one the player did not bring (a notice the game opens by itself, the Persona stock notice over
// the hero's level up, a page Auto turned) follows what is being said.
void say_description(const char* text) {
  if (!text || world::scene_fast()) return;   // fast-forward reads no dialogue either
  speech::speak(text, speech::Callout, speech::Protected);
}
static void voiced(const Pending& p) {
  if (settings::get(settings::VoicedLines) == settings::VoicedName && !p.who.empty()) speech::speak(p.who, speech::Game);
}
// Fast-forward (Tab, or Menu on a controller) in story scenes: AtlEvtSubsystem.IsHighSpeed. While it is on the
// scene's sequence runs four times faster (WorldSettings.MatineeTimeDilation 4; found 2026-10-29 by copying every
// object around two presses).
// While it is on, dialogue pages go by several a second: each would cut off the one before, so they go to the log
// unspoken. The last one held is read if it still shows when fast-forward ends, and before a choice list that stops it.
static bool g_ffwd = false;
// Auto (UMsgManager +0x34) turns pages on a timer for unvoiced lines: such a page came without a press, so it follows
// the last one (speech::Game) and never cuts it off before the screen reader finished it.
static std::string g_ffwd_line, g_ffwd_text;

// cue: the window waits for a key after this page (dialogue, thoughts and OK notices).
// The windows that go on by themselves in battle (the navigator's support lines, the party's remarks: BMD_BtlSupport*)
// and the party's voiced chatter in the field (MsgAssist, BMD_FldSupport_DungeonTalk_*) talk over what matters: they go
// to the log unspoken (the player's calls, 2026-11-01 for battle, 2026-11-06 for the field: "Thebel, floor 4" and "Junpei,
// HP 1 of 106" were cut off). A field line the game does not voice is still read, and so is one whose voice is only a
// reaction (voices_whole_line). The Reaper's warning is voiced too: the user is content with the voice. The setting
// ReadFieldVoices (off by default) reads the field's chatter all the same: for a player who hears the Japanese voices
// and wants the text (2026-12-02). Battle's support lines stay hushed.
static bool g_hush = false;
// Whether the game will voice a page: its BMD data (FCurrentBmdPage +0x20) opens with message functions, FE then a byte
// F0 | (1 + argument count), the function (table << 5 | index) and two bytes per argument; a voiced page has table 3
// function 1 with its first argument 1 (FE F7 61 02 01 .., the fourth argument the voice's cue: Yukari's 002_020 lines
// 1-3), an unvoiced one none, or the same function with 3 (Akihiko's everyday lines; measured 2026-11-03). Arguments are
// stored plus one per byte (01 01 is 0): a cue of 0 has no voice (the contract's "Did I spell that correctly?",
// FE F7 61 02 01 01 01 01 01 01 01..., where the Mysterious Boy's lines count 02, 03, ...; 2026-11-03).
// The field's support talk (MsgAssist) opens with the same function and another first argument (FE F7 61 03 ..): `any`
// takes any first argument, so that a line of chatter with a cue counts as voiced (2026-11-06).
// The walk itself is core::page_voice; the data has no length here, and the walk looks at its first 96 bytes'
// worth of functions (each read stays within 128 bytes).
static core::PageVoice page_voice(void* page, bool any = false) {
  core::PageVoice v;
  guarded([&] {
    uint8_t* d = page ? *(uint8_t**)((uint8_t*)page + 0x20) : nullptr;
    if (d) v = core::page_voice(d, 128, any);
  });
  return v;
}

// A field chatter line (MsgAssist) is hushed only when its voice speaks the whole line (core::voices_whole_line). A
// reaction voice (type 3, a voice_singleword grunt or laugh) says none of it: on the Overhead Bridge (field 302,
// 2026-11-15) Junpei's "Alright, bring on the big one!" and Yukari's "Hey, don't get too excited..." play one, and
// were never heard. Such a line is read as an unvoiced one is.
// A declared voice too short to say the page's text is a reaction whatever its type (core::voice_says_text): the line
// is read. Its length comes from the voice sheets loaded now; a cue none of them has is left to the other checks.
// The last answer is kept: a support window asks every tick it shows.
static bool too_short_for(int cue, const std::string& text) {
  if (!cue) return false;
  static int last_cue = 0;
  static std::string last_text;
  static bool last = false;
  if (cue == last_cue && text == last_text) return last;
  last_cue = cue; last_text = text; last = false;
  int ms = voice::cue_ms(cue);
  if (ms < 0 || core::voice_says_text(ms, text)) return false;
  log::writef("msg: voice cue {} lasts {} ms, too short for the line: read", cue, ms);
  return last = true;
}
static bool voices_whole_line(void* page, const std::string& text) {
  auto v = page_voice(page, true);
  return v.whole_line() && !too_short_for(v.cue, text);
}

static void say_dialogue(const std::string& line, const std::string& who, const std::string& kind, void* page, bool cue) {
  if (g_hush) return;
  if (cue) g_wait_page = nullptr;   // a simultaneous subtitle cannot cancel the waiting page
  if (page && page == g_carried_page) { g_voiced_page = page; g_voiced_done = g_carried_done; }
  else { g_voiced_page = nullptr; g_voiced_done = false; }
  g_carried_page = nullptr;
  g_ffwd_line.clear();
  if (g_ffwd && cue && kind != "System") {   // dialogue and thoughts only
    g_pending.active = false;
    g_ffwd_line = line;
    // the page's own text, compared with what the window shows when fast-forward ends
    g_ffwd_text = !who.empty() && line.rfind(who + ": ", 0) == 0 ? line.substr(who.size() + 2) : line;
    return;
  }
  // A line the game will not voice (its page declares none) is read at once; only a declared voice is waited for. A
  // cue the scene's voice sheets do not have never plays (the arcade hangout's stat-up page declares Junpei's 37, his
  // sheet ends at 36: the line stayed silent, 2026-11-17).
  auto voice_info = page_voice(page);
  int cue_declared = voice_info.cue;
  bool unvoiced = cue_declared && voice::event_has_cue(cue_declared) == 0;
  if (unvoiced) log::writef("msg: page declares voice cue {}, which no event voice sheet has: read", cue_declared);
  // The setting ReadFieldVoices reads a voiced line of the field's sheet (Fuuka's lines in Tartarus) as well.
  bool field_read = cue_declared && !unvoiced && settings::on(settings::ReadFieldVoices) && voice::field_cue(cue_declared);
  if (field_read) log::writef("msg: page declares field voice cue {}: read (Read voiced exploring lines)", cue_declared);
  const bool expect_voice = cue_declared && !unvoiced && (may_be_voiced(kind) || field_read);
  if (!expect_voice || field_read || !voice_info.whole_line() ||
      too_short_for(cue_declared, !who.empty() && line.rfind(who + ": ", 0) == 0 ? line.substr(who.size() + 2) : line)) {
    g_pending.active = false;
    speech::speak(line, speech::Game);
    // A reaction doesn't replace the text, but it still belongs before "Next".
    if (cue) wait_for_key(page, true, expect_voice ? cue_declared : 0);
    return;
  }
  g_pending = Pending{line, who == strings::kThinking ? std::string() : who, page, GetTickCount64(), true, cue, cue_declared};
  log::writef("msg: page declares voice cue {}", g_pending.voice_cue);
  voiced(g_pending);
}
// Speech that follows the page (its choice list): after the line, or alone if the line is voiced.
static void say_after(const std::string& line) {
  if (!g_ffwd_line.empty()) { speech::speak(g_ffwd_line, speech::Game); g_ffwd_line.clear(); }   // the question it answers
  speech::speak(line, speech::Follow);
}
static void pending_tick() {
  Pending& p = g_pending;
  if (!p.active) return;
  uint64_t now = GetTickCount64();
  if (core::claim_voice_start(voice::started(p.voice_cue), g_voice_used)) {
    g_voiced_page = p.page; g_voiced_done = false;
    log::writef("msg: voiced ({} ms after the page): {}", now - p.shown, p.line);
    p.active = false;
    if (p.cue) wait_for_key(p.page, false);
  }
}

static uint32_t g_presses = 0;
uint32_t press_count() { return g_presses; }
void player_pressed() {
  ++g_presses;
  bool blocking;
  { std::lock_guard lk(g_mu); blocking = g_current.blocking; }
  if (blocking) speech::stop();
  // The player went on from the page before its voice or reading ended: no "Next" or end sound for it. The page shows
  // for its closing frames, the voice stops, and the cue fell on the press (the player's report, 2026-11-24).
  if (g_wait_page) {
    log::writef("msg: confirm before the page's end: no end cue");
    g_wait_page = nullptr;
  }
}

// Auto is said only when the player switched it (Shift, or X on a controller). The game switches it off by itself
// where a scene's dialogue ends (2026-11-15, the full moon of 5/9: every "Auto off" fell at a scene's end, five of them
// just as a scene's description began, and talked over it); that change goes to the log only.
static bool g_auto_key = false;
void auto_key_pressed() { g_auto_key = true; }
static bool g_auto_on = false;
bool auto_on() { return g_auto_on; }

// The controller's confirm and cancel (A 0x1000, B 0x2000) and Auto (X 0x4000) pressed for the game: not in the mod
// layer or menu.
static void pad_press_tick() {
  static uint16_t pad_was = 0;
  uint16_t pad = input::real_buttons() & 0x7000;
  uint16_t pressed = pad & ~pad_was;
  if (pressed && !input::layer_open() && !input::modal()) {
    if (pressed & 0x3000) player_pressed();
    if (pressed & 0x4000) auto_key_pressed();
  }
  pad_was = pad;
}

// What one tick gathers from the windows: the state others read (msg::current) and what the end cue asks.
struct Tick {
  Current cur;
  bool in_battle = false;
  bool wait_showing = false, pending_showing = false, choosing = false;
  bool wait_system = false, notice_ready = false;
  UObject* sel_now = nullptr;
  void* cur_page = nullptr;
};

// A page of a window is said: spoken, held or hushed (say_dialogue), kept as the session's last line, recorded for
// the log and noted in the window's record. `who` is the speaker when the line names one; `log_line` always names
// the speaker; `icons` is the page whose button icons are logged (null: none).
static void say_page(Seen& s, const std::string& line, const std::string& who, const std::string& log_line, const std::string& text,
                     const std::string& kind, void* page, bool cue, void* icons) {
  ++g_pages_spoken;
  say_dialogue(line, who, kind, page, cue);
  mark_said(line);
  remember(kind, log_line);
  if (kind == "Tutorial") s.tutorial_line = line;
  if (!log_line.empty()) remember_review(kind == "Tutorial" ? line : log_line);
  if (icons) log_if_icons((uintptr_t)icons, text);
  s.spoken = text;
  s.said.insert(no_digits(text));
}

// MsgAssist builds each callout from a private copy of the BMD. Its address differs from the
// asset's mBuf. Read the converted file on the page itself, once when the window gets the line.
static std::string assist_speaker(void* page) {
  int dialog = page_info(page).dialog;
  if (dialog < 0) return {};
  std::string name;
  if (!guarded([&] {
    auto* buf = *(const uint8_t**)((uint8_t*)page + 0x18);
    if (!buf) return;
    uint32_t size = *(const uint32_t*)(buf + 4);
    if (size <= 16 * 1024 * 1024) name = core::bmd::support_speaker(buf, size, dialog);
  })) return {};
  return core::clean_text(name);
}

// UMsgSystem update (exe+0x125b9f0): state 9 finishes the opening animation. State 10 takes
// OK only with both input locks clear. The window's +0xE0 copies the answer mode used to
// distinguish OK from yes/no, including prompts without a question mark.
static bool system_notice_ready(UObject* item) {
  if (!ue::known_build()) return false;
  auto* win = (uint8_t*)get<UObject*>(item, "mpMsgProcWindow");
  auto* p = (uint8_t*)item;
  return win && core::system_notice_ready(*(int16_t*)(p + 0x3c), p[0x5c], p[0x5d], *(int32_t*)(win + 0xe0));
}

// One window's page: what it shows goes into the tick's state and what is new in it is said. Returns whether the
// window has text.
static bool read_window(Tick& tk, Seen& s, UObject* item, UObject* sel) {
  Current& cur = tk.cur;
  void* page = *(void**)((uint8_t*)item + 0x28);
  void* speaker = *(void**)((uint8_t*)item + 0x30);
  std::string text = page_string(page), who = page_string(speaker);
  // Inner monologue carries a developer placeholder speaker ("DEV: Internal MES"); the sighted player sees it as
  // a thought bubble, so the mod says "Thinking" instead of reading the placeholder.
  // The battle's game-over prompt has it without the prefix ("Internal MES", 2026-10-27).
  if (who.rfind("DEV:", 0) == 0 || who.rfind("Internal MES", 0) == 0) who = who.find("Internal") != std::string::npos ? strings::kThinking : "";
  if (text.empty()) return false;
  cur.open = true; cur.text = text; cur.kind = window_kind(item);
  tk.cur_page = page;
  std::string ic = name_of(class_of(item));
  if (ic == "MsgAssist" && !who.empty()) {
    if (page != s.page || text != s.spoken) s.assist_name = assist_speaker(page);
    if (!s.assist_name.empty()) who = s.assist_name;
  }
  bool own_pace = ic == "MsgAssist" || ic == "MsgSubtitles" || ic == "MsgMindSubtitles";
  if (!own_pace) cur.blocking = true;
  // Hushed lines still reach the log. Cutscene subtitles are read only if the player turned them on.
  bool subtitle = ic == "MsgSubtitles" || ic == "MsgMindSubtitles";
  g_hush = (ic == "MsgAssist" && !settings::on(settings::ReadFieldVoices) && voices_whole_line(page, text)) || (own_pace && tk.in_battle) || (subtitle && !settings::on(settings::Subtitles));
  if (who.empty() && cur.kind == "Mind") who = strings::kThinking;   // a thought bubble with no speaker line
  cur.speaker = who;
  // A tutorial's closing frames show its title alone as a page of a new window (no speaker): said already.
  std::string& last_who = g_last_who;
  bool title_echo = page != s.page && who.empty() && text == last_who;
  if (title_echo) s.said.insert(no_digits(text));
  if (!who.empty() && who != strings::kThinking) last_who = who;
  // The next page of a window is often built (and spoken from its buffer, below) a frame before it becomes
  // CurrentPage: then it is not said again (the shrine fortune's thoughts, 2026-10-28).
  bool echo = page != s.page && !s.spoken.empty() && text == s.spoken;
  if (echo) s.page = page;
  // System questions answer with the key-help buttons, not a choice list.
  auto hinted = [&](const std::string& t) {
    return !sel && cur.kind == "System" && core::is_question(t) ? t + " " + strings::inline_hint(strings::kYesNoHint()) : with_who_asked(t, t);
  };
  auto cue = [&](const std::string& t) {
    return core::page_takes_confirm(own_pace, cur.kind, cur.kind == "System" && (sel || core::is_question(t)));
  };
  // A tutorial turns its pages (Q and E) without replacing CurrentPage: the window keeps the shown page's index
  // (MsgProcWindow_Tutorial +0x74, the one before at +0x70, the page count at +0xA4; measured 2026-10-29), and
  // every page was built from the window's buffer when it opened, one dialog per page.
  int tut_page = -1, tut_pages = 0;
  // A tutorial's picture (its window draws one texture, loaded while it shows: T_UI_Tutorial_<kind>_<n>, seen
  // 2026-11-30) is described after the page that first shows it (core/tutorial_entries.inc). Found among the live
  // textures, newest first, only as a page is read: never per frame. Episode Aigis has its own pictures under
  // /Game/Astrea/ (and /Game/L10N/<lang>/Astrea/), most of them with a main-story picture's name: keyed
  // <name>_Astrea, so the main story's description is never read for one.
  auto tutorial_picture = [&](std::string& line) {
    static const int textures = watch::want("Texture2D", true);
    auto all = watch::all(textures);
    for (auto it = all.rbegin(); it != all.rend(); ++it) {
      std::string n = name_of(*it);
      if (!n.starts_with("T_UI_Tutorial_")) continue;
      if (core::astrea_package(path_name(*it))) n += "_Astrea";
      if (n != s.tut_picture) {
        s.tut_picture = n;
        if (std::string d = core::tutorial::picture(n); !d.empty()) line += " " + d;
      }
      return;
    }
  };
  if (cur.kind == "Tutorial")
    if (UObject* win = get<UObject*>(item, "mpMsgProcWindow"))
      guarded([&] { tut_page = *(int*)((uint8_t*)win + 0x74); tut_pages = *(int*)((uint8_t*)win + 0xA4); });
  if (page != s.page && !title_echo) {
    bool named = !who.empty() && who != g_last_speaker;
    std::string line = hinted(named ? spoken_line(who, text) : text);
    // A tutorial of several pages says the first one's position too, like the pages turned to.
    if (tut_page >= 0 && tut_pages > 1 && tut_pages < 64 && tut_page < tut_pages) line = core::position(line, (size_t)tut_page + 1, (size_t)tut_pages);
    if (cur.kind == "Tutorial") tutorial_picture(line);
    if (cur.kind != "System" || !just_said(line)) {   // dialogue may repeat a line ("...") on purpose
      // The log always names the speaker (and never holds a System question, so the key hint is not in it).
      say_page(s, line, named ? who : std::string(), spoken_line(who, text), text, cur.kind, page, cue(text), page);
      if (!g_hush) g_last_speaker = who;   // an unspoken line named nobody: the next line still names its speaker
    } else {
      s.spoken = text;
      s.said.insert(no_digits(text));
    }
    if (!who.empty()) s.said.insert(no_digits(who));   // a tutorial's title is a page of the same buffer: said already
    s.seq = created_seq();
  } else if (!title_echo) {
    // Later pages of a multi-page window are built from the same BMD buffer without replacing CurrentPage
    // (the system notices' page 2, measured 2026-10-27): speak any newer page of this buffer.
    void* buf = nullptr;
    guarded([&] { buf = *(void**)((uint8_t*)page + 0x18); });
    // A tutorial's page turned: the page it shows now, read again even when heard before, with its position.
    if (tut_page >= 0 && s.tut_page >= 0 && tut_page != s.tut_page) {
      std::string t = dialog_text(buf, tut_page);
      if (!t.empty() && t != s.spoken) {
        std::string line = tut_pages > tut_page && tut_pages < 64 ? core::position(t, (size_t)tut_page + 1, (size_t)tut_pages) : t;
        tutorial_picture(line);
        ++g_pages_spoken;
        speech::speak(line, speech::Player);
        mark_said(line);
        s.tutorial_line = spoken_line(who, line);
        remember_review(s.tutorial_line);
        s.spoken = t;
        s.said.insert(no_digits(t));
      }
    }
    // The game builds every page of a dialog at once, in one frame: the page the window shows (often into the window's
    // page object, in place) and the later ones beside it, which show only once the player turns to them. It also builds
    // the next dialog's pages while this one still shows. Both were read at once: the club door's two thoughts were read
    // over the first, and the fridge's notice (2026-11-12). Only a later page of the dialog shown, built after the page
    // shown (a system notice's page 2, built as it is turned to), is this window's.
    PageInfo shown = page_info(page);
    for (auto& c : created_since(s.seq)) {
      s.seq = c.seq;
      if (shown.dialog >= 0 && c.dialog >= 0 && c.dialog != shown.dialog) continue;
      if (c.obj != page && shown.dialog >= 0 && c.dialog == shown.dialog && c.page > shown.page && c.frame == shown.frame) continue;
      // A page laid out again (BmdSetTextSize runs on re-layout too) must not be spoken twice in one window.
      bool title = c.text == last_who;   // the window's own title
      if (buf && c.buf == buf && c.text != s.spoken && !s.said.count(no_digits(c.text)) && !title) {
        // A tutorial's later page: the page the window shows once turned (the DLC notice's came this way, dialogs 7
        // and 27, without their positions, 2026-10-29).
        std::string said = hinted(c.text);
        if (tut_page > 0 && tut_page < tut_pages && tut_pages < 64) said = core::position(said, (size_t)tut_page + 1, (size_t)tut_pages);
        // The same speaker goes on: not named again. The page object the ring recorded may be gone by now: its
        // icons are looked at only when it is the page the window holds.
        say_page(s, said, {}, spoken_line(who, c.text), c.text, cur.kind, page, cue(c.text), c.obj == page ? page : nullptr);
        cur.text = c.text;
      } else if (buf && c.buf == buf && no_digits(c.text) == no_digits(s.spoken)) {
        s.spoken = c.text;   // a countdown ticked: keep the current number for a re-read
      }
    }
    // The current page's own text changed in place (a tutorial's page 2 in the Velvet Room, 2026-10-27).
    bool title = text == last_who;
    if (text != s.spoken && !s.said.count(no_digits(text)) && !title) {
      say_page(s, hinted(text), {}, spoken_line(who, text), text, cur.kind, page, cue(text), nullptr);
    } else if (text != s.spoken && no_digits(text) == no_digits(s.spoken)) {
      s.spoken = text;   // a countdown ticked
    }
    if (!s.spoken.empty()) cur.text = s.spoken;
  }
  // Only a page that had text counts as seen: a fresh page is often empty for a frame or two before its text is
  // laid out, and marking it seen then silenced it for good (the dorm arrival thought, 2026-10-27).
  cur.tutorial_line = cur.kind == "Tutorial" ? s.tutorial_line : std::string();
  s.page = page; s.tut_page = tut_page;
  if (page == g_wait_page) {   // after this page's own say_dialogue, which may arm it
    tk.wait_showing = true;
    tk.wait_system = cur.kind == "System";
    if (tk.wait_system) tk.notice_ready = ic == "MsgSystem" && system_notice_ready(item);
  }
  if (page == g_pending.page) tk.pending_showing = true;
  return true;
}

// The event choice with its two answers side by side (USelAEventTypeB: the ending's "Close your eyes"): Left and
// Right set +0x40, which is the answer Enter takes (seen 2026-11-11: +0x40 = 1 took the second answer, the
// ListCursor still on 0).
bool side_by_side(UObject* sel) { return sel && ue::is_a(sel, "SelAEventTypeB"); }

bool choice_ready(UObject* sel) {
  if (!sel || !ue::known_build()) return false;
  return core::choice_ready(side_by_side(sel), *(int32_t*)((uint8_t*)sel + 0x28),
                            *(uint8_t*)(scan::exe_base() + 0x56ac964));
}

// A window's choice list: its answers and cursor go into the tick's state, a new list's focused answer is said once,
// and the answer under the cursor when the list closes goes in the log.
static void read_choices(Tick& tk, Seen& s, UObject* sel) {
  Current& cur = tk.cur;
  if (sel && is_live(sel)) {
    tk.choosing = true;
    tk.sel_now = sel;
    cur.open = true; cur.blocking = true;
    WeakObj list = WeakObj::of(sel);
    bool side = side_by_side(sel);
    // USelAEventTypeB builds both answers well before it checks Decide (state 6).
    // Keep the message modal but publish the answers and focus together once OK works.
    // Keep following the selected answer through the closing animation.
    if (side && !(s.sel_obj == list) && ue::known_build() && !choice_ready(sel)) return;
    // The answer under the cursor: the ListCursor at +0x60 (7 rows shown; +0x40 is only its row on screen). Two answers
    // side by side (side_by_side) are the exception: +0x40 is the answer and the ListCursor stays on 0; it opens at -1,
    // nothing picked, which the choice screen settles on the first answer as soon as the list takes input.
    int32_t row = *(int32_t*)((uint8_t*)sel + 0x40);
    uint32_t idx = side ? (uint32_t)(row < 0 ? 0 : row)
                        : (uint32_t)screens::ListCursor((uint8_t*)sel + 0x60).index();
    auto ch = choices_of(sel);
    cur.choices = ch; cur.choice = (int)idx;
    if (!(s.sel_obj == list)) {
      // A new choice list: the focused entry with its position, once (after the page it answers), when every entry
      // has its text -- the entries are empty for a frame or two after the list appears, like pages.
      if (core::all_filled(ch)) {
        // Under the money panel with a price planned (the TV shop): the price and the wallet first.
        if (idx < ch.size()) {
          // Under Fuuka's support panel (Tartarus): her SP, after the answer, so her skills come first (the whole
          // party before them was too long, the user, 2026-12-08; Shift+Apostrophe reads it).
          std::string price = stats::price_line(), support = party::support_panel_line();
          std::string line = price.empty() ? choice_line(ch, idx) : price + ". " + choice_line(ch, idx);
          say_after(support.empty() ? line : line + ". " + support);
        }
        s.sel_obj = list;
      }
    }
    // Moves are the choice menu's (screens/choice.cpp): it speaks them from its own focus.
    if (idx < ch.size() && !ch[idx].empty()) s.chosen = ch[idx];
  } else if (s.sel_obj.index >= 0) {   // the choice list closed: the answer goes in the log
    remember("Choice", s.chosen);
    s.sel_obj = WeakObj{}; s.chosen.clear();
  }
}

// A switch of the game's that is said when it changes while a conversation is on (Auto, fast-forward); a change with
// no window (the game resetting it) is only logged. `change(was, now)` words the log line. Returns whether it changed.
struct Toggle { uint32_t was = 0; bool window = false; };
static Toggle g_auto_said, g_ffwd_said;
static bool g_ffwd_ours = false;
void fast_forward_ours(bool on) { g_ffwd_ours = on; }
template <class F>
static bool announce_toggle(Toggle& t, uint32_t now, bool talking, const char* on, const char* off, F&& change,
                            bool theirs = true) {
  bool changed = now != t.was;
  if (changed) {
    bool heard = talking && t.window && theirs;
    log::writef("msg: {}{}", change(t.was, now), heard ? "" : " (no window)");
    if (heard) speech::speak(now ? on : off, speech::Callout);
    t.was = now;
  }
  t.window = talking;
  return changed;
}

// The page's voice, or the mod's reading of it, ended while the page still shows: the game waits for a key.
// "Next" is speech: queued behind the reading, it goes once the voice has ended. A sound has to wait for the reading
// too: once the backend has reported it under way and then done; a backend that cannot tell (NVDA: -1) plays it as
// the voice ends.
static bool narrating() {
  audio::Narration n = audio::narration();
  return n.active && !n.paused && !n.ended;
}
// A question with a choice list after it waits for no key: the list comes up once the page is shown. Its page says
// so: FCurrentBmdPage +0x40 bit 2, which MsgMessage's update (FUN_141259370, state 10, the key wait) takes as "go on
// by itself" (the shops' "Will that be all?", 0xA; the pages that wait for the key, 0x9; seen 2026-12-03). "Next"
// fell there half a second before the list.
static bool choice_follows(void* page) {
  uint32_t flags = 0;
  guarded([&] { flags = *(uint32_t*)((uint8_t*)page + 0x40); });
  return (flags & 2) != 0;
}
static void end_cue_tick(const Tick& tk, uint32_t autov) {
  if (!g_wait_page) return;
  int sp = speech::speaking();
  if (sp == 1) g_wait_spoke = true;
  bool next = settings::get(settings::VoiceEndSound) == settings::EndNext;
  bool reading_done = !g_wait_speech || sp == -1 || (g_wait_spoke && sp == 0);
  if (!tk.wait_showing || tk.choosing) g_wait_page = nullptr;
  else if (tk.wait_system) {
    // The notice has its own OK handler. Neither dialogue Auto nor the dialogue page flags advance it.
    if (!tk.notice_ready) return;
  } else if (choice_follows(g_wait_page)) {
    log::writef("msg: page goes on by itself: no end cue");
    g_wait_page = nullptr;
  }
  if (!g_wait_page) return;
  if (g_wait_voice) {
    if (!core::claim_voice_start(voice::started(g_wait_voice), g_voice_used)) return;
    g_wait_voice = 0;
  }
  // Keep the cue armed in case the player switches Auto off before the voice ends.
  if (voice::playing()) return;
  if (autov && !tk.wait_system) { g_wait_page = nullptr; return; }
  // Nor over a scene's description: "Next" fell on "Two Shadows close in from behind" (2026-11-15); it waits for the
  // narrator as it waits for the voice.
  if (!narrating() && (next || reading_done)) {
    if (next) speech::speak(strings::kNext.c_str(), speech::Follow);
    else voice::play_end_sound();
    g_wait_page = nullptr;
  }
}

void tick() {
  if (screens::loading()) g_last_page.clear();
  pad_press_tick();
  pending_tick();
  UObject* m = manager();
  if (!m) return;
  g_ffwd = world::scene_fast();
  auto* procs = field<TArray<UObject*>>(m, "ProcList");
  if (!procs) return;
  static const int battle = watch::want("BtlCoreComponent");
  Tick tk;
  tk.in_battle = watch::get(battle) != nullptr;
  Current& cur = tk.cur;
  std::map<WeakObj::Key, Seen> next;
  for (int i = 0; i < procs->num; ++i) {
    UObject* proc = procs->data[i];
    if (!is_live(proc)) continue;
    UObject* item = get<UObject*>(proc, "pMsgItem");
    UObject* sel = get<UObject*>(proc, "pSelItem");
    WeakObj::Key key = WeakObj::of(proc).key();
    auto seen = g_seen.find(key);
    Seen s = seen != g_seen.end() ? seen->second : Seen{};
    g_hush = false;
    void* previous_page = s.page;
    bool has_text = item && is_live(item) && read_window(tk, s, item, sel);
    if (!has_text || previous_page != s.page) s.choice_prompt = {};
    if (has_text && sel && is_live(sel) && get<UObject*>(sel, "mpSelProcWindow"))
      s.choice_prompt = WeakObj::of(get<UObject*>(item, "mpMsgProcWindow"));
    // The window closed (its proc's state +0x30 at 7 closing / 8 closed, or no item): what it said is forgotten. A
    // fresh page with no text yet (state 1, a frame or two) keeps it.
    int proc_state = 0;
    guarded([&] { proc_state = *(int32_t*)((uint8_t*)proc + 0x30); });
    if (!has_text && s.page && (!item || !is_live(item) || proc_state >= 7)) {
      s.page = nullptr; s.spoken.clear(); s.said.clear(); s.tut_page = -1; s.tut_picture.clear(); s.tutorial_line.clear();
    }
    read_choices(tk, s, sel);
    next[key] = s;
  }
  for (auto& [proc, old] : g_seen) if (old.sel_obj.index >= 0 && !next.count(proc)) remember("Choice", old.chosen);
  // The page left the screen before a voice began: the next voice (the party's chatter, which replaces no pending page) is
  // not its own.
  if (!tk.pending_showing) g_pending.active = false;
  g_seen.swap(next);
  // The notice or conversation is over (no window, no window to follow): its last line, speaker run and titles end.
  bool session = cur.open || session_open();
  // In a conversation: a window shows, another is coming (the message session), or a story scene plays (fast-forward
  // turned on and off between its pages went unsaid, 2026-10-29).
  bool talking = session || world::scene_playing();
  if (!session) { g_last_key.clear(); g_last_who.clear(); }
  if (!talking) g_last_speaker.clear();
  // Auto (Shift, or X / Square): the game turns pages by itself once a voice ends. The flag is native, UMsgManager
  // +0x34 (0 off, 1 on; found 2026-10-29 by copying every object after each press).
  uint32_t autov = 0;
  guarded([&] { autov = *(uint32_t*)((uint8_t*)m + 0x34); });
  g_auto_on = autov != 0;
  // A press outside a conversation (Shift dashes in the field) is not one for Auto.
  if (!talking) g_auto_key = false;
  bool auto_key = g_auto_key;
  if (announce_toggle(g_auto_said, autov, talking, strings::kAutoOn, strings::kAutoOff,
                      [auto_key](uint32_t was, uint32_t now) {
                        return std::format("auto {} -> {}{}", was, now, auto_key ? "" : " (the game's)");
                      }, auto_key))
    g_auto_key = false;
  // Fast-forward said the same way; when it ends, the page it left showing is read.
  if (announce_toggle(g_ffwd_said, g_ffwd ? 1 : 0, talking, strings::kFastForwardOn, strings::kFastForwardOff,
                      [](uint32_t, uint32_t now) { return std::string(now ? "fast-forward on" : "fast-forward off"); },
                      !g_ffwd_ours)) {
    if (!g_ffwd && !g_ffwd_line.empty() && cur.open && cur.text == g_ffwd_text) speech::speak(g_ffwd_line, speech::Callout);
    if (!g_ffwd) g_ffwd_line.clear();
  }
  g_sel = WeakObj::of(tk.sel_now);
  end_cue_tick(tk, autov);
  if (g_voiced_page && !g_voiced_done && !voice::playing()) g_voiced_done = true;
  cur.voice_done = tk.cur_page && tk.cur_page == g_voiced_page && g_voiced_done;
  std::lock_guard lk(g_mu);
  g_current = cur;
}

Current current() { std::lock_guard lk(g_mu); return g_current; }

// Between two windows of one notice or conversation. A window's UMsgProcItem (ProcList) runs its state +0x30 through
// 1 (showing) .. 7 (closing) to 8 (closed, pMsgItem gone) with flag 0x8 in +0x2C; from there it starts the next window
// (state 1, a frame later) or leaves the list. Script-owned procs with no window sit at state 0 (a shop's, the field's
// passers-by), and a menu's prompt proc stays at 8 without the flag once its choice is made (the camp's "Return to the
// title screen?"). Measured 2026-11-03: the 6/8 evening event, leaving a shop, the camp's System prompts.
static bool between_windows(UObject* p) {
  return is_live(p) && *(int32_t*)((uint8_t*)p + 0x30) == 8 && (*(uint32_t*)((uint8_t*)p + 0x2C) & 0x8);
}
static TArray<UObject*>* proc_list() {
  UObject* m = manager();
  return m ? field<TArray<UObject*>>(m, "ProcList") : nullptr;
}
bool session_open() {
  auto* procs = proc_list();
  if (!procs) return false;
  for (int i = 0; i < procs->num; ++i) if (between_windows(procs->data[i])) return true;
  return false;
}
// A proc already between windows when a window opens is another session's: a story line before a battle leaves its proc
// there for the whole fight (seen 2026-11-06: the victory page under a level-up's notice waited for a key).
static std::vector<ue::WeakObj> g_other_sessions;
void window_opened() {
  g_other_sessions.clear();
  auto* procs = proc_list();
  for (int i = 0; procs && i < procs->num; ++i)
    if (between_windows(procs->data[i])) g_other_sessions.push_back(ue::WeakObj::of(procs->data[i]));
}
bool window_session_open() {
  auto* procs = proc_list();
  for (int i = 0; procs && i < procs->num; ++i) {
    UObject* p = procs->data[i];
    if (between_windows(p) && std::find(g_other_sessions.begin(), g_other_sessions.end(), ue::WeakObj::of(p)) == g_other_sessions.end()) return true;
  }
  return false;
}
ue::UObject* sel_item() { return g_sel.resolve(); }
std::string with_who_asked(const std::string& line, const std::string& game_text) {
  int major = core::bar_customer_asked(game_text);
  if (!major) return line;
  std::string who = poi::npc_named(major, 700);
  return who.empty() ? line : line + " " + std::vformat(strings::kBarCustomerIs.c_str(), std::make_format_args(who));
}

void repeat() {
  Current c = current();
  if (!c.open) { speech::speak(strings::kNoMessage.c_str(), speech::Player); return; }
  std::string line = c.tutorial_line.empty() ? with_who_asked(spoken_line(c.speaker, c.text), c.text) : c.tutorial_line;
  if (c.choice >= 0 && c.choice < (int)c.choices.size()) line += ". " + choice_line(c.choices, c.choice);
  speech::speak(line, speech::Player);
}
std::string status() { return std::format("msg: bmd2str={} gmalloc={} free_slot={} pages_spoken={} speaking={} wait_page={}", renderer(), (void*)g_gmalloc, g_free_slot, g_pages_spoken, speech::speaking(), g_wait_page); }

static std::string raw_dump() {
  std::string out = status() + "\n";
  UObject* m = manager();
  if (!m) return out + "no MsgManager\n";
  auto* procs = field<TArray<UObject*>>(m, "ProcList");
  out += std::format("ProcList {}\n", procs ? procs->num : -1);
  for (int i = 0; procs && i < procs->num; ++i) {
    UObject* proc = procs->data[i];
    UObject* item = get<UObject*>(proc, "pMsgItem");
    UObject* sel = get<UObject*>(proc, "pSelItem");
    out += std::format(" proc #{} item={} sel={}\n", index_of(proc), full_name(item), full_name(sel));
    if (item) {
      void* page = *(void**)((uint8_t*)item + 0x28);
      void* spk = *(void**)((uint8_t*)item + 0x30);
      UObject* win = get<UObject*>(item, "mpMsgProcWindow");
      uint32_t pflags = 0;
      if (page) guarded([&] { pflags = *(uint32_t*)((uint8_t*)page + 0x40); });
      out += std::format("  window={} status={}\n  page={} flags={:#x} '{}'\n  speaker={} '{}'\n", full_name(win), win ? *((uint8_t*)win + 0x88) : -1, page, pflags, page_string(page), spk, page_string(spk));
    }
    if (sel) {
      out += std::format("  sel index={} count={}\n", *(uint32_t*)((uint8_t*)sel + 0x40), *(uint32_t*)((uint8_t*)sel + 0x48));
      auto ch = choices_of(sel);
      for (size_t c = 0; c < ch.size(); ++c) out += std::format("   [{}] {}\n", c, ch[c]);
    }
  }
  return out;
}

// The record lives in this DLL, so a hot reload (a new copy loaded into the same game) began it empty and the game's
// log read "from before this session" for every entry (2026-11-14). The unload writes it to a file named for the game's
// process; the next load in that process reads it back and deletes it. A new game finds no file of its own.
static std::wstring history_file() {
  wchar_t tmp[MAX_PATH];
  DWORD n = GetTempPathW(MAX_PATH, tmp);
  return std::wstring(tmp, n) + L"arcana_log_" + std::to_wstring(GetCurrentProcessId()) + L".bin";
}
void save_history() {
  std::string out = std::format("{:x}\n{}\n", (uintptr_t)g_voiced_page, g_voiced_done ? 1 : 0);
  for (auto& l : g_history) { out += l; out += '\0'; }
  HANDLE f = CreateFileW(history_file().c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, nullptr);
  if (f == INVALID_HANDLE_VALUE) return;
  DWORD w = 0;
  WriteFile(f, out.data(), (DWORD)out.size(), &w, nullptr);
  CloseHandle(f);
  log::writef("msg: {} log records kept for the next load", g_history.size());
}
static void load_history() {
  std::wstring path = history_file();
  HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);
  if (f == INVALID_HANDLE_VALUE) return;
  std::string in;
  LARGE_INTEGER size{};
  if (GetFileSizeEx(f, &size) && size.QuadPart > 0 && size.QuadPart < (16 << 20)) {
    in.resize((size_t)size.QuadPart);
    DWORD r = 0;
    if (!ReadFile(f, in.data(), (DWORD)in.size(), &r, nullptr)) r = 0;
    in.resize(r);
  }
  CloseHandle(f);
  DeleteFileW(path.c_str());
  size_t a = in.find('\n'), b = a == std::string::npos ? a : in.find('\n', a + 1);
  if (b == std::string::npos) return;
  g_carried_page = (void*)std::strtoull(in.substr(0, a).c_str(), nullptr, 16);
  g_carried_done = in.substr(a + 1, b - a - 1) == "1";
  g_history.clear();
  for (size_t i = b + 1; i < in.size();) {
    size_t e = in.find('\0', i);
    if (e == std::string::npos) break;
    g_history.push_back(in.substr(i, e - i));
    i = e + 1;
  }
  log::writef("msg: {} log records carried over from the last load", g_history.size());
}

bool install() {
  load_history();
  uintptr_t b = scan::exe_base();
  uintptr_t a = scan::find_unique("4C 8B DC 55 57 41 54 49 8D AB ?? ?? ?? ?? 48 81 EC C0 01 00 00 48 8B 05 ?? ?? ?? ?? 48 33 C4 48 89 85 ?? ?? ?? ?? 45 33 E4 48 89 54 24 ??");
  set_renderer((void*)a);
  uintptr_t gm = scan::find("48 8B 0D ?? ?? ?? ?? 48 85 C9 75 ?? E8 ?? ?? ?? ?? 48 8B 0D ?? ?? ?? ?? 48 8B 01 48 8B D3 FF 50 ?? 48 83 C4 20");
  if (gm) { g_gmalloc = (void**)scan::rip(gm + 3); g_free_slot = *(uint8_t*)(gm + 32) / 8; }
  log::writef("msg: BmdPageToFString={:#x} GMalloc={:#x} free slot {}", a ? a - b : 0, gm ? (uintptr_t)g_gmalloc - b : 0, g_free_slot);
  install_pages(a != 0);
  dev::route("/msg", [](const dev::Request&, int&) {
    return dev::on_game([] { return raw_dump(); });
  }, "message windows: proc items, pages, speakers, choices");
  dev::route("/msg/auto", [](const dev::Request& r, int&) {
    // ?on=0|1 sets the game's Auto (UMsgManager +0x34), as Shift does: Shift needs the game focused
    const uint32_t on = dev::arg_int(r, "on", 1) ? 1 : 0;
    return dev::on_game([on] {
      UObject* m = manager();
      if (!m) return std::string("no message manager\n");
      guarded([&] { *(uint32_t*)((uint8_t*)m + 0x34) = on; });
      return std::format("auto {}\n", on);
    });
  }, "?on=0|1 the game's Auto");
  dev::route("/msg/tokens", [](const dev::Request& r, int&) {
    // /msg/tokens?page=0x.. the lines of a page (page+0x28 -> +0x48 first line; line +0x40 next line, +0x28 first
    // token; token: inline UTF-8 text at +0, next token at +0x28) with each token's first 0x60 bytes
    uintptr_t page = (uintptr_t)dev::arg_int(r, "page", 0);
    auto out = std::make_shared<std::string>("timeout\n");
    hooks::run_on_game_thread([out, page] {
      std::string s = dump_tokens(page);
      *out = s.empty() ? "nothing\n" : s;
    });
    return *out;
  }, "?page=0x.. dump a page's line and token records");
  dev::route("/msg/history", [](const dev::Request&, int&) {
    return dev::on_game([] {
      std::string s;
      for (auto& l : g_history) { s += l; s += '\n'; }
      return s.empty() ? std::string("nothing\n") : s;
    });
  }, "the mod's message log (spoken and hushed pages, choices)");
  return a != 0;
}
}  // namespace p3a::msg
