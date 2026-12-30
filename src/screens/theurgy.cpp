// The Theurgy list outside battle as a bespoke menu (menu.h), modelled from the game's own object.
// UITheurgia: +0x34 state (0xF browsing, 0x10 the Personality page, F), +0x150 u16 the Combat Characteristic, +0xD8 mode (1 = opened from a Stats member's
// page, FUN_141351c00; offered once a party member knows a Theurgy, UUICmpStatus +0x58), +0xDD closing, +0xEBC busy;
// the carousel +0x140 (count +0x148), 0xA0 each: +0x84 the skill id, +0x9E new. The cursor +0x114 moves with left /
// right and wraps; the carousel is laid out again only on a move (the `set` runs the game's). Q / E switch the character
// (+0xCC the current one's id; +0x1A8 TArray<short> ids).
#include "screens/menu.h"
#include "screens/util.h"
#include "screens/next_cue.h"
#include "screens/camp_util.h"
#include "seh.h"
#include "log.h"
#include "msg.h"
#include "bmdfile.h"
#include "core/bmd.h"
#include "core/strings.h"
#include "core/text_clean.h"
#include "party.h"
#include "persona.h"
#include "speech.h"
#include <format>

namespace p3a::screens {
using namespace ue;

// F: the character's personality (what fills their Theurgy gauge), BMD_TheurgiaFlavorText dialog = character id.
std::string theurgy_personality(int who) {
  auto f = bmdfile::load("BMD_TheurgiaFlavorText");
  if (!f || !f->ok || who <= 0 || who >= (int)f->dialogs.size() || f->dialogs[who].pages.empty()) return {};
  return core::clean_text(core::bmd::plain(f->dialogs[who].pages[0]));
}

// The unit's own skills (unit +0x29E, u16[10]; none while unit +4 is 2): the one in 901-922 (0x385 + 0x16) is the
// characteristic, as FUN_141526e40 takes it into UITheurgia +0x150 (u16).
int theurgy_characteristic(int who) {
  int out = 0;
  uint8_t* u = party::unit_work(who);
  if (u) guarded([&] {
    if (*(int16_t*)(u + 4) == 2) return;
    for (int i = 0; i < 10; ++i)
      if (int id = *(uint16_t*)(u + 0x29E + i * 2); id >= 0x385 && id < 0x385 + 0x16) out = id;
  });
  return out;
}

std::string characteristic_line(int skill) {
  std::string name = skill > 0 ? persona::skill_name(skill) : std::string();
  if (name.empty()) return {};
  std::string s = std::format("{}: {}.", strings::kCharacteristic, name);
  if (std::string d = persona::skill_help(skill); !d.empty()) s += " " + d;
  return s;
}

// Reward cards are read-only screens. Keep the announced text through the OK state,
// even after the game clears the new flag, without giving the carousel input focus.
class TheurgyCard : public Screen {
  Finder ui_{"UITheurgia"};
  std::string line_;
  void announce(std::string line) {
    line_ = std::move(line);
    msg::remember_review(line_);
    speech::speak(line_, speech::Callout);
  }
 public:
  const char* id() const override { return "theurgy_card"; }
  int priority() const override { return 30; }
  bool active() override { return !line_.empty(); }
  void enter() override { screens::set_keys(strings::kSpaceContinues); }
  std::string describe() override { return line_; }
  // States 2 to 0xD: the "Theurgy obtained" scenes (MASTERY_THEURGIA_DRAW 2-6, GET_THEURGIA_SKILL_DRAW 7-0xD), each
  // card said once. The scene's on-enter (FUN_141530ee0, switch on state - 2): state 7 lays out the Theurgies the
  // character already knows, the cursor on the first; entering 8 pops one id off the queue the script filled
  // (GET_THEURGIA_SKILL_ADD_DRAW_LIST, a TArray<short> at exe+0x56b72c8), appends it with +0x9E new = 1 and moves the
  // cursor to it; 11 clears that flag; another queued id goes round 8-11 again. So a card is the cursor's entry from
  // state 8 on while it is flagged new: state 7 read a Theurgy already known as new (Cadenza before King and I, leaving
  // the Velvet Room, the user's report 2026-12-09). Several cards: Ken's awakening (10/6) and the Velvet Room's.
  int obtained_said_ = 0;
  int scene_state_ = -1;
  NextCue next_{"theurgy"};
  void background() override {
    UObject* o = ui_.get();
    int st = o ? i32(o, 0x34) : 0;
    // Its OK (the user's report, 2026-12-01: no "Next" on Yukari's and Akihiko's cards): the scene waits for the
    // decide button in state 5 (the cards a Social Link event gives: MASTERY_THEURGIA_DRAW, 2-6) or 0xB (a Theurgy the
    // story gives: GET_THEURGIA_SKILL_DRAW, 7-0xD), measured 2026-12-01. The field under it asks for OK the whole
    // time, so the game's state is the sign. The cue is due again each time the scene comes back to a wait.
    bool scene = st >= 2 && st <= 0xD, waits = st == 5 || st == 0xB;
    if (st != scene_state_) {
      log::writef("theurgy: state {} -> {}", scene_state_, st);
      if (scene && (!next_.armed() || waits)) next_.arm();
      scene_state_ = st;
    }
    if (!scene) next_.disarm();
    next_.tick(waits, true);
    if (!scene || st == 7) { line_.clear(); obtained_said_ = 0; return; }
    auto* a = arr<uint8_t>(o, 0x140);
    // States 2-6: the PERSONALITY card a hangout ends on (MASTERY_THEURGIA_DRAW, used by the hangouts alone, after
    // ADD_SPECIAL_SKILL(member, 901-920); Akihiko's hotpot: 907 Buff Boost, measured 2026-11-24): the character
    // (+0xCC), their gauge condition and the characteristic the hangout gave (+0x150, a u16). The carousel holds the
    // member's Theurgies too, so a member who knows one had their card read as a Theurgy obtained (the players'
    // report, 2026-12-03): the state decides, not the carousel. The unit's own skill is the fallback for +0x150.
    if (st <= 6) {
      int who = i32(o, 0xCC), skill = *(uint16_t*)((uint8_t*)o + 0x150);
      if (skill < 0x385 || skill >= 0x385 + 0x16) skill = theurgy_characteristic(who);
      std::string c = characteristic_line(skill);
      if (who <= 0 || c.empty() || -(who * 0x10000 + skill) == obtained_said_) return;
      obtained_said_ = -(who * 0x10000 + skill);
      std::string s = std::format("{}: {}.", strings::kPersonality, party::name(who));
      if (std::string g = theurgy_personality(who); !g.empty()) s += std::format(" {}: {}", strings::kTheurgyGauge, g);
      announce(s + " " + c);
      return;
    }
    if (st < 8 || !a || a->num <= 0) return;
    int pick = i32(o, 0x114);
    if (pick < 0 || pick >= a->num || !a->data[pick * 0xA0 + 0x9E]) return;
    int id = *(uint16_t*)(a->data + pick * 0xA0 + 0x84);
    if (id == obtained_said_) return;
    obtained_said_ = id;
    std::string d = persona::skill_help(id);
    // Queued: the scene's own line is not cut off (nothing of the player's moved; no screen was entered).
    announce(std::format("{}: {}{}", strings::kTheurgyObtained, persona::skill_name(id), d.empty() ? "" : ". " + d));
  }
};

std::unique_ptr<Screen> make_theurgy_card() { return std::make_unique<TheurgyCard>(); }

class TheurgyMenu : public MenuScreen {
  Finder ui_{"UITheurgia"};
  uint8_t* u() { UObject* o = ui_.get(); return o && (i32(o, 0x34) == 0xF || i32(o, 0x34) == 0x10) ? (uint8_t*)o : nullptr; }
  bool personality() { UObject* o = ui_.get(); return o && i32(o, 0x34) == 0x10; }
  int personality_said_ = 0;   // the member whose page was said
  Mirror& list_ = mirror("theurgy", [this] { uint8_t* p = u(); return p ? i32(p, 0x114) : -1; });
  int who() { uint8_t* p = u(); return p ? i32(p, 0xCC) : 0; }
 public:
  // The game's own select-entry handler (FUN_14151b180, an input delegate): the index, the sound, the carousel laid
  // out again, the entry left marked seen. Not on the index already there (it buzzes) nor while closing (+0xDD).
  TheurgyMenu() {
    list_.keep_edges = true;   // the game's row wraps
    list_.ready = [this] { uint8_t* p = u(); return p && i32(p, 0x34) == 0xF && !p[0xDD]; };
    list_.set = [this](int i) {
      uint8_t* p = u();
      auto* a = p ? arr<uint8_t>(p, 0x140) : nullptr;
      if (!a || i32(p, 0x34) != 0xF || p[0xDD] || i < 0 || i >= a->num) return false;
      if (i32(p, 0x114) == i) return true;
      return fn<bool (*)(void*, void*, int)>(0x151b180)(p, nullptr, i);
    };
  }
  const char* id() const override { return "theurgy"; }
  int priority() const override { return 18; }
  bool active() override { uint8_t* p = u(); return p && arr<uint8_t>(p, 0x140); }
  std::string title() override { return strings::kTheurgy.c_str(); }
  void on_enter() override { screens::set_keys([this] { return std::string(personality() ? strings::kCBack() : strings::kTheurgyListKeys()); }); }
  bool holds_keys() override { return !personality(); }
  void on_tick() override {
    if (!personality()) { personality_said_ = 0; return; }
    if (personality_said_ == who()) return;   // said again for another member (Q / E)
    personality_said_ = who();
    if (std::string t = personality_text(); !t.empty()) say(t, speech::Player);
  }
  std::string describe() override {
    return personality() ? personality_text() : MenuScreen::describe();
  }
  std::string personality_text() {
    // The page (F) shows the gauge condition and the member's characteristic (the game's CHARACTERISTIC_NAME / _HELP).
    std::string t = theurgy_personality(who());
    if (!t.empty()) t = std::format("{}: {}", strings::kTheurgyGauge, t);
    if (std::string c = characteristic_line(theurgy_characteristic(who())); !c.empty()) t += (t.empty() ? "" : " ") + c;
    return t;
  }
  void build(ui::GraphBuilder& b) override {
    uint8_t* p = u();
    auto* a = p ? arr<uint8_t>(p, 0x140) : nullptr;
    if (!a) return;
    list_.count = a->num;
    std::string key = std::format("theurgy.{}", who());
    list_.key = key;
    b.begin_stop(key);
    b.push_context(party::name(who()));
    b.start_row(key);
    for (int i = 0; i < a->num; ++i) {
      uint8_t* e = a->data + i * 0xA0;
      int id = *(uint16_t*)(e + 0x84);
      std::string l = persona::skill_name(id);
      if (e[0x9E]) l += std::string(", ") + strings::kMailNew;
      auto v = game_item(list_, i, [l] { return l; });
      describe_with(v, [id] { return persona::skill_help(id); });
      b.add_item(slot(key, i), v);
    }
    b.end_row();
    b.pop_context();
    if (int c = list_.cursor(); c >= 0) b.set_start(slot(key, c));
  }
};

std::unique_ptr<Screen> make_theurgy_menu() { return std::make_unique<TheurgyMenu>(); }
}  // namespace p3a::screens
