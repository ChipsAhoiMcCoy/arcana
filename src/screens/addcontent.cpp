// The downloadable content notices (AAddContentDialog, BMD_AddContent_Message: "New DLC has been detected: ...", "Save
// data cannot be loaded without DLC access...", "Installation is still in progress..."), shown on the way into a save.
// Nothing named the class, and the dev game cannot make one appear (it needs DLC the save has not seen), so this does
// not depend on how the dialog draws: while one is up (none exists in play otherwise: seen 2026-11-30) and no message
// window has the text (msg.cpp reads those), the pages the game built from that file are said, each once.
#include "screens/screen.h"
#include "screens/util.h"
#include "bmdfile.h"
#include "core/text_clean.h"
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
    speech::speak(fresh, true);
  }
  std::string describe() override {
    std::string all;
    for (auto& t : read()) all += (all.empty() ? "" : " ") + t;
    return all;
  }
};

std::unique_ptr<Screen> make_addcontent() { return std::make_unique<AddContentScreen>(); }
}  // namespace p3a::screens
