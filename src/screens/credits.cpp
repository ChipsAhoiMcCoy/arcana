// The staff rolls. Both draw the names as sprites with their own draw actor (AStaffRollDraw) and say nothing, so each
// is announced and the silence is not taken for a hang.
// - The ending's (AStaffRoll, over a movie; seen at the ending, 2026-11-11: "Credits" as the roll began). Its movie
//   (pStaffRollMovie, a BP_MoviePlayer) takes the movie keys only once the episode was finished before: the roll
//   (FUN_1410b5430) sets the player's +0x2b3 "no input" unless its +0x3ac (BIT 0x4000003f) is on, and the player
//   (FUN_141256c50) reads keys only with +0x2b1 set and +0x2b3 clear. Then Enter pauses it and Tab skips it while
//   paused, like any movie; the movie screen sits under this one, so the pause is said here.
// - The title menu's (ATitleCredit): Z or L1 on the title menu opens it (UTitleStateSelect's tick,
//   FUN_1410a89b0(10, 0x1a) -> FUN_141551290) and locks the menu under it (the select struct's +0x08) until it ends;
//   a player who pressed Z there was left in a silent game that took no keys (2026-11-17). ATitleCredit +0x2ba (u16)
//   is its step: 0 idle, 1 opening, 2..8 rolling, 9 / 10 ending (FUN_1410bd270). Its input (FUN_1410be240): the first
//   press of OK, Back, Tab (the Menu button) or a few others pauses the roll and shows the skip prompt (+0x2b9 set);
//   then OK or Back resumes it and Tab skips (+0x2b8 set: the roll fades out and ends).
// The review key reads what is rolling past: the roll's rows are UStaffRollDataAsset.Data (pStaffRollDataList on
// either actor; up to four name columns a row), and the draw (pStaffRollDraw) keeps the first row not yet rolled off
// at +0x3A730 (it went 5, then 10 ten seconds on, of 750). The whole roll is never read unasked: hundreds of names.
// Not every row is a name: the first ("Start") is drawn in a colour with alpha 0, a column whose command byte is 3
// is a spacer whose text is its count of blank lines (the draw empties it, FUN_14151c480), and one whose command is
// 255 is a layout marker ("1", "2"). Read as names, the roll began "Start, 20, 1, Cast" (2026-12-06).
#include "screens/screen.h"
#include "screens/util.h"
#include "core/strings.h"
#include "seh.h"
#include "speech.h"

namespace p3a::screens {
using namespace ue;

class CreditsScreen : public Screen {
  Finder roll_{"StaffRoll"};
  Finder title_{"TitleCredit"};
  int paused_ = -1;   // the roll's pause, as last said (-1: not said yet)

  UObject* title_roll() {
    UObject* a = title_.get();
    if (!a || is_cdo(a)) return nullptr;
    int step = *(uint16_t*)((uint8_t*)a + 0x2ba);
    return step >= 1 && step <= 9 ? a : nullptr;
  }
  // The ending's roll while it rolls. The actor and its draw outlive the roll (still there at the field afterwards,
  // 2026-12-06, and this screen stayed up over it): +0x3AE is its "finished" flag, which CALL_STAFFROLL waits for
  // (FUN_141535930; set by FUN_1410b60d0 / FUN_1410b5cc0).
  UObject* ending_roll() {
    UObject* r = roll_.get();
    if (!r || is_cdo(r) || !get<UObject*>(r, "pStaffRollDraw")) return nullptr;
    return ue::known_build() && ((uint8_t*)r)[0x3AE] ? nullptr : r;
  }
  // The actor whose roll is up: the ending's or the title's.
  UObject* source() {
    UObject* r = ending_roll();
    return r ? r : title_roll();
  }
  // The ending's movie while it takes the movie keys (the episode or game finished before), else null.
  UObject* ending_movie() {
    UObject* r = ending_roll();
    UObject* m = r && ue::known_build() ? get<UObject*>(r, "pStaffRollMovie") : nullptr;
    if (!m) return nullptr;
    const uint8_t* b = (const uint8_t*)m;
    return b[0x2b1] && !b[0x2b3] ? m : nullptr;
  }
  // A roll the player can pause and skip: the title's, or the ending's once its movie takes keys.
  bool controllable() { return ending_roll() ? ending_movie() != nullptr : title_roll() != nullptr; }
  bool paused() {
    if (ending_roll()) {
      UObject* m = ending_movie();
      UObject* mana = m ? get<UObject*>(m, "Mana") : nullptr;
      return mana && call_ret<bool>(mana, "IsPaused");
    }
    UObject* a = title_roll();
    return a && ((uint8_t*)a)[0x2b9] && !((uint8_t*)a)[0x2b8];
  }
  // Whether the ending's roll takes keys is known once its movie step is done (+0x3A1: the movie spawned, or none to
  // play; FUN_1410b5430) and the movie refuses keys (+0x2B3, set as it spawns) or takes them (+0x2B1, once it plays).
  // The first line waits for it: said at once, it was "Credits" for a roll that then took Enter (2026-12-06).
  bool keys_known() {
    UObject* r = ending_roll();
    if (!r || !ue::known_build()) return true;
    if (!((uint8_t*)r)[0x3A1]) return false;
    UObject* m = get<UObject*>(r, "pStaffRollMovie");
    const uint8_t* b = (const uint8_t*)m;
    return !m || b[0x2b1] || b[0x2b3];
  }
  std::string state_line() {
    if (!controllable()) return strings::kCredits.c_str();
    return paused() ? strings::kCreditsPaused() : strings::kCreditsRolling();
  }

 public:
  const char* id() const override { return "credits"; }
  int priority() const override { return 6; }   // over the movie the ending's plays on, and the title menu
  bool holds_loading() const override { return true; }
  bool active() override { return source() != nullptr; }
  void enter() override {
    paused_ = -1;
    screens::set_keys([this] { return controllable() ? std::string(strings::kCreditsKeys()) : std::string(); });
  }
  void tick() override {
    if (paused_ < 0 && !keys_known()) return;
    int p = controllable() && paused() ? 1 : 0;
    if (paused_ < 0) speech::speak(state_line(), speech::Game);
    else if (p != paused_) speech::speak(p ? strings::kCreditsPaused() : strings::kCreditsResumed, speech::Player);
    paused_ = p;
  }
  std::string describe() override {
    std::string out = state_line();
    UObject* r = source();
    UObject* draw = r ? get<UObject*>(r, "pStaffRollDraw") : nullptr;
    UObject* list = r ? get<UObject*>(r, "pStaffRollDataList") : nullptr;
    if (!draw || !list || !ue::known_build()) return out;
    TableRows rows = table_rows(list);
    struct Column { const char* text; const char* command; const char* color; };
    static const Column kColumns[] = {{"FirstColumnName", "Command", "Ficolor"},
                                      {"SecondColumnName", "SecondCommand", "Scolor"},
                                      {"ThirdColumnName", "ThirdCommand", "Tcolor"},
                                      {"ForthColumnName", "ForthCommand", "Focolor"}};
    guarded([&] {
      int at = *(int32_t*)((uint8_t*)draw + 0x3A730);
      if (!rows || at < 0) return;
      // A screenful from the first row still rolling.
      bool first = true;
      for (int i = at; i < rows.num && i < at + 8; ++i)
        for (const Column& c : kColumns) {
          int off = offset_of(rows.row, c.text), cmd = offset_of(rows.row, c.command), col = offset_of(rows.row, c.color);
          if (off < 0) continue;
          const uint8_t* row = rows.at(i);
          if (cmd >= 0 && (row[cmd] == 3 || row[cmd] == 255)) continue;   // a spacer's count, a layout marker
          if (col >= 0 && row[col + 3] == 0) continue;                       // FColor's alpha: not drawn
          std::string t = to_utf8(*(FString*)(row + off));
          if (!t.empty()) { out += (first ? ". " : ", ") + t; first = false; }
        }
    });
    return out;
  }
};

std::unique_ptr<Screen> make_credits() { return std::make_unique<CreditsScreen>(); }
}  // namespace p3a::screens
