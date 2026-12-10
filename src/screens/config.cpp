// Config (System > Config). Native: AUIConfiguration holds the state (+0x294: 5 on the tab list, 6 in a tab's rows,
// 11 / 12 / 13 a BGM playlist (battle, dungeon, boss: FUN_1413bc540's cases), 19 closing, 24 once closed; measured
// 2026-10-28), its DrawActor (BP_UIConfiguration_C) answers reflected calls:
// GetCursorIndex, GetListNum, IsConfigTypeMode (the tab list) and GetIndexedDrawConfigParam(i) -> FDrawConfigParam
// (Type, Title, Description, Value, bFlag, bEnable, ListType, ListMaxNum, SelectedLabel). The highlight that marks
// a value is a sprite, so values come from that struct, not from the drawn text. +0x39D is the page (FUN_141394c00 sets it
// and rebuilds the rows in one call): 4-15 the key configuration, Keyboard / Mouse / Gamepad (4 each) by Common,
// Event/Movie, Field/Dungeon, Battle; the device and category names are pictures.
// Sound Output (ListType 2) is drawn from the row's device entry, not SelectedLabel (a copy cut to fit with "..."):
// FUN_1413ac510 takes the native shared pointer at FDrawConfigParam +0x50, calls its virtual +0x48 and draws the FString
// at +0x10 of what that returns (scrolled on the focused row, cut short elsewhere).
#include "screens/menu.h"
#include "seh.h"
#include "screens/util.h"
#include "core/key_name.h"
#include "core/strings.h"
#include "core/text_clean.h"
#include "keys.h"
#include "log.h"
#include "msg.h"
#include "ue/scan.h"
#include <Xinput.h>
#include <format>
#include <vector>

namespace p3a::screens {
using namespace ue;

namespace {
struct Row { std::string title, desc, value; int type = -1, id = -1; bool ok = false; };
constexpr int kTypeBgm = 4;   // EDrawConfigParamType DCPT_BGM: a row that opens a playlist

std::string take(FString* s) { return s ? core::clean_text(msg::take_fstring(*s)) : std::string(); }
}  // namespace

// A bespoke menu (menu.h): the rows are cached (each read is a reflected call whose strings the game allocates) and
// read again when the list changes, and the focused row every frame (its value changes a frame or two after left /
// right, which reach the game). The cursor is the ListCursor behind +0x3D0 (row + top; the
// next frame copies it into the draw actor), written directly with the cursor sound, as the mouse path does.
class ConfigScreen : public MenuScreen {
  Finder cfg_{"UIConfiguration"};
  bool on_ = false;
  int log_st_ = -1;
  ULONGLONG log_st_ms_ = 0;
  std::vector<Row> rows_;
  bool tabs_ = false;
  int page_ = -1;   // +0x39D when the rows were read
  int refresh_ = 0;   // the row read again this frame (on_tick)
  std::string list_key_;
  // The BGM playlist (Change Battle / Boss Battle / Dungeon BGM, D on the row; state 11): BgmParams (reflected:
  // Title, bNewFlag, bIsFavoriteFlag) indexed by GetBgmListTopIndex + GetBgmCursorIndex (measured 2026-10-28).
  Mirror& bgm_ = mirror("bgm", [this] {
    UObject* d = draw();
    if (!d || !call_bool(d, "IsBGMMode")) return -1;
    auto* arr = field<TArray<uint8_t>>(d, "BgmParams");
    int i = call_int(d, "GetBgmListTopIndex") + call_int(d, "GetBgmCursorIndex");
    return arr && i >= 0 && i < arr->num ? i : -1;
  });
  Mirror& list_ = mirror("cfg", [this] {
    UObject* d = draw();
    if (!d || call_bool(d, "IsBGMMode")) return -1;
    // The cursor itself, not the draw's copy: entering a tab, the copy still held the tab list's row a frame or two
    // on, and the new list was read from that row first ("Shadow Quality, 3 of 6", then "Graphics Quality, 1 of 6").
    // While the state and the rows disagree (5 the tab list, 6 a tab) the rows are the last list's: no cursor yet.
    auto* a = (uint8_t*)cfg_.get();
    int st = a ? *(int32_t*)(a + 0x294) : 0;
    uint8_t* lc = a ? *(uint8_t**)(a + 0x3D0) : nullptr;
    if (!lc || (st == 5) != tabs_) return -1;
    int c = ListCursor(lc).index();
    return c >= 0 && c < (int)rows_.size() ? c : -1;
  });
  int state_seen_ = -1;          // the state last tick...
  bool state_settled_ = false;   // ...and whether the game has run a tick in it
  // The playlist open now: AUIConfiguration +0x3F0 ConfigBGMSelect (state 11), +0x400 ConfigDungeonBGMSelect (12),
  // +0x3F8 ConfigBossBattleBGMSelect (13). FUN_1413bc540 steps the dialog at its +0x168 / +0x178 / +0x170 (that
  // function's this is AUIConfiguration +0x288). Writing the boss dialog's cursor while the dungeon one was up moved
  // nothing the player heard (2026-11-16).
  uint8_t* bgm_dialog() {
    auto* c = (uint8_t*)cfg_.get();
    int st = c ? *(int32_t*)(c + 0x294) : 0;
    int off = st == 11 ? 0x3F0 : st == 12 ? 0x400 : st == 13 ? 0x3F8 : 0;
    return off ? *(uint8_t**)(c + off) : nullptr;
  }
  // The dialog's own entries (FUN_1413a2b20, measured 2026-11-17): +0x78 an array of 0x30-byte entries (+0 BgmId:
  // -1 Default, -2 Random, -3 Favorited, then the tracks; +0x28 favorite, which E / RB (action 0x19) flips on an
  // entry whose id is above -2), +0x80 its count, +0xD4 the entry F / X (action 0x1C) is previewing while +0xDA is
  // set (rows 3 on, a second press on it stops it), +0xE0 whether any entry is a favorite (Space on Favorited does
  // nothing without one). The draw's BgmParams copy the same order.
  static constexpr int kBgmModeRows = 3;
  struct BgmDlg {
    uint8_t* d = nullptr;
    int count() const { return d ? *(int32_t*)(d + 0x80) : 0; }
    uint8_t* entry(int i) const { uint8_t* a = d ? *(uint8_t**)(d + 0x78) : nullptr; return a && i >= 0 && i < count() ? a + i * 0x30 : nullptr; }
    bool favorite(int i) const { uint8_t* e = entry(i); return e && e[0x28]; }
    int previewing() const { return d && d[0xDA] ? *(int32_t*)(d + 0xD4) : -1; }
    bool any_favorite() const { return d && d[0xE0]; }
  };
  BgmDlg bgm_dlg() { return {bgm_dialog()}; }
  // The track set for the open playlist (GetBgmSetID, compared with each entry's BgmId as the draw marks it): a
  // change while the same playlist is up is the player's Space taking effect, said by reading the row again. The
  // focused entry's favorite and the preview are watched alike: E and F say what they did.
  uint8_t* bgm_seen_dialog_ = nullptr;
  int bgm_set_ = 0;
  int bgm_seen_row_ = -1;
  bool bgm_seen_fav_ = false;
  int bgm_seen_preview_ = -1;
  std::string bgm_title_;   // the BGM row the playlist was opened from ("Change Battle BGM")
  UObject* draw() {
    UObject* c = cfg_.get();
    return c ? get<UObject*>(c, "DrawActor") : nullptr;
  }
  int call_int(UObject* d, const char* fn) { return call_ret<int32_t>(d, fn, -1); }
  bool call_bool(UObject* d, const char* fn) { return call_ret<bool>(d, fn); }
  std::string call_str(UObject* d, const char* fn, int arg = -1) {
    UFunction* f = find_function(class_of(d), fn);
    if (!f) return {};
    Params p(f);
    if (arg >= 0) p.set<int32_t>("InSelect", arg);
    call(d, p);
    return take(p.at<FString>("ReturnValue"));
  }
  // The sound output's device name in full, as the game draws it (the header comment), or "".
  static std::string device_name(uint8_t* row) {
    std::string out;
    guarded([&] {
      auto* entry = *(uint8_t**)(row + 0x50);
      if (!entry) return;
      using Get = uint8_t* (*)(void*);
      uint8_t* item = (*(Get**)entry)[0x48 / 8](entry);
      if (item) out = core::clean_text(to_utf8(*(FString*)(item + 0x10)));
    });
    return out;
  }
  Row row(UObject* d, int i) {
    Row r;
    UFunction* f = find_function(class_of(d), "GetIndexedDrawConfigParam");
    if (!f) return r;
    Params p(f);
    p.set<int32_t>("InIndex", i);
    call(d, p);
    FField* rp = find_prop(f, "ReturnValue");
    UStruct* st = rp ? (UStruct*)prop_inner_object(rp) : nullptr;
    uint8_t* b = p.at<uint8_t>("ReturnValue");
    if (!st || !b) return r;
    auto at = [&](const char* n) { return b + offset_of(st, n); };
    r.title = take((FString*)at("Title"));
    r.desc = take((FString*)at("Description"));
    std::string label = take((FString*)at("SelectedLabel"));
    int type = *at("Type"), list = *at("ListType"), value = *(int32_t*)at("Value"), max = *(int32_t*)at("ListMaxNum");
    bool flag = *at("bFlag") != 0, enabled = *at("bEnable") != 0;
    r.ok = !r.title.empty();
    r.type = type;
    r.id = *(int32_t*)at("MenueID");
    switch (type) {
      case 0: r.value = flag ? strings::kOn : strings::kOff; break;                        // DCPT_FLAG
      case 1: r.value = max > 0 && max != 100 ? std::format("{}", strings::of(value, max)) : std::to_string(value); break;   // DCPT_VALUE
      case 2: r.value = call_str(d, "GetSelLangText", flag ? 1 : 0); break;                // DCPT_LANGUAGE: bFlag, as the draw reads it (Value stays 0)
      case 4: r.value = call_str(d, "GetBGMText", value); break;                           // DCPT_BGM: 0 "Default"
      default:
        // KEY_CONFIG: the Value is the key's sprite in the key-glyph sheet the row draws (pKeySpr,
        // SPR_UI_Keyhelp_Camp_Button); on the Gamepad pages (12-15) a controller glyph (0 is LB), elsewhere a key or
        // mouse button (0 draws nothing: no key). Names: core::config_pad_name / config_key_name.
        if (list == 10) r.value = page() >= 12 && page() <= 15 ? core::config_pad_name(value) : core::config_key_name(value);
        else if (std::string dev = list == 2 ? device_name(b) : std::string(); !dev.empty()) r.value = dev;
        else r.value = !label.empty() ? label : std::to_string(value);
    }
    if (!enabled) r.value += (r.value.empty() ? "" : ", ") + std::string(strings::kUnavailable);
    return r;
  }
  std::string desc(const Row& r) {
    std::string d = r.desc;
    while (!d.empty() && (d.back() == '.' || d.back() == ' ')) d.pop_back();
    return d;
  }
  // The BGM playlist's entry (BgmParams[i]): title, current, playing, favourite, new. The favourite and the preview
  // are the dialog's (the draw's copy follows a frame late); Favorited without a favourite cannot be set.
  std::string bgm_entry(UObject* d, int i) {
    auto* arr = field<TArray<uint8_t>>(d, "BgmParams");
    FField* ap = find_prop(class_of(d), "BgmParams");
    if (!arr || !ap || i < 0 || i >= arr->num) return {};
    UStruct* st = (UStruct*)prop_inner_object(prop_inner_prop(ap));
    uint8_t* e = arr->data + i * struct_size(st);
    BgmDlg dlg = bgm_dlg();
    auto add = [](std::string& t, const char* w) { t += std::string(", ") + w; };
    std::string t = core::clean_text(to_utf8(*(FString*)(e + offset_of(st, "Title"))));
    if (*(int32_t*)(e + offset_of(st, "BgmId")) == call_int(d, "GetBgmSetID")) add(t, strings::kBgmCurrent);
    if (dlg.d && i == dlg.previewing()) add(t, strings::kBgmPlaying);
    if (dlg.d ? dlg.favorite(i) : *(e + offset_of(st, "bIsFavoriteFlag")) != 0) add(t, strings::kFavorite);
    if (dlg.d && i == kBgmModeRows - 1 && !dlg.any_favorite()) add(t, strings::kBgmNoFavorites);
    if (*(e + offset_of(st, "bNewFlag"))) add(t, strings::kMailNew);
    return t;
  }
  bool bgm_mode() { UObject* d = draw(); return d && call_bool(d, "IsBGMMode"); }
  int page() { auto* a = (uint8_t*)cfg_.get(); return a ? a[0x39D] : -1; }
  // A key configuration page's device and category, said on landing in it.
  std::string page_name() const {
    static const strings::Tr kDevice[] = {strings::kCfgKeyboard, strings::kCfgMouse, strings::kCfgGamepad};
    static const strings::Tr kCategory[] = {strings::kCfgCommon, strings::kCfgEventMovie, strings::kCfgFieldDungeon,
                                            strings::kCfgBattle};
    if (tabs_ || page_ < 4 || page_ > 15) return {};
    return std::string(kDevice[(page_ - 4) / 4].c_str()) + ", " + kCategory[(page_ - 4) % 4].c_str();
  }
  void read_all(UObject* d, bool tabs) {
    int n = call_int(d, "GetListNum");
    page_ = page();
    rows_.clear();
    for (int i = 0; i < n && i < 64; ++i) rows_.push_back(row(d, i));
    tabs_ = tabs;
    // The first row names the list, with the page: the Keyboard, Mouse and Gamepad pages share titles and ids.
    list_key_ = tabs ? std::string("cfg.tabs")
                     : rows_.empty() ? std::string("cfg.") : std::format("cfg.{}.{}.{}", page_, rows_[0].id, rows_[0].title);
    list_.key = list_key_;
  }
 public:
  ConfigScreen() {
    // The BGM playlists are UConfigBGMSelectDialog objects (AUIConfiguration +0x3F0 battle, +0x3F8 boss, +0x400
    // dungeon; states 11, 12, 13), each with its ListCursor at +0x8C. Their step (FUN_1413a2b20) plays the sound on
    // a move and copies row / top / index and tells the draw every frame, so a write and the sound are the move.
    bgm_.ready = [this] { return bgm_dialog() != nullptr; };
    bgm_.set = [this](int i) {
      uint8_t* d = bgm_dialog();
      if (!d || !ListCursor(d + 0x8C).set(i)) return false;
      cursor_sound();
      return true;
    };
    // FUN_1413bc540: states 5 and 6 read keys once the key-help's timer (+0xD58: +0x34 past +0x38, 0.55 s from entering
    // the state) has run, and state 6 once its open timer +0x3B8 has too (or +0x345).
    list_.ready = [this] {
      auto* c = (uint8_t*)cfg_.get();
      int st = c ? *(int32_t*)(c + 0x294) : 0;
      uint8_t* k = c ? *(uint8_t**)(c + 0xD58) : nullptr;
      // The timer is reset by the game's first tick in a state: on the frame a state appears it still holds the last one's.
      if ((st != 5 && st != 6) || !state_settled_ || !k || *(float*)(k + 0x34) <= *(float*)(k + 0x38)) return false;
      return st == 5 || c[0x345] || open_timer_done(*(float*)(c + 0x3B8), ui_layer());
    };
    list_.set = [this](int i) {
      UObject* c = cfg_.get();
      uint8_t* lc = c ? *(uint8_t**)((uint8_t*)c + 0x3D0) : nullptr;
      if (!lc || !ListCursor(lc).set(i)) return false;
      cursor_sound();
      return true;
    };
  }
  const char* id() const override { return "config"; }
  int priority() const override { return 22; }   // over the camp submenus and lists drawn alike
  bool active() override {
    UObject* c = cfg_.get();
    if (!c || !get<UObject*>(c, "DrawActor")) return false;
    // Between the tab list and a tab the state passes through others for a few frames: stay on until it closes.
    int st = *(int32_t*)((uint8_t*)c + 0x294);
    if (st != log_st_) {
      ULONGLONG now = GetTickCount64();
      log::writef("config: state {} -> {} after {} ms", log_st_, st, log_st_ms_ ? now - log_st_ms_ : 0);
      log_st_ = st; log_st_ms_ = now;
    }
    // 19 is the close (the wipe out; read from the cancel paths, 0x13927f4 and 0x1392900), 24 once it has played
    // (OnDrawClosed, 0x1392950): Config held the floor through the camp's close wipe, so the System menu was read late.
    on_ = st == 5 || st == 6 || (st >= 11 && st <= 13) || (on_ && st != 19 && st != 24 && st != 0);   // 11-13: the BGM playlists
    return on_;
  }
  std::string title() override { return strings::kConfig.c_str(); }
  void on_enter() override {
    screens::set_keys([this] {
      int c = list_.cursor ? list_.cursor() : -1;
      bool bgm_row = !tabs_ && c >= 0 && c < (int)rows_.size() && rows_[c].type == kTypeBgm;
      bool key_page = !tabs_ && page_ >= 4 && page_ <= 15;
      return keys::fill(bgm_mode() ? strings::kBgmKeys() : tabs_ ? strings::kConfigTabKeys() : bgm_row ? strings::kConfigBgmRowKeys()
                        : key_page ? strings::kConfigKeyPageKeys() : strings::kConfigKeys());
    });
    rows_.clear();
    state_seen_ = -1;
    state_settled_ = false;
  }
  void on_tick() override {
    auto* cs = (uint8_t*)cfg_.get();
    int st = cs ? *(int32_t*)(cs + 0x294) : 0;
    state_settled_ = st == state_seen_;
    state_seen_ = st;
    UObject* d = draw();
    if (!d) return;
    if (call_bool(d, "IsBGMMode")) {
      BgmDlg dlg = bgm_dlg();
      int set = call_int(d, "GetBgmSetID");
      int c = bgm_.cursor();
      bool fav = dlg.favorite(c);
      int preview = dlg.previewing();
      if (dlg.d && dlg.d == bgm_seen_dialog_) {
        if (set != bgm_set_) { if (c >= 0) say(bgm_entry(d, c), speech::Player); }
        else if (c >= 0 && c == bgm_seen_row_ && fav != bgm_seen_fav_) say(fav ? strings::kFavorite.c_str() : strings::kBgmUnfavorited.c_str(), speech::Player);
        else if (preview != bgm_seen_preview_) say(preview >= 0 ? strings::kBgmPlaying.c_str() : strings::kBgmStopped.c_str(), speech::Player);
      }
      bgm_seen_dialog_ = dlg.d;
      bgm_set_ = set;
      bgm_seen_row_ = c;
      bgm_seen_fav_ = fav;
      bgm_seen_preview_ = preview;
      return;
    }
    bgm_seen_dialog_ = nullptr;
    if (int c = list_.cursor(); !tabs_ && c >= 0 && rows_[c].type == kTypeBgm) bgm_title_ = rows_[c].title;
    bool tabs = call_bool(d, "IsConfigTypeMode");
    int n = call_int(d, "GetListNum");
    if (n <= 0) return;
    // A new list (the tab list, a tab's rows, another key page): read it all. The device pages share their rows'
    // titles (a list kept on a device switch read the last device's keys), so the page says it too. The count and
    // the rows lag a switch by a few frames, so a list whose first row changed is read again too.
    auto first_changed = [&] { Row r = row(d, 0); return r.title != rows_[0].title || r.id != rows_[0].id; };
    if (tabs != tabs_ || page() != page_ || n != (int)rows_.size() || (!rows_.empty() && first_changed())) {
      read_all(d, tabs);
      return;
    }
    // The focused row every frame: its value changes with Left / Right and with the game's own refreshes.
    int c = call_int(d, "GetListTopIndex") + call_int(d, "GetCursorIndex");
    if (c >= 0 && c < (int)rows_.size()) {
      Row r = row(d, c);
      if (r.ok) {
        bool changed = r.value != rows_[c].value;
        rows_[c] = r;
        // A value the player changed can move others in the same step (Graphics Quality's preset sets Shadow Quality
        // and the rest; a key bound to one in use swaps the two): every row is read again, or moving onto one said
        // its old value (Shadow Quality "High" under the Middle preset, 2026-11-30).
        if (changed)
          for (int i = 0; i < (int)rows_.size(); ++i)
            if (i != c) { Row o = row(d, i); if (o.ok) rows_[i] = o; }
      }
    }
    // The other rows one a frame, in turn: Restore defaults changes rows while the focused one may keep its value.
    if (!rows_.empty()) {
      refresh_ = (refresh_ + 1) % (int)rows_.size();
      if (refresh_ != c) { Row o = row(d, refresh_); if (o.ok) rows_[refresh_] = o; }
    }
  }
  void build(ui::GraphBuilder& b) override {
    if (bgm_mode()) {
      UObject* d = draw();
      auto* arr = field<TArray<uint8_t>>(d, "BgmParams");
      // Two sections under the playlist's name, each with its own positions: the modes (Default, Random, Favorited,
      // each said with what it does) and the tracks; Tab jumps between them.
      int n = arr ? std::min(arr->num, 500) : 0;
      b.begin_stop("bgm");
      b.push_context(bgm_title_.empty() ? std::string(strings::kPlaylist) : bgm_title_);
      for (int i = 0; i < n; ++i) {
        if (i == 0 || i == kBgmModeRows) {
          if (i) b.pop_context();
          b.set_region(i ? "bgm.tracks" : "bgm.modes");
          b.push_context(i ? strings::kBgmTracks.c_str() : strings::kBgmModes.c_str());
        }
        auto v = game_item(bgm_, i, [this, i] { UObject* dd = draw(); return dd ? bgm_entry(dd, i) : std::string(); });
        if (i < kBgmModeRows) buffer_with(v, [i] { return std::string(strings::kBgmModeDesc[i]); });
        b.add_item(slot("bgm", i), v);
      }
      if (n) b.pop_context();
      b.set_region({});
      b.pop_context();
      if (int c = bgm_.cursor(); c >= 0) b.set_start(slot("bgm", c));
      return;
    }
    if (rows_.empty()) return;
    b.begin_stop(list_key_);
    std::string page_title = page_name();
    if (!page_title.empty()) b.push_context(page_title);
    for (int i = 0; i < (int)rows_.size(); ++i) {
      if (!rows_[i].ok) continue;
      // Each line is of this list: once the rows are another's (read before the focus has moved), a row of the list
      // left says nothing, or its live parts read the new rows out ("off", a description) over the landing.
      auto of_list = [this, key = list_key_, i] { return key == list_key_ && i < (int)rows_.size(); };
      auto v = game_item(list_, i, [this, i, of_list] { return of_list() ? rows_[i].title : std::string(); },
                         [this, i, of_list] { return of_list() ? desc(rows_[i]) : std::string(); });
      // A BGM row: the game's confirm saves and leaves the page (FUN_141393620); its playlist opens on Left / Right
      // (FUN_14138b0a0 / b120 / b1a0 by MenueID). Space and Enter open the playlist, the press players made for it.
      if (!tabs_ && rows_[i].type == kTypeBgm)
        v->on_activate = [this, i] { if (list_.settled_on(i)) press_game(VK_RIGHT, XINPUT_GAMEPAD_DPAD_RIGHT); };
      if (!tabs_) v->announcements.push_back(ui::NodeAnnouncement([this, i, of_list] { return of_list() ? rows_[i].value : std::string(); }, true, ui::announcement_kinds::kValue));
      buffer_with(v, [this, i, of_list] { return of_list() ? desc(rows_[i]) : std::string(); });
      b.add_item(slot(list_key_, i), v);
    }
    if (!page_title.empty()) b.pop_context();
    if (int c = list_.cursor(); c >= 0) b.set_start(slot(list_key_, c));
  }
};

std::unique_ptr<Screen> make_config() { return std::make_unique<ConfigScreen>(); }
}  // namespace p3a::screens
