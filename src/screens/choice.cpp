// A message window's choice list (USelItem, msg.cpp: +0x28 its state, +0x60 its ListCursor) as a bespoke menu over
// the window. The window reads the question and then the focused answer with its position (msg's say_after keeps that
// order around voiced lines), so entering the menu says nothing more (coming back to it says the focused answer); moves and Enter are the menu's, and the game's
// cursor follows. The answers are the ones msg reads (msg::current().choices).
#include "screens/menu.h"
#include "screens/util.h"
#include "core/speech_text.h"
#include "msg.h"
#include <format>

namespace p3a::screens {

class ChoiceScreen : public MenuScreen {
  Mirror& list_ = mirror("choice", [] {
    msg::Current c = msg::current();
    return c.open && c.choice >= 0 && c.choice < (int)c.choices.size() ? c.choice : -1;
  });
 public:
  // The USelItem's ListCursor (+0x60) written, then the cursor sound, as its tick's move does. It takes moves in its
  // states 5 and 6 while the global input lock (exe+0x56ac964) is off. (One subclass's tick plays cue 0x13 instead.)
  ChoiceScreen() {
    list_.ready = [] {
      auto* s = (uint8_t*)msg::sel_item();
      int st = s ? *(int32_t*)(s + 0x28) : 0;
      return (st == 5 || st == 6) && !*(uint8_t*)(scan::exe_base() + 0x56ac964);
    };
    // OK only in state 6: state 5 is the box's opening (its widget's vtable +0x298 not done yet), where the tick
    // (FUN_14125e6f0, FUN_14125ed00) moves the cursor but never reads the decision. An Enter there was lost (Fuuka's
    // "Let's talk", confirmed 0.23 s after the list was read, 2026-11-30): it waits for state 6.
    list_.confirm_ready = [] {
      auto* s = (uint8_t*)msg::sel_item();
      return s && *(int32_t*)(s + 0x28) == 6;
    };
    list_.set = [](int i) {
      ue::UObject* o = msg::sel_item();
      auto* s = (uint8_t*)o;
      if (!s) return false;
      // Two answers side by side (msg::side_by_side): +0x40 is the answer, as the game's Left / Right set it.
      if (msg::side_by_side(o)) *(int32_t*)(s + 0x40) = i;
      else if (!ListCursor(s + 0x60).set(i)) return false;
      cursor_sound();
      return true;
    };
  }
  // The ending's last choice (two answers side by side) opens with no answer picked (+0x40 = -1): Enter does nothing
  // until Left or Right picks one (2026-11-11, `p3.py scenario ending-choice`). The menu's focus is on the first answer
  // from the start, so the game's answer is set to it once the list takes input.
  void on_tick() override {
    ue::UObject* o = msg::sel_item();
    if (!o || !msg::side_by_side(o) || !list_.ready()) return;
    auto* row = (int32_t*)((uint8_t*)o + 0x40);
    if (*row < 0) *row = 0;
  }
  const char* id() const override { return "choice"; }
  int priority() const override { return 35; }   // under the log (40), which opens over it
  bool over_messages() const override { return true; }
  bool active() override { msg::Current c = msg::current(); return c.open && c.choice >= 0 && core::all_filled(c.choices); }
  // Back from a screen over it (other players' answers, the log) nobody reads the list again: the focused answer.
  bool announce_entry() override { return screens::returning(); }
  // F1 over a choice list: the screen is over the message window, so the keys are its own to name (it answered "No
  // keys to tell here", 2026-11-10).
  // A class question's answers name the key that shows other players' answers too.
  void on_enter() override {
    screens::set_keys([] {
      std::string k = strings::kChooseKeys();
      if (net_answer_offered()) k += std::string(" ") + strings::kNetAnswerKey();
      return k;
    });
  }
  // The review key: the question, then the focused answer.
  std::string describe() override {
    msg::Current c = msg::current();
    std::string q = msg::with_who_asked(core::spoken_line(c.speaker, c.text), c.text);
    std::string a = MenuScreen::describe();
    return q.empty() ? a : a.empty() ? q : q + ". " + a;
  }
  void build(ui::GraphBuilder& b) override {
    msg::Current c = msg::current();
    if (!core::all_filled(c.choices)) return;
    // A new list is a new key: its answers, joined.
    std::string key = "choice";
    for (auto& x : c.choices) key += "|" + x;
    list_.key = std::format("choice.{}", std::hash<std::string>{}(key) & 0xFFFFFF);
    b.begin_stop(list_.key);
    for (int i = 0; i < (int)c.choices.size(); ++i) {
      // An answer's own full stop goes ("Nice to meet you." before its position was read as a dot).
      std::string a = core::without_own_stop(c.choices[i]);
      b.add_item(slot(list_.key, i), game_item(list_, i, [a] { return a; }));
    }
    if (c.choice >= 0) b.set_start(slot(list_.key, c.choice));
  }
};

std::unique_ptr<Screen> make_choice() { return std::make_unique<ChoiceScreen>(); }
}  // namespace p3a::screens
