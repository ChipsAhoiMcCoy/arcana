// The Social Link poem and rank card (then the arcana card "Rank 1"): sprites
// only. BP_UICmmRankUp_C exists only while they are up (destroyed on OK, measured 2026-10-27). It opens inside the
// conversation, over its message window, so it runs over messages (it went unread under the window, 2026-10-29).
// Native fields (rirurin's p3rpc.slplus RankUpHooks): UICmmRankUpDraw +0x2B8 rank shown (10 = MAX), +0xB30 its
// UIRankUpDraw manager, whose rank-up message handler (exe+0x138cf00) stores the link number at +0x2A0 and a mode at
// +0x2A4, and whose state is +0x294. The link number is the arcana for the game's own links.
// Its AnimManager (BP_UICmmRankUPAnim_C) plays the parts (traced 2026-10-31, Kazushi rank 2 and Yuko rank 1): a new
// link opens with the poem (CardInAnime, ~5 s, then its voice), and the rank card turns in with RankUpInAnime ~10 s
// later; a plain rank up plays RankUpInAnime at once, 70 ms after the screen opens. Each part is spoken when its own
// timeline starts, so a plain rank up (no poem) gets what happened and the card in one line.
// The poem is BP_UIPoetryDraw (UIRankUpDraw.PoetryActor -> AUIPoetryActor.pUIPoetryDraw; ArcanaID, ModeID,
// UIPoetryIsRankMaxPoetry): lines drawn as pictures (DT UIPoetryDataAsset rows 0-4 a new link, 5-11 rank MAX, the
// arcana's name a picture in the gap). The reader follows the game's narration in the text language.
// A game over's poem is the same screen: the script's EVT_GAMEOVER_POEM sends the rank-up message with link 1 and
// mode 5, and the AnimManager's GameOverAllAnime brings four lines in as pictures (rows 12-15), unvoiced, for some
// 10 s before the list of what to do. Their text is dialog 0 of the event's message file, read out as it starts.
#include "screens/screen.h"
#include "screens/util.h"
#include "screens/next_cue.h"
#include "bmdfile.h"
#include "dat.h"
#include "core/link_poem.h"
#include "core/strings.h"
#include "hooks.h"
#include "input.h"
#include "log.h"
#include "menuspeed.h"
#include "msg.h"
#include "seh.h"
#include "social.h"
#include "speech.h"
#include "ue/scan.h"
#include "world.h"
#include <windows.h>
#include <xinput.h>
#include <format>

namespace p3a::screens {
using namespace ue;

namespace {
// AUIPoetryDraw::Update (exe+0x1510480) sets a done byte (+0x89B..0x8A0) when a voice ends.
// The game's own confirm (exe+0x1516F10) sets the same byte OUTSIDE Update and positions
// the next passage. Hold only natural completions, so a delivered press advances exactly
// once with the game's own keyboard, pad, animation and voice handling. No hold on the
// final passage: the game itself waits there before the rank card.
void (*update_poem)(uint8_t*, float) = nullptr;
void (*confirm_poem)(uint8_t*) = nullptr;
WeakObj reading;
int ended = -1;
void poem_update(uint8_t* d, float dt) {
  if (d[0x710] != 4 || d != reinterpret_cast<uint8_t*>(reading.resolve()) || msg::auto_on()) {
    update_poem(d, dt);
    return;
  }
  auto poem = core::LinkPoem::for_mode(*reinterpret_cast<int*>(d + 0x2C4));
  auto* done = d + 0x89B;
  int page = poem.page(done);
  // MAX's second and third voices share a clock. The third starts on that clock
  // even without the second's done flag. Keep it on the second until confirm.
  auto& clock = *reinterpret_cast<float*>(d + 0x820);
  float before = clock;
  bool second = page == 3 && before >= *reinterpret_cast<float*>(d + 0x828) / 30.f;
  update_poem(d, dt);
  if (d[0x5E0] || d[0x710] != 4 || page < 0 || page == poem.last) return;   // fast-forward or finished
  if (second) clock = before;
  if (done[page]) {
    ended = page;
    done[page] = 0;
  }
}
// The manager checks +0x2BA immediately after its confirm handler. On an early
// press the last voice is skipped, but Update normally publishes that flag a
// frame later. Let the game finish that transition on this press, without
// advancing the animation or sending another key to the card.
void poem_confirm(uint8_t* d) {
  confirm_poem(d);
  if (d[0x710] != 4 || d[0x5E0] || d != reinterpret_cast<uint8_t*>(reading.resolve())) return;
  auto poem = core::LinkPoem::for_mode(*reinterpret_cast<int*>(d + 0x2C4));
  if (poem.last >= 0 && d[0x89B + poem.last]) update_poem(d, 0.f);
}
}  // namespace

class RankUpScreen : public Screen {
  Finder draw_{"UICmmRankUpDraw"};
  int rank_ = -1, arcana_ = 0, mode_ = -1;
  std::string line_;   // the game over poem as spoken
  social::Card card_;
  WeakObj spoken_;   // the card last read out: a message window closing re-enters it (a later card can reuse its address)
  bool what_said_ = false, card_said_ = false;
  // Its OK (next_cue.h), from the manager's state (byte +0x2B0, set by exe+0x138bec0; its handler exe+0x13a04e0):
  // 3 the poem (a cue for each passage); 4 the card turning in (no OK); 5 the card waiting for
  // OK; 7-9 a broken link's card (mode 3), waiting in 9.
  NextCue next_{"rank_up"};
  int state_ = -1;
  int state() {
    UObject* m = manager();
    int st = -1;
    if (m) guarded([&] { st = *((uint8_t*)m + 0x2B0); });
    return st;
  }
  int page_ = -1;
  std::string passage_;
  bool poem_waits() {
    UObject* m = manager();
    UObject* a = m ? get<UObject*>(m, "PoetryActor") : nullptr;
    UObject* d = a && is_live(a) ? get<UObject*>(a, "pUIPoetryDraw") : nullptr;
    if (!d || !is_live(d)) return false;
    auto* p = reinterpret_cast<uint8_t*>(d);
    // The manager marks the draw outgoing in the very press that accepted the
    // poem. +0x2BA stays set through the fade, even when that press skipped the last voice.
    if (p[0x2B9]) {
      next_.disarm();
      return false;
    }
    bool waits = p[0x2BA] != 0;
    auto poem = core::LinkPoem::for_mode(mode_);
    if (poem.first < 0 || arcana_ < 1 || arcana_ > 22 || world::scene_fast() || p[0x5E0]) {
      reading = {};
      return waits;
    }
    if (reading.resolve() != d) {
      reading = WeakObj::of(d);
      ended = -1;
    }
    if (p[0x710] != 4 && !waits) return false;
    int page = poem.page(p + 0x89B);
    if (page != page_) {
      page_ = page;
      passage_ = core::LinkPoem::text(page, arcana_);
      log::writef("rank_up: poem page {} of {}", page - poem.first + 1, poem.last - poem.first + 1);
      msg::remember_line(passage_);
      speech::speak(passage_, speech::Game, speech::Protected);
      next_.arm();
    }
    return waits || (!msg::auto_on() && ended == page);
  }

  // Reads the card's rank and link (every read tells the social module the card is up).
  void read() {
    UObject* d = draw_.get();
    if (!d) return;
    int rank = 0, arcana = 0, mode = -1, state = -1;
    guarded([&] {
      rank = *(int32_t*)((uint8_t*)d + 0x2B8);
      UObject* m = manager();
      if (m) {
        arcana = *(int32_t*)((uint8_t*)m + 0x2A0);
        mode = *(int32_t*)((uint8_t*)m + 0x2A4);
        state = *(int32_t*)((uint8_t*)m + 0x294);
      }
    });
    mode_ = mode;
    if (mode == 5) return;   // the game over poem: no card
    if (rank < 0 || rank > 10) rank = 0;
    // The card's rank is set late (0 while the poem shows): the rank-up message's mode says what it will be for a new
    // link (0, CMM_RANKUP mode 0) and rank MAX (2); 1 is a plain rank up.
    if (rank == 0) rank = mode == 0 ? 1 : mode == 2 ? 10 : 0;
    // A MAX card shows the old rank first (Hierophant's read "rank 9" as it was said, 2026-11-24): mode 2 is MAX.
    if (mode == 2) rank = 10;
    card_ = social::card(arcana, rank, mode);
    if (rank == rank_ && arcana == arcana_) return;
    log::writef("rank_up: rank {} link {} mode {} state {}", rank, arcana, mode, state);
    rank_ = rank; arcana_ = arcana;
  }
  // The game over poem: "Game Over" and the poem's four lines from the event's own message file (dialogs 1 and 0),
  // which the game shows as pictures, one line after another, before its list of what to do. Episode Aigis's game over
  // is event 500 010 with a poem of its own (its dialog 1 is empty: "Game Over" is the mod's).
  static std::string game_over() {
    auto f = bmdfile::load(dat::astrea() ? "BMD_Scr_Event_Extr_500_010_C" : "BMD_Scr_Event_Extr_300_010_C");
    auto dialog = [&](size_t i) {
      std::string out;
      if (!f || !f->ok || i >= f->dialogs.size() || f->dialogs[i].kind != 0) return out;
      for (auto& p : f->dialogs[i].pages) {
        std::string t = bmdfile::text(p);
        // The poem's pages have no end of their own: each runs on through the ones after it.
        if (!t.empty() && !out.ends_with(t)) out += (out.empty() ? "" : " ") + t;
      }
      return out;
    };
    std::string head = dialog(1), poem = dialog(0);
    if (head.empty()) head = strings::kGameOver;
    if (head.back() != '.') head += '.';
    return poem.empty() ? head : head + " " + poem;
  }
  // The poem's actor (AUIRankUpDraw.UIGameOverPoem). Its state (+0x4F4; its tick from exe+0x1506e60): 3 a wait
  // (+0x500 counts up to the AnimManager's +0x2D4; no input), 4 the lines, one after another (AnimManager +0x37C: the
  // line coming in, 4 = all in), 5 a hold (+0x504 up to +0x2D8; no input), 6 the fade, 7 done. In state 4 confirm or
  // cancel only finishes the line coming in; the skip button (Tab, the Menu button) pauses it (+0x4FC = 1), and
  // pressed again while paused it goes straight to the fade (confirm or cancel resumes instead).
  UObject* poem_actor() {
    UObject* m = manager();
    UObject* p = m ? get<UObject*>(m, "UIGameOverPoem") : nullptr;
    return p && is_live(p) ? p : nullptr;
  }
  // The player's confirm or cancel ends the poem (the user's call, 2026-11-25: one press gets past it; it is read out
  // whole as it starts). A press during the wait ends the wait (its timer +0x500 set past the AnimManager's +0x2D4, so
  // the game starts the lines itself on its next frame). Then the mod presses the skip button once: the game pauses
  // the lines and plays its pause sound (0x19). A second press would play that sound again before the fade (the
  // user's report, 2026-11-30: the sound twice on one confirm), so from the pause the mod moves the actor to the hold
  // with its timer (+0x504) past the AnimManager's +0x2D8: the game's own hold code starts the fade on its next frame,
  // the short one a skip gets (5 frames, +0x4FC still set), with no sound. A pause the player made themself is said,
  // as an event's skip prompt is.
  uint32_t presses_ = 0;
  bool skipping_ = false, was_paused_ = false;
  int press_step_ = -1, press_frames_ = 0;
  void skip_tick() {
    uint32_t n = msg::press_count();
    bool pressed = n != presses_;
    presses_ = n;
    UObject* p = poem_actor();
    UObject* anim = p ? get<UObject*>(p, "AnimManager") : nullptr;
    int state = p ? *(int32_t*)((uint8_t*)p + 0x4F4) : 0;
    int line = anim && is_live(anim) ? *(int32_t*)((uint8_t*)anim + 0x37C) : -1;
    bool paused = p && *((uint8_t*)p + 0x4FC) != 0;
    if (state != 3 && state != 4) skipping_ = false;
    else if (pressed && !skipping_) {
      skipping_ = true;
      msg::fast_forward_ours(true);   // until the poem's screen closes
      menuspeed::game_over_skipped();  // the fade and the list's opening at the menu speed
      press_step_ = -1;
      log::writef("rank_up: the poem skipped (state {}, line {})", state, line);
    }
    if (paused != was_paused_ && !skipping_)
      speech::speak(paused ? strings::kSkipPrompt() : strings::kSkipResumed.c_str(), speech::Player);
    was_paused_ = paused;
    if (!skipping_) return;
    auto* a = (uint8_t*)p;
    if (state == 3) { *(float*)(a + 0x500) = 1e9f; return; }   // the wait over: the lines start
    if (state != 4 || line < 0 || line > 3) return;
    if (paused) {
      *(float*)(a + 0x504) = 1e9f;
      *(int32_t*)(a + 0x4F4) = 5;
      log::writef("rank_up: the poem paused, on to its fade");
      return;
    }
    if (input::injected_held() || input::busy()) { press_frames_ = 0; return; }
    ++press_frames_;
    // Pressed again only when the game ran two frames on a delivered press without pausing.
    if (press_step_ != 0 || press_frames_ > 2) {
      press_step_ = 0;
      press_frames_ = 0;
      if (input::pad_in_use()) input::press(XINPUT_GAMEPAD_START, 60, 40);
      else input::inject_key(VK_TAB);
    }
  }
  UObject* manager() {
    UObject* d = draw_.get();
    UObject* m = d ? *(UObject**)((uint8_t*)d + 0xB30) : nullptr;
    return m && is_live(m) ? m : nullptr;
  }
  UObject* timeline(const char* name) {
    UObject* d = draw_.get();
    UObject* anim = d ? get<UObject*>(d, "AnimManager") : nullptr;
    UObject* tl = anim && is_live(anim) ? get<UObject*>(anim, name) : nullptr;
    return tl && is_live(tl) ? tl : nullptr;
  }
  static bool started(UObject* tl) { return tl && (call_ret<bool>(tl, "IsPlaying") || call_ret<float>(tl, "GetPlaybackPosition") > 0.0f); }
  static bool finished(UObject* tl) { return tl && !call_ret<bool>(tl, "IsPlaying") && call_ret<float>(tl, "GetPlaybackPosition") > 0.0f; }
  // The rank card's timeline once it has begun to turn in (CardInAnime and Start Reverse InAnime are the poem's).
  UObject* card_timeline() {
    for (const char* t : {"RankUpInAnime", "Reverse Rank In Anime", "RecoveryAnime"})
      if (UObject* tl = timeline(t); started(tl)) return tl;
    return nullptr;
  }
  void speak_card() {
    card_said_ = true;
    // No poem before it (a plain rank up goes straight to the card): what happened leads.
    speech::speak(what_said_ ? card_.line : std::format("{}: {}", card_.what, card_.line), speech::Game);
    what_said_ = true;
  }
 public:
  const char* id() const override { return "rank_up"; }
  int priority() const override { return 20; }
  bool over_messages() const override { return true; }
  bool active() override { return known_build() && draw_.get() != nullptr; }
  void enter() override {
    WeakObj d = WeakObj::of(draw_.get());
    // Back over the same draw (a message window closed over it): the Game Over poem's keys are still its own.
    screens::set_keys(d == spoken_ && mode_ == 5 ? strings::kGameOverKeys : strings::kSpaceContinues);
    if (d == spoken_) return;
    spoken_ = d;
    rank_ = -1; arcana_ = 0; state_ = -1;
    page_ = ended = -1;
    passage_.clear();
    what_said_ = card_said_ = false;
    skipping_ = was_paused_ = false;
    presses_ = msg::press_count();
    read();
    next_.arm();
  }
  void leave() override {
    reading = {};
    msg::fast_forward_ours(false);
    if (!active()) next_.disarm();
  }
  void tick() override {
    int was = rank_;
    read();
    if (mode_ == 5) {
      if (!what_said_) {
        what_said_ = true;
        log::writef("rank_up: the game over poem");
        speech::speak(line_ = game_over(), speech::Game);
        screens::set_keys(strings::kGameOverKeys);
      }
      skip_tick();
      next_.disarm();   // the game over poem: its list of what to do follows, read on its own
      return;
    }
    UObject* card = card_timeline();
    // The poem: when its own timeline starts and the card has not (a new link, rank MAX).
    if (!what_said_ && !card && started(timeline("CardInAnime"))) {
      speech::speak(card_.what, speech::Game);
      what_said_ = true;
    }
    if (!card_said_) {
      // The card is built before its rank is set: it is read once the rank is in, or once it has turned in.
      if (card && (rank_ > 0 || finished(card))) speak_card();
    } else if (was <= 0 && rank_ > 0) {
      speak_card();   // the rank arrived after the card was read
    }
    // The poem's cue given, the card's is due once the poem has gone.
    int st = state();
    if (st != state_) {
      if (state_ == 3) {
        reading = {};
        next_.arm();
      }
      state_ = st;
    }
    bool waits = (st == 3 && poem_waits()) || (card_said_ && (st == 5 || st == 9));
    next_.tick(waits, true);
  }
  std::string describe() override {
    if (mode_ == 5) return line_;
    if (card_said_) return card_.line;
    return passage_.empty() ? card_.what : passage_;
  }
};

std::unique_ptr<Screen> make_rank_up() {
  if (known_build()) {
    update_poem = reinterpret_cast<decltype(update_poem)>(scan::exe_base() + 0x1510480);
    if (hooks::attach((void**)&update_poem, (void*)poem_update, "Social Link poem")) {
      confirm_poem = reinterpret_cast<decltype(confirm_poem)>(scan::exe_base() + 0x1516F10);
      hooks::attach((void**)&confirm_poem, (void*)poem_confirm, "Social Link poem confirm");
    }
  }
  return std::make_unique<RankUpScreen>();
}
}  // namespace p3a::screens
