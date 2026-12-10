// The field's item-get notice ("GOT <item> x10", OK to close), drawn by AUIMiscGetItemDraw. Its list of what was
// got is native (FUN_14148db00 draws it, 2026-11-02): +0x2F8 the entries (12 bytes each: +0 the item id as a u16,
// +4 the count, +8 set for money, drawn as a yen amount), +0x300 how many. The item's name is drawn from the id
// (FUN_1411f3980), the count as sprite digits; the mod reads both from the list. Its state +0x294 (the UI actors' task
// state) is 3 while it is up and takes OK, 4 as it closes, 5 once closed (2026-11-03, Yukari's Strap from her rank MAX
// event).
#include "screens/screen.h"
#include "screens/util.h"
#include "screens/next_cue.h"
#include "core/strings.h"
#include "items.h"
#include "log.h"
#include "seh.h"
#include "speech.h"
#include "stats.h"
#include <format>

namespace p3a::screens {
using namespace ue;

class GetItemScreen : public Screen {
  Finder draw_{"UIMiscGetItemDraw"};
  std::string line_;   // the notice up now, as read last
  std::string said_;   // the notice spoken last while this screen was current
  NextCue next_{"get_item"};   // its OK: the cue once the notice takes it (it slides in first)
  // "Got Velvet Outfit times 10, 500 yen", or "" when the list is empty.
  std::string read() {
    uint8_t* d = (uint8_t*)draw_.get();
    if (!d || *(int32_t*)(d + 0x294) != 3) return {};   // 3 up; 4 closing, 5 closed (the list is emptied then)
    std::string s;
    guarded([&] {
      uint8_t* e = *(uint8_t**)(d + 0x2F8);
      int n = *(int32_t*)(d + 0x300);
      if (!e || n <= 0 || n > 32) return;
      for (int i = 0; i < n; ++i, e += 12) {
        int id = *(uint16_t*)e, count = *(int32_t*)(e + 4);
        std::string what;
        // The notice says its yen: the wallet's gain is then not said again (a request's reward is paid without
        // ADD_GET_ITEM_LIST_MONEY, the path stats.cpp hears; "Got 30000 yen" came twice, 2026-11-24).
        if (e[8]) { what = strings::count(count, strings::kYen); stats::money_told(count); }
        else {
          what = items::name_of(id);
          if (what.empty()) what = std::format("{} {}", strings::kItemNumber, id);
          else what = items::labelled(id, what);
          if (count > 1) what = strings::fmt(strings::kCountFmt, what, count);
        }
        s += (s.empty() ? std::string() : std::string(", ")) + what;
      }
    });
    return s.empty() ? s : strings::fmt(strings::kGotFmt, s);
  }
 public:
  const char* id() const override { return "get_item"; }
  // A notice drawn over whatever menu gave it (a request's reward over Elizabeth's list, which stays active under it):
  // over every menu, under the save list, choices, the log and system dialogs.
  int priority() const override { return 29; }
  bool active() override {
    std::string l = read();
    if (l.empty()) return false;
    if (l != line_) {
      if (!line_.empty()) log::writef("get_item: {}", l);
      line_ = l;
    }
    return true;
  }
  void enter() override {
    screens::set_keys(strings::kGetItemClose);
    if (screens::returning() && line_ == said_) return;   // back from a window over it: said already
    said_ = line_;
    speech::speak(line_, speech::Game);
    next_.arm();
  }
  void leave() override { if (!active()) next_.disarm(); }
  // The next notice while this one is up: queued after it. An item added to the notice up now (ADD_GET_ITEM_LIST
  // while it is open appends to its list) is said alone: "Got BauerBar", not the whole list again.
  void tick() override {
    next_.tick(true);
    if (line_ == said_) return;
    std::string added = line_;
    if (!said_.empty() && line_.size() > said_.size() + 2 && line_.starts_with(said_ + ", "))
      added = std::string(strings::kGot) + " " + line_.substr(said_.size() + 2);
    said_ = line_;
    speech::speak(added, speech::Follow);
  }
  std::string describe() override { return std::format("{}. {}", line_, strings::kGetItemClose()); }
};

std::unique_ptr<Screen> make_get_item() { return std::make_unique<GetItemScreen>(); }
}  // namespace p3a::screens
