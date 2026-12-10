// Save and load lists (ASaveLoadDraw, reflected): CurrentIndex (the slot under the cursor), AllSlotNum, OpenType (TYPE_FIELD / TYPE_CAMP = save or load by BootMode,
// TYPE_TITLE = load) and SaveSlotItems: per slot SlotNo, Month, Day, Week, TimeZone, PLV, PTimeHour/Min, PlayerName,
// LocationName, bHasData. The list itself is sprites. System > Rewind shows the same actor with BootMode 3: its items
// are the autosaved days to go back to (AllSlotNum keeps the save list's 15; measured 2026-10-28).
#include "screens/menu.h"
#include "screens/util.h"
#include "core/strings.h"
#include "calendar.h"
#include "core/text_clean.h"
#include "dat.h"
#include "gametext.h"
#include <format>

namespace p3a::screens {
using namespace ue;

// A bespoke menu (menu.h): the slots in order. The game's cursor is the ListCursor at AUISaveLoad +0x298, copied to the
// draw's CursorIndex / CurrentIndex every frame; a write is followed by exe+0x152a120(actor), the tail of the game's
// own move (the actor's row / top / index copies, the sound, the slot's key help).
class SaveLoadScreen : public MenuScreen {
  Finder draw_{"SaveLoadDraw"}, actor_{"UISaveLoad"}, restore_{"UIRestore"};
  Mirror& list_ = mirror("slots", [this] { UObject* d = draw_.get(); int c = d ? get<int32_t>(d, "CurrentIndex") : -1; return c >= 0 && c < count() ? c : -1; });
  std::string slot_text_;
  int slot_seen_ = -1;
 public:
  SaveLoadScreen() {
    // AUISaveLoad +0x348 is its state: 3 once the opening has played; +0x350 the list is set up (FUN_141533eb0). Rewind
    // (BootMode 3) is AUIRestore's list, its state +0x280 (FUN_141533380): 2 the opening, 3 the list's input
    // (FUN_141527240), 4 and 5 a day confirmed, 8 waiting for the fade-out, 9 loading, 6 and 7 closing. Only 3 takes
    // input: the confirmed day's prompt closing does not read the list again behind the fade.
    list_.ready = [this] {
      if (draw_.get() && rewind()) { auto* r = (uint8_t*)restore_.get(); return r && *(int32_t*)(r + 0x280) == 3; }
      auto* a = (uint8_t*)actor_.get();
      return a && *(int32_t*)(a + 0x348) == 3 && a[0x350];
    };
    list_.set = [this](int i) {
      // Rewind has no AUISaveLoad: its cursor is AUIRestore's own ListCursor (+0x2F8), and its move (FUN_141527240)
      // copies the index to +0x278, sets the key help for a day with or without data (FUN_14152dd50) and plays the
      // cursor sound. Without it the focus moved and the game's cursor stayed, so no day but the last could be
      // confirmed (2026-11-10).
      if (draw_.get() && rewind()) {
        auto* r = (uint8_t*)restore_.get();
        if (!r || *(int32_t*)(r + 0x280) != 3 || !ListCursor(r + 0x2f8).set(i)) return false;
        *(int32_t*)(r + 0x278) = i;
        uint8_t* saves = game_work();
        ((void (*)(void*, uint8_t, char))(scan::exe_base() + 0x152dd50))(r, saves[0x2ff30 + i * 0x30], 1);
        cursor_sound();
        return true;
      }
      auto* a = (uint8_t*)actor_.get();
      ListCursor lc(a ? a + 0x298 : nullptr);
      if (!a || i >= lc.count() || !lc.set(i)) return false;
      ((void (*)(void*))(scan::exe_base() + 0x152a120))(a);
      return true;
    };
  }
 private:
  bool rewind() { return get<int32_t>(draw_.get(), "BootMode") == 3; }
  std::string title() override {
    if (rewind()) return strings::kRewind.c_str();
    if (get<bool>(draw_.get(), "bIsInheritanceLoad")) return strings::kCarryOverSave.c_str();   // Episode Aigis's new game
    FField* p = find_prop(class_of(draw_.get()), "OpenType");
    std::string t = p ? enum_name(prop_inner_object(p), *((uint8_t*)draw_.get() + prop_offset(p))) : "";
    // BootMode 1 saves and 2 loads when opened from camp's System menu (measured 2026-10-28).
    return t == "TYPE_TITLE" || get<int32_t>(draw_.get(), "BootMode") == 2 ? strings::kLoadGame.c_str() : strings::kSaveGame.c_str();
  }
  int count() {
    if (rewind()) { auto* items = field<TArray<uint8_t>>(draw_.get(), "SaveSlotItems"); return items ? items->num : 0; }
    return get<int32_t>(draw_.get(), "AllSlotNum");
  }
  std::string slot(int i) {
    UObject* d = draw_.get();
    auto* items = field<TArray<uint8_t>>(d, "SaveSlotItems");
    FField* ip = find_prop(class_of(d), "SaveSlotItems");
    if (!items || !ip || i < 0 || i >= items->num) return std::format("{} {}", strings::kSlot, i + 1);
    UStruct* st = prop_inner_object(prop_inner_prop(ip));
    uint8_t* it = items->data + i * struct_size(st);
    auto i32 = [&](const char* n) { return *(int32_t*)(it + offset_of(st, n)); };
    auto str = [&](const char* n) { return to_utf8(*(FString*)(it + offset_of(st, n))); };
    // The slot's own number (SlotNo), as the row draws it: with Network Functions on, the list starts with the network
    // save, SlotNo 0, drawn with its own label (BP_SaveLoadDraw: sprite 143, IsCheckedNetworkSave), and the numbered
    // slots after it are no longer at index + 1.
    int no = i32("SlotNo");
    std::string head = rewind() ? std::string()
                     : no == 0 ? std::string(strings::kNetworkSave)
                     : std::format("{} {}", strings::kSlot, no > 0 ? no : i + 1);
    if (!*(bool*)(it + offset_of(st, "bHasData"))) return head + ", " + strings::kEmpty;
    auto flag = [&](const char* n) { int o = offset_of(st, n); return o >= 0 && *(bool*)(it + o); };
    calendar::Now n;
    n.month = i32("Month"); n.day = i32("Day"); n.weekday = i32("Week"); n.valid = true;
    n.holiday = *(bool*)(it + offset_of(st, "bHoliday"));   // the row's date drawn in the holiday colour
    // Episode Aigis: a save made where the date is hidden draws "?" sprites for the date, weekday and time of day
    // (BP_SaveLoadDraw DrawDate / DrawWeek / DrawTimeZone: bIsDateUnknownAstrea and IsPlayingAstrea).
    n.unknown = flag("bIsDateUnknownAstrea") && dat::astrea();
    // The slot's time of day is DT_SystemTextName row 121 + TimeZone (4 After School, 6 Evening, 8 Late Night;
    // measured 2026-10-27), not ECldTimeZone.
    std::string when = calendar::describe(n);
    std::string tz = n.unknown ? std::string() : gametext::system_text(121 + i32("TimeZone"));
    if (!tz.empty()) when += ", " + tz;
    // The row's moon icon (sprite base + MoonAge, the calendar's age: 14 full; 6/8 reads 14, 6/6 12); none in Episode
    // Aigis (DrawMoonAge returns while IsPlayingAstrea).
    if (std::string moon = calendar::shows_moon() ? calendar::moon_phase(i32("MoonAge")) : std::string(); !moon.empty()) when += ", " + moon;
    // The row's difficulty icon (sprite 121 + Diff: EBtlGameDifficulty, 0 Peaceful .. 4 Merciless; slot 9 reads 0
    // and Config says Peaceful). Rewind's days are all this game's: no difficulty there.
    int diff = i32("Diff");
    std::string level_diff = std::format("{} {}", strings::kLevel, i32("PLV"));
    // Episode Aigis's saves draw 4 as Heartless (GetDifficultSprId): difficulty_name reads the story's own name table.
    if (!head.empty() && diff >= 0 && diff < (int)std::size(strings::kDifficulties))
      level_diff += ", " + strings::fmt(strings::kDifficultyFmt, difficulty_name(diff));
    // Rewind's points are all this game's: the day leads, without the player's name.
    // The name as drawn: Episode Aigis's has an empty last name, a full-width space (U+3000) after "Aigis".
    std::string who = head.empty() ? std::string() : head + ": " + core::clean_text(str("PlayerName")) + ", ";
    // A finished game's save (bIsGoodEnd / bIsBadEnd, Episode Aigis' two): its row shows "CLEAR DATA, START A NEW
    // GAME" and the play time, no date, level or place (seen on the save made after the credits, 2026-11-11).
    if (flag("bIsGoodEnd") || flag("bIsBadEnd") || flag("bIsAstreaClear") || flag("bIsAstreaManiacsClear"))
      return std::format("{}{}, {} {} {}", who, strings::kClearData, strings::kPlayTime,
                         strings::count(i32("PTimeHour"), strings::kHour, strings::kHoursAnd),
                         strings::count(i32("PTimeMin"), strings::kMinute, strings::kMinutes));
    return std::format("{}{}, {}, {}, {} {} {}", who, when, level_diff,
                       str("LocationName"), strings::kPlayTime, strings::count(i32("PTimeHour"), strings::kHour, strings::kHoursAnd),
                       strings::count(i32("PTimeMin"), strings::kMinute, strings::kMinutes));
  }
 public:
  const char* id() const override { return "save_load"; }
  bool holds_loading() const override { return true; }
  int priority() const override { return 30; }
  bool active() override { UObject* d = draw_.get(); return d && count() > 0; }
  // Back from the overwrite prompt (a message window), the list is entered again: a save that went in meanwhile is
  // said as "Saved" and the slot, and the slot is not read again after it (it cut "Saved" off, 2026-11-17).
  void on_enter() override { screens::set_keys(strings::kListKeys); if (!screens::returning()) slot_seen_ = -1; }
  bool announce_entry() override { return !saved(); }
  void on_tick() override { if (saved()) entry_answered(); }
  // The focused slot's contents changed: the save just went in.
  bool saved() {
    int c = list_.cursor();
    if (c < 0) return false;
    std::string t = slot(c);
    bool landed = c == slot_seen_ && t != slot_text_;
    if (landed) say(std::string(strings::kSaved) + ". " + t, speech::Game);
    slot_seen_ = c;
    slot_text_ = t;
    return landed;
  }
  void build(ui::GraphBuilder& b) override {
    int n = count();
    b.begin_stop("slots");
    for (int i = 0; i < n; ++i) b.add_item(slot_id(i), game_item(list_, i, [this, i] { return slot(i); }));
    if (int c = list_.cursor(); c >= 0) b.set_start(slot_id(c));
  }
  static ui::ControlId slot_id(int i) { return MenuScreen::slot("slots", i); }
};

std::unique_ptr<Screen> make_save_load() { return std::make_unique<SaveLoadScreen>(); }
}  // namespace p3a::screens
