// The camp's Social Link submenu as bespoke menus (menu.h), modelled from the game's own objects (the offsets are
// this build's, measured 2026-10-30): the list of links (CampSocial) and a link's page (CampSocialDetails). Every list
// uses the generic ListCursor (util.h): index = row + top.
//
//   UCmpCommu +0x58 open, Actor_ +0xC50 (CampSocialUi, camp_util.h): +0x2AD the list takes input, +0x2B0 the link
//   changed event, +0x410 the list scene (UCmpCommuList: +0x44 == 3 while it takes input), +0x418 the details scene,
//   +0x428 TArray<entry*> (the link records: +0 the arcana, u16), +0x448 a pointer to the ListCursor, +0x460 UCmpCommu
//   (+0x48 / +0x4C its previous / page entries).
//   The details scene: +0x54 == 1 while up, +0x58 the arcana, +0x68 a pointer to the people's ListCursor, +0x78 TArray
//   of the people (0x20 each: +0x8 the name FString; read 2026-10-30).
//   The picture beside the link: UCmpCommu +0x60, 28 T_UI_Camp_Commu_Bustup textures in the order of the table at
//   0x1453b8350 (FUN_141302980 loads them); FUN_141300ba0 picks the one drawn (core/social_art: the words). The Fool's
//   collage counts the members who joined: FUN_1412d5fc0(6..9) and Shinjiro (FUN_1412d5fc0(10) or flag 0x6f).
#include "screens/menu.h"
#include "screens/util.h"
#include "screens/camp_util.h"
#include "bmdfile.h"
#include "dat.h"
#include "seh.h"
#include "core/social_art.h"
#include "core/strings.h"
#include "core/text_clean.h"
#include "msg.h"
#include "social.h"
#include <format>
#include <map>
#include <utility>

namespace p3a::screens {
using namespace ue;

namespace {
// The members the Fool's collage shows beyond the first four (FUN_141300ba0's count).
int fool_members() {
  auto joined = fn<char (*)(uint16_t)>(0x12d5fc0);
  int n = 0;
  for (int m : {6, 7, 8, 9}) n += joined((uint16_t)m) != 0;
  void* g = game_work();
  if (joined(10) || (g && fn<bool (*)(void*, uint32_t)>(0x122a080)(g, 0x6f))) ++n;
  return n;
}
// The area key on a link or a person: the picture the menu draws for them.
void look_picture(const ui::NodeVtablePtr& v, int arcana, std::function<int()> person) {
  v->appearance = [arcana, person] {
    int p = core::social_art::picture(arcana, person ? person() : 0, arcana == 1 ? fool_members() : 0);
    return core::social_art::describe(p);
  };
}
}  // namespace

// ---------------------------------------------------------------- Social Link
class CampSocial : public MenuScreen, private CampSocialUi {
  Mirror& list_ = mirror("links", [this] { uint8_t* a = actor(); return a && !details() ? cursor_at(a, 0x448).index() : -1; });
  // The list scene (UCmpCommuList, actor +0x410): +0x44 == 3 while it takes input.
  uint8_t* scene() { uint8_t* a = actor(); return a ? *(uint8_t**)(a + 0x410) : nullptr; }
 public:
  // The link's move (FUN_14130bee0 from the list scene's tick): the menu's previous / page entries, the link changed
  // event (the card in hand, FUN_1412f1800 on actor +0x2B0) and the bar with the sound (FUN_1412f2d40).
  CampSocial() {
    list_.ready = [this] { uint8_t* a = actor(); uint8_t* sc = scene(); return sc && i32(sc, 0x44) == 3 && a[0x2AD]; };
    list_.set = [this](int i) {
      uint8_t* a = actor();
      uint8_t* sc = scene();
      ListCursor lc = cursor_at(a, 0x448);
      int old = lc.index();
      if (!sc || !lc.set(i)) return false;
      uint8_t* c = *(uint8_t**)(a + 0x460);   // UCmpCommu
      *(int32_t*)(c + 0x4C) = fn<int (*)(void*)>(0x1300ba0)(c);
      *(int32_t*)(c + 0x48) = old;
      fn<void (*)(void*, void*, int)>(0x12f1800)(a + 0x2B0, fn<void* (*)(void*)>(0x1300ec0)(a), i);
      fn<void (*)(void*, int)>(0x12f2d40)(sc, row_of(lc.p));
      return true;
    };
  }
  const char* id() const override { return "camp_social"; }
  int priority() const override { return 17; }
  bool active() override { uint8_t* a = actor(); return a && arr<void*>(a, 0x428) && !details(); }
  std::string title() override { return strings::kCampItems[6].c_str(); }
  void on_enter() override { screens::set_keys(strings::kListKeys); }
  void build(ui::GraphBuilder& b) override {
    uint8_t* a = actor();
    auto* links = a ? arr<uint8_t*>(a, 0x428) : nullptr;
    if (!links) return;
    auto all = social::read();
    b.begin_stop("links");
    for (int i = 0; i < links->num; ++i) {
      uint8_t* e = links->data[i];
      int arcana = e ? *(uint16_t*)e : 0;
      std::string label = social::describe(link_of(all, arcana));
      auto v = game_item(list_, i, [label] { return label; });
      // The Hierophant's picture follows the cursor on its page's people, as the game's does.
      look_picture(v, arcana, [this] { uint8_t* a = actor(); uint8_t* d = a ? *(uint8_t**)(a + 0x418) : nullptr; return d ? cursor_at(d, 0x68).index() : 0; });
      b.add_item(slot("links", i), v);
    }
    if (int c = list_.cursor(); c >= 0) b.set_start(slot("links", c));
  }
};

// ---------------------------------------------------------------- Social Link: a link's page (its people)
// The details scene (Social Link actor +0x418): +0x54 == 1 while up, +0x58 the arcana, +0x68 a pointer to the people's
// ListCursor, +0x78 TArray of the people (0x20 each: +0 the person's id, +0x8 the name FString; read 2026-10-30). RB /
// LB (Q / E) switch the link. The memo and the profiles are the pages the game picks, by its own functions:
//   memo (exe+0x1300f40, the page's draw; out: dialog, page): BMD_CmmOutlineHelp dialog arcana * 4 + 3 (MISSING) while
//   one of the link's people is tied to a missing-person case (CmmProfileHelpDataAsset DisappearID), page 1 once the
//   case failed (lost), page 0 while it is shown and not solved; else + 2 (REVERSE) page 0 while reversed; else + 0
//   (+ 1 LOVER: a romance), page rank - 1.
//   profile (exe+0x15256c0 (table, arcana, person id), the draw at exe+0x12fb680): BMD_CmmProfileHelp dialog from the
//   person's ProfileMsgNo: Lost / Missing by the same case test, else Reverse while reversed, else Normal; 1 (a dummy)
//   for a person the table does not list. The case test (exe+0x13b5210 / 0x13b51d0 / 0x13b5270): DisappearDataAsset's
//   InfoOn flag on (or none), then Failed on (lost) or Success off (missing).
class CampSocialDetails : public MenuScreen, private CampSocialUi {
  Mirror& people_ = mirror("people", [this] { uint8_t* d = details(); return d ? cursor_at(d, 0x68).index() : -1; });
  social::Link link() {
    uint8_t* d = details();
    return link_of(social::read(), d ? i32(d, 0x58) : 0);
  }
  // The pages the game laid out are told apart by their file's buffer: dialog numbers repeat across files (the
  // Magician's memo, dialog 4, is also Yukari's name in the profile file). What a page showed is kept.
  std::map<std::pair<int, int>, std::string> memos_;   // (dialog, page) -> the memo drawn
  std::map<int, std::string> profiles_;                // dialog -> the profile drawn
  // A page of a help file: the newest copy the game laid out (its text variables filled), else the file's own. A
  // placeholder the game never filled in (every language's file has "リバース中 ※未使用※", "reversed, unused", for
  // a link that cannot reverse) says nothing.
  static std::string page_text(const char* file, int dialog, int page, std::string& kept) {
    if (const void* buf = bmdfile::buffer(file)) {
      uint64_t seq = 0;
      for (auto& p : msg::pages_of(buf))
        if (p.dialog == dialog && p.page == page && p.seq >= seq) { seq = p.seq; kept = core::clean_text(p.text); }
    }
    std::string s = kept;
    if (s.empty()) {
      auto f = bmdfile::load(file);
      if (!f || !f->ok || dialog < 0 || dialog >= (int)f->dialogs.size() || page < 0 ||
          page >= (int)f->dialogs[dialog].pages.size())
        return {};
      s = core::clean_text(bmdfile::text(f->dialogs[dialog].pages[page]));
    }
    return s.find("\xE6\x9C\xAA\xE4\xBD\xBF\xE7\x94\xA8") != std::string::npos ? std::string() : s;   // 未使用
  }
  std::string memo() {
    uint8_t* d = details();
    int arcana = d ? i32(d, 0x58) : 0;
    int dialog = -1;
    uint32_t page = 0;
    if (arcana <= 0 || !guarded([&] {
          void* rec = fn<void* (*)(void*, int)>(0x10b6950)(fn<void* (*)()>(0x10b7d40)(), arcana);
          if (rec) fn<void (*)(void*, int*, uint32_t*, void*)>(0x1300f40)(nullptr, &dialog, &page, rec);
        }) || dialog < 0)
      return {};
    return page_text("BMD_CmmOutlineHelp", dialog, (int)page, memos_[{dialog, (int)page}]);
  }
  std::string profile(int i) {
    uint8_t* d = details();
    auto* ppl = d ? (TArray<uint8_t>*)(d + 0x78) : nullptr;
    if (!ppl || !ppl->data || i < 0 || i >= ppl->num) return {};
    int arcana = i32(d, 0x58);
    uint16_t person = (uint16_t)*(uint32_t*)(ppl->data + i * 0x20);
    static const int table_id = watch::want("CmmProfileDataAsset", true);
    UObject* t = dat::find(table_id, "CmmProfileHelpDataAsset");
    int dialog = -1;
    if (!t || !guarded([&] { dialog = fn<int (*)(void*, uint16_t, uint16_t)>(0x15256c0)(t, (uint16_t)arcana, person); }) ||
        dialog <= 1)
      return {};
    return page_text("BMD_CmmProfileHelp", dialog, 0, profiles_[dialog]);
  }
 public:
  CampSocialDetails() {
    // The bar's slide and the sound (FUN_1413043b0), what the details scene's move does.
    people_.set = [this](int i) {
      uint8_t* d = details();
      if (!d || !cursor_at(d, 0x68).set(i)) return false;
      fn<void (*)(void*)>(0x13043b0)(d);
      return true;
    };
  }
  const char* id() const override { return "camp_social_details"; }
  int priority() const override { return 17; }
  bool active() override { return details() != nullptr; }
  // No title: the first line, where the page opens, names the link and its rank.
  int arcana_ = -1;
  void on_enter() override { uint8_t* d = details(); arcana_ = d ? i32(d, 0x58) : -1; screens::set_keys(strings::kSocialPageKeys); }
  void on_tick() override {
    uint8_t* d = details();
    int a = d ? i32(d, 0x58) : -1;
    if (a > 0 && a != arcana_ && arcana_ > 0) focus(ui::ControlId::structural(std::format("people.{}.memo", a)));
    if (a > 0) arcana_ = a;
  }
  void build(ui::GraphBuilder& b) override {
    uint8_t* d = details();
    auto* ppl = d ? (TArray<uint8_t>*)(d + 0x78) : nullptr;
    if (!ppl || !ppl->data || ppl->num <= 0 || ppl->num > 16) return;
    std::string key = std::format("people.{}", i32(d, 0x58));
    // Another link (Q / E): its page opens on its own line too (on_tick), not on a member.
    if (people_.key != key) people_.rekey_unfollowed(key);
    b.begin_stop(key);
    // The link itself first: its rank and memo, read on the way in.
    std::string head = social::describe(link());
    int arcana = i32(d, 0x58);
    auto memo_v = item([this, head] { std::string m = memo(); return m.empty() ? head : head + ". " + m; });
    look_picture(memo_v, arcana, [this] { uint8_t* dd = details(); return dd ? cursor_at(dd, 0x68).index() : 0; });
    b.add_item(ui::ControlId::structural(key + ".memo"), memo_v);
    for (int i = 0; i < ppl->num; ++i) {
      std::string n = core::clean_text(to_utf8(*(FString*)(ppl->data + i * 0x20 + 8)));
      auto v = game_item(people_, i, [n] { return n; });
      describe_with(v, [this, i] { return profile(i); });
      look_picture(v, arcana, [i] { return i; });
      b.add_item(slot(key, i), v);
    }
    // The page opens on the link's own line, not the game's cursor on its first member (2026-10-31).
    b.set_start(ui::ControlId::structural(key + ".memo"));
  }
};

std::unique_ptr<Screen> make_camp_social() { return std::make_unique<CampSocial>(); }
std::unique_ptr<Screen> make_camp_social_details() { return std::make_unique<CampSocialDetails>(); }
}  // namespace p3a::screens
