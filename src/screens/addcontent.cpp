// The downloadable content notices (AAddContentDialog, BMD_AddContent_Message: "New DLC has been detected: ...", "Save
// data cannot be loaded without DLC access...", "Installation is still in progress..."), shown on the way into a save.
// Nothing named the class, and the dev game cannot make one appear (it needs DLC the save has not seen), so this does
// not depend on how the dialog draws: while one is up (none exists in play otherwise: seen 2026-11-30) and no message
// window has the text (msg.cpp reads those), the pages the game built from that file are said, each once.
#include "screens/screen.h"
#include "screens/util.h"
#include "bmdfile.h"
#include "core/text_clean.h"
#include "core/walk_check.h"
#include "msg.h"
#include "speech.h"

namespace p3a::screens {
using namespace ue;

class AddContentScreen : public Screen {
  Finder dialog_{"AddContentDialog"};
  std::string said_;
  std::vector<std::string> read() {
    std::vector<std::string> out;
    for (const char* file : {"BMD_AddContent_Message", "BMD_AddContent_AstreaMessage"}) {
      const void* buf = bmdfile::buffer(file);
      if (!buf) continue;
      for (auto& p : msg::pages_of(buf)) {
        std::string t = core::clean_text(p.text);
        if (core::has_words(t)) out.push_back(t);
      }
    }
    return out;
  }
 public:
  const char* id() const override { return "addcontent"; }
  int priority() const override { return 90; }   // a system notice over the title or a load
  // Only with text of its own: a dialog with nothing built yet (made and torn down around a load) takes nothing over.
  bool active() override { return dialog_.get() != nullptr && !msg::current().open && !read().empty(); }
  void enter() override {
    said_.clear();
    screens::set_keys(strings::kGetItemClose);
  }
  void tick() override {
    std::string all;
    for (auto& t : read()) all += (all.empty() ? "" : " ") + t;
    if (all.empty() || all == said_) return;
    std::string fresh = all.starts_with(said_) ? all.substr(said_.size()) : all;
    fresh.erase(0, fresh.find_first_not_of(' '));
    said_ = all;
    speech::speak(fresh, speech::Game);
  }
  std::string describe() override {
    std::string all;
    for (auto& t : read()) all += (all.empty() ? "" : " ") + t;
    return all;
  }
};

// New Game from clear data (AUIDataInheritanceActor, BMD_DataInheritance): its second notice, "Content carried over
// into the new game is as follows ...", shows the list of what carries over as the same message's later pages, all on
// screen at once (seen 2026-11-30: pages 1 to 6 built with page 0, and Enter went on to the save list). The message
// reader says page 0 alone, as it waits for a page to be turned to: the list was never said. While the screen is up
// and that notice shows, the list is said once after it, one item after another.
class DataInheritanceReader : public Screen {
  Finder actor_{"UIDataInheritanceActor"};
  bool said_ = false;
 public:
  const char* id() const override { return "data_inheritance"; }
  bool active() override { return false; }
  void background() override {
    if (!actor_.get()) { said_ = false; return; }
    auto f = bmdfile::load("BMD_DataInheritance");
    if (said_ || !f || !f->ok || f->dialogs.size() < 2 || f->dialogs[1].pages.size() < 2) return;
    auto cur = msg::current();
    std::string head = bmdfile::text(f->dialogs[1].pages[0]);
    if (!cur.open || head.empty() || core::loose(cur.text).find(core::loose(head.substr(0, 40))) != 0) return;
    // The list: every later page's own items ("- Personas - Persona Compendium ..."), as a list.
    std::string list;
    for (size_t i = 1; i < f->dialogs[1].pages.size(); ++i) {
      std::string t = bmdfile::text(f->dialogs[1].pages[i]);
      if (i + 1 < f->dialogs[1].pages.size()) {   // each page's text runs on into the next ones: keep its own part
        std::string next = bmdfile::text(f->dialogs[1].pages[i + 1]);
        if (!next.empty() && t.size() > next.size() && t.compare(t.size() - next.size(), next.size(), next) == 0) t.resize(t.size() - next.size());
      }
      for (size_t p = 0; (p = t.find("- ", p)) != std::string::npos;) {
        size_t e = t.find(" - ", p + 2);
        std::string item = t.substr(p + 2, e == std::string::npos ? std::string::npos : e - p - 2);
        while (!item.empty() && item.back() == ' ') item.pop_back();
        if (!item.empty()) list += (list.empty() ? "" : ", ") + item;
        if (e == std::string::npos) break;
        p = e + 1;
      }
    }
    if (list.empty()) return;
    // What always carries over is drawn in red, as the notice says: the spans between a colour change to 259 and back
    // to 284 (function 0 1) in the notice's first page, after its own "in red".
    std::string always;
    const auto& pg = f->dialogs[1].pages[0];
    size_t red_at = std::string::npos;
    int spans = 0;
    for (auto& fn : pg.functions) {
      if (fn.table != 0 || fn.index != 1 || fn.args.empty()) continue;
      if (fn.args[0] == 259) { red_at = fn.pos; continue; }
      if (fn.args[0] != 284 || red_at == std::string::npos || fn.pos <= red_at || fn.pos > pg.text.size()) continue;
      std::string item = core::clean_text(pg.text.substr(red_at, fn.pos - red_at));
      red_at = std::string::npos;
      if (++spans == 1) continue;   // the first is the notice's own "in red"
      if (item.starts_with("- ")) item = item.substr(2);
      if (!item.empty()) always += (always.empty() ? "" : ", ") + item;
    }
    said_ = true;
    speech::speak(list + "." + (always.empty() ? std::string() : " " + strings::fmt(strings::kAlwaysCarriedFmt, always) + "."), speech::Follow);
  }
};

std::unique_ptr<Screen> make_addcontent() { return std::make_unique<AddContentScreen>(); }
std::unique_ptr<Screen> make_data_inheritance() { return std::make_unique<DataInheritanceReader>(); }
}  // namespace p3a::screens
