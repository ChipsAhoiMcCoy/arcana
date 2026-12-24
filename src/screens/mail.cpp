// Mail (Ctrl in the field, and the morning's "I've got a text message..."): BP_MailDraw_C (AMailDraw).
// Reflected: SelectedIndex, MailListItems (0x20 each: +0x10 the title's FBmdPage, +0x18 flags, +0x1C sender id;
// measured 2026-10-27), and the animation flags that tell the list from an open mail (bIsStartListAnim /
// bIsStartMailAnim, each cleared again by its finish). The texts are BMD pages built when the mail opens, all from
// one buffer per mail: dialog 0 the sender's name, the title, then the body. The thought and the reply choice after
// reading are ordinary message windows (msg).
#include "screens/menu.h"
#include "screens/util.h"
#include "core/strings.h"
#include "devserver.h"
#include "hooks.h"
#include "log.h"
#include "msg.h"
#include "seh.h"
#include "ue/scan.h"
#include <algorithm>
#include <format>
#include <memory>
#include <utility>
#include <vector>

namespace p3a::screens {
using namespace ue;

class MailScreen : public MenuScreen {
  Finder draw_{"MailDraw"}, actor_{"MailActor"};
  bool reading_ = false;
  bool listed_ = false;   // the list was up this entry: its row said the sender and title
  // The rows the game marked NEW this visit. Its NEW mark goes as the cursor leaves a row (the actor clears the mail
  // left), so the same unopened text said "new", then "unread" on coming back (2026-11-30): a text new when the list
  // opened stays new until it is opened or the list closes.
  std::vector<bool> fresh_;
  struct Mail { std::string sender, title, body; bool fresh = false, read = true; };
  static bool flag(UObject* d, const char* n) { auto* b = field<bool>(d, n); return b && *b; }
  Mail mail(UObject* d, int i) {
    Mail m;
    auto* items = field<TArray<uint8_t>>(d, "MailListItems");
    if (!items || i < 0 || i >= items->num) return m;
    // The title is rendered from the item's own page, never looked up among the pages seen being built: a list
    // opened again builds the same page unchanged at another address, which is not a new page (it read "Mail 1"
    // every other time, 2026-11-11). The sender and the body are the other pages laid out from the title's buffer.
    void* title = nullptr; void* buf = nullptr; void* data = nullptr;
    guarded([&] {
      title = *(void**)(items->data + (size_t)i * 0x20 + 0x10);
      if (title) { buf = *(void**)((uint8_t*)title + 0x18); data = *(void**)((uint8_t*)title + 0x20); }
    });
    if (title) m.title = msg::page_string(title);
    // The title's dialog from its own page: a title that is only a picture (a text message's emoji, two of Maiko's,
    // 2026-11-30) renders to no text, so it is not among the pages with text, and its body was lost with it.
    int td = title ? msg::page_info(title).dialog : -1;
    auto pages = buf ? msg::pages_of(buf) : std::vector<msg::Created>{};
    if (td < 0) for (auto& c : pages) if (c.data == data) td = c.dialog;
    // A sender's file is its name (dialog 0), then a title and its body for each mail: the body is the dialog after
    // the title. It is laid out once, with the list, not again when the mail opens (waiting for a newer layout read
    // no mail at all, 2026-11-11).
    std::vector<std::pair<int, std::string>> body;
    for (auto& c : pages) {
      if (c.dialog == td || c.data == data) continue;
      if (c.dialog == 0) m.sender = c.text;
      else if (td >= 0 && c.dialog == td + 1) body.emplace_back(c.page, c.text);
    }
    std::sort(body.begin(), body.end());
    for (auto& [p, t] : body) m.body += (m.body.empty() ? "" : " ") + t;
    // The sender, when no page of its own was built (the "Unknown Sender" of a mail with none): AMailActor +0x350 is
    // the list (0x30 each: +0x8 the sender's page).
    if (m.sender.empty()) {
      if (UObject* a = actor_.get()) {
        auto* arr = (TArray<uint8_t>*)((uint8_t*)a + 0x350);
        if (arr->data && i < arr->num && arr->num < 500) guarded([&] { m.sender = msg::page_string(*(void**)(arr->data + (size_t)i * 0x30 + 0x8)); });
      }
    }
    if (UFunction* f = find_function(class_of(d), "GetListIsNew")) {
      Params p(f);
      p.set<int32_t>("InIndex", i);
      if (call(d, p)) m.fresh = p.ret<bool>();
    }
    if ((size_t)i >= fresh_.size()) fresh_.resize((size_t)i + 1, false);
    if (m.fresh) fresh_[(size_t)i] = true;
    // Read or not: the list draws a read text greyed with an open envelope (BP_MailDraw: GetListIsRead -> icon 5 and
    // the list's disable cover), an unread one bright with a closed one.
    if (UFunction* f = find_function(class_of(d), "GetListIsRead")) {
      Params p(f);
      p.set<int32_t>("InIndex", i);
      if (call(d, p)) m.read = p.ret<bool>();
    }
    m.fresh = fresh_[(size_t)i] && !m.read;
    return m;
  }
  static std::string full_text(const Mail& m) {
    std::string s;
    for (auto* part : {&m.sender, &m.title, &m.body}) if (!part->empty()) s += (s.empty() ? "" : ". ") + *part;
    return s;
  }
  // With emoji off an all-emoji subject disappears. Keep the sender and read status.
  static std::string line(const Mail& m) {
    std::string s = m.sender;
    if (!m.title.empty()) s += (s.empty() ? "" : ": ") + m.title;
    if (s.empty()) s = strings::kMail;
    if (m.fresh) return s + ", " + strings::kMailNew;
    return m.read ? s : s + ", " + strings::kMailUnread;
  }
  Mirror& list_ = mirror("mail", [this] {
    UObject* d = draw_.get();
    auto* si = d ? field<int32_t>(d, "SelectedIndex") : nullptr;
    auto* items = d ? field<TArray<uint8_t>>(d, "MailListItems") : nullptr;
    return si && items && *si >= 0 && *si < items->num && !flag(d, "bIsStartMailAnim") ? *si : -1;
  });
  // The actor while its list takes moves (its state +0x294 at 4, bit 0x10 of +0x388 clear), else null.
  uint8_t* list_actor() {
    auto* a = (uint8_t*)actor_.get();
    return a && *(int32_t*)(a + 0x294) == 4 && !(*(uint32_t*)(a + 0x388) & 0x10) ? a : nullptr;
  }
 public:
  MailScreen() {
    // The list's row / top (u16 AMailActor +0x37A / +0x37C, five rows shown over +0x358), then its sound (cue 0x1FB),
    // as the actor's state 4 moves them; the actor copies them to the draw (SelectedIndex) and clears the NEW mark of
    // the mail left every frame. Not the mail's mouse handler: that also opens the mail.
    list_.ready = [this] { return list_actor() != nullptr; };
    list_.set = [this](int i) {
      uint8_t* a = list_actor();
      if (!a) return false;
      int n = *(int32_t*)(a + 0x358);
      if (i < 0 || i >= n) return false;
      int top = core::scroll_top(i, *(uint16_t*)(a + 0x37C), 5, n);
      if (top + *(uint16_t*)(a + 0x37A) == i && top == *(uint16_t*)(a + 0x37C)) return true;
      *(uint16_t*)(a + 0x37C) = (uint16_t)top;
      *(uint16_t*)(a + 0x37A) = (uint16_t)(i - top);
      cursor_sound(0x1FB);
      return true;
    };
    // Dev: open the mail as the game's MAIL script command does (exe+0x1537980, 2026-10-27): the UI manager
    // (exe+0x134dce0) spawns UI type 32 (exe+0x1357240), then +0x382 = mode, bit 5 of +0x388 = flag. Ctrl, which
    // opens it in play, cannot be sent to an unfocused game.
    dev::route("/mailopen", [](const dev::Request& r, int&) {
      int mode = (int)dev::arg_int(r, "mode", 0), on = (int)dev::arg_int(r, "flag", 0);
      auto out = std::make_shared<std::string>("no ui manager\n");
      hooks::run_on_game_thread([=] {
        if (!ue::known_build()) { *out = "another build of the game\n"; return; }
        uintptr_t b = scan::exe_base();
        auto mgr = ((void* (*)())(b + 0x134dce0))();
        if (!mgr) return;
        auto actor = (uint8_t*)((void* (*)(void*, int))(b + 0x1357240))(mgr, 32);
        if (!actor) { *out = "spawn failed\n"; return; }
        *(uint16_t*)(actor + 0x382) = (uint16_t)mode;
        *(uint32_t*)(actor + 0x388) = (*(uint32_t*)(actor + 0x388) & ~0x20u) | (on ? 0x20u : 0);
        *out = std::format("mail actor {}\n", (void*)actor);
      });
      return *out;
    }, "?mode=0&flag=0 open the mail screen (dev)");
  }
  const char* id() const override { return "mail"; }
  int priority() const override { return 15; }
  bool active() override {
    UObject* d = draw_.get();
    // The actor stays after it closes (bIsFinishOutAnim, 2026-10-27).
    return d && flag(d, "bIsFinishInAnim") && !flag(d, "bIsStartOutAnim") && !flag(d, "bIsFinishOutAnim");
  }
  // Sliding in (bIsStartInAnim until bIsFinishInAnim, ~0.6 s) or out (bIsStartOutAnim until bIsFinishOutAnim).
  bool animating() override {
    UObject* d = draw_.get();
    return d && ((flag(d, "bIsStartInAnim") && !flag(d, "bIsFinishInAnim")) ||
                 (flag(d, "bIsStartOutAnim") && !flag(d, "bIsFinishOutAnim")));
  }
  // An open mail is read whole when it opens; its keys (reply, next, scroll) are the game's.
  bool holds_keys() override { UObject* d = draw_.get(); return d && !flag(d, "bIsStartMailAnim"); }
  std::string title() override { return strings::kMail.c_str(); }
  // Back from the thought and reply choice over an open mail. Accepting (a hangout, a trip) runs CLOSE_MAIL_MENU,
  // which sets bit 0x10 of AMailActor +0x388 (close requested; the actor goes on to state 7, closing). Declining
  // leaves it clear: once the reply's window has closed, the actor is back in state 5 (the open mail taking input,
  // its reply already made), with nothing left to read. The player is taken back to the list, as the mail's own back
  // does (the user's call, 2026-11-17), and the list says the row. A mail opened straight (bit 0x20, the morning's
  // text) closes by itself after a declined reply.
  bool after_reply_ = false;
  // The mail actor's state 5 cancel (exe+0x145f220, measured on the 0x69ce3439 build): the list flip (draw +0x2b9),
  // sound 0x1FE, the list's key help, state 4. Only while state 5 waits for the player (bits 0x10 and 0x20 clear, no
  // script at +0x360), as the game's own cancel and right-click check.
  bool back_to_list() {
    auto* a = (uint8_t*)actor_.get();
    if (!a) return false;
    uint32_t bits = *(uint32_t*)(a + 0x388);
    if (bits & 0x30) { after_reply_ = false; return false; }   // the game is closing it (or will)
    if (*(int32_t*)(a + 0x294) != 5 || *(void**)(a + 0x360)) return false;   // the reply's window still closing
    after_reply_ = false;
    ((void (*)(void*))(scan::exe_base() + 0x145f220))(a);
    log::writef("mail: declined reply, back to the list");
    return true;
  }
  void on_enter() override {
    after_reply_ = false;
    if (!screens::returning()) { reading_ = false; listed_ = false; fresh_.clear(); }
    else if (reading_) after_reply_ = true;
    screens::set_keys([this] { UObject* d = draw_.get(); return std::string(d && flag(d, "bIsStartMailAnim") ? strings::kMailOpenKeys() : strings::kMailKeys()); });
  }
  void on_leave() override { if (!active()) { after_reply_ = false; reading_ = false; fresh_.clear(); } }   // closed, not covered
  void on_tick() override {
    UObject* d = draw_.get();
    auto* si = field<int32_t>(d, "SelectedIndex");
    if (!si) return;
    bool reading = flag(d, "bIsStartMailAnim");
    if (after_reply_ && !reading) after_reply_ = false;
    if (after_reply_) guarded([&] { back_to_list(); });
    if (reading && !reading_) {
      Mail m = mail(d, *si);
      // Not laid out yet: wait for it while the list flips to the mail (bIsFlipToMainAnim, cleared by the flip's
      // end; bIsFinishMailAnim is never set while a mail is open). Once it is open, read what there is.
      if (m.body.empty() && flag(d, "bIsFlipToMainAnim")) return;
      // Opened from the list, whose row just said the sender and title: the body alone. Opened straight (the
      // morning's text) or with no body: the whole mail. The review key reads it whole either way.
      say(listed_ && !m.body.empty() ? m.body : full_text(m), speech::Game); reading_ = true;
      return;
    }
    if (!reading) listed_ = true;
    // Back from an open mail to the list: the row the player left, again.
    if (!reading && reading_) { reading_ = false; say_focus(); }
  }
  void build(ui::GraphBuilder& b) override {
    UObject* d = draw_.get();
    auto* items = field<TArray<uint8_t>>(d, "MailListItems");
    if (!items) return;
    b.begin_stop("mail");
    if (items->num == 0) b.add_item(ui::ControlId::structural("mail.none"), item([] { return std::string(strings::kMailEmpty); }));
    for (int i = 0; i < items->num; ++i)
      b.add_item(slot("mail", i), game_item(list_, i, [this, i] {
        UObject* dd = draw_.get();
        Mail m = dd ? mail(dd, i) : Mail{};
        return m.sender.empty() && m.title.empty() && m.body.empty() ? std::format("{} {}", strings::kMail, i + 1) : line(m);
      }));
    if (int c = list_.cursor(); c >= 0) b.set_start(slot("mail", c));
  }
  std::string describe() override {
    // Review follows changes to Read emoji even while the same mail is open.
    if (reading_) {
      UObject* d = draw_.get();
      if (auto* si = d ? field<int32_t>(d, "SelectedIndex") : nullptr) return full_text(mail(d, *si));
    }
    return MenuScreen::describe();
  }
};

std::unique_ptr<Screen> make_mail() { return std::make_unique<MailScreen>(); }
}  // namespace p3a::screens
