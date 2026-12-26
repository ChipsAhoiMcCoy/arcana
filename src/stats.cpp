// The hero's social stats (Academics, Charm, Courage). Native only: GetHeroParameterHandle() (found by the call-site
// signature p3rpc.socialStatTracker uses) returns a UHeroParameterHandle: +0x28 points[3] ({int, int points}), +0x30
// UHeroParameterDataAsset (+0x30 TArray of per-stat tables, each a TArray<int> of points needed per rank), +0x38 the
// rank-name DataTable.
#include "stats.h"
#include "core/mail_notice.h"
#include "core/strings.h"
#include "devserver.h"
#include "flow.h"
#include "hooks.h"
#include "log.h"
#include "party.h"
#include "poi.h"
#include "seh.h"
#include "screens/camp.h"
#include "screens/screen.h"
#include "screens/util.h"
#include "speech.h"
#include "world.h"
#include <windows.h>
#include "ue/scan.h"
#include <algorithm>
#include <cstring>
#include <format>
#include <memory>

namespace p3a::stats {
using namespace ue;

// The stat whose points rose last, until a Stats up! panel has shown it (screens/stats_up.cpp takes it).
static int g_last_up = -1;
int last_up() { return g_last_up; }
void up_shown() { g_last_up = -1; }


using GetHandle_t = uint8_t* (*)();
static GetHandle_t g_get_handle;

// The flowscript command ADD_GET_ITEM_LIST_MONEY(amount) queues yen on the item-get notice the next OPEN_GET_ITEM
// shows; the wallet only changes when the player confirms it. Hooked to note the amount, so the wallet's change that
// follows is not said again (the notice itself is read by screens/get_item.cpp).
static flow::Command g_money_cmd;
static int g_told_money = 0;   // a money notice's amount, noted until the wallet takes it

static int64_t money_cmd_hook(uint8_t* ctx) {
  int amount = flow::int_arg(ctx);
  if (amount > 0) {   // the notice says it (screens/get_item.cpp reads its list); the wallet change is then not said
    g_told_money = amount;
  }
  return g_money_cmd(ctx);
}

// The money panel: CALL_MONEY_PANEL draws the wallet while a script asks the player to pay, SET_ADD_MONEY_PLANS(n)
// draws a planned change under it (minus the price at the TV shop's "Buy / Don't buy", BF_OBJ_MAIL_ORDER, and the
// other scripts that ask a price), CLOSE_MONEY_PANEL takes it away. The panel itself (AUIMiscMoneyDraw) is native and
// unreflected: what the script asked is noted here, and the choice that follows says it (msg.cpp read_choices).
static flow::Command g_panel_open_cmd, g_panel_close_cmd, g_plan_cmd;
static bool g_panel = false;
static int g_plan = 0;
static int64_t panel_open_hook(uint8_t* ctx) { g_panel = true; g_plan = 0; return g_panel_open_cmd(ctx); }
static int64_t panel_close_hook(uint8_t* ctx) { g_panel = false; g_plan = 0; return g_panel_close_cmd(ctx); }
// Scripts that name the price later (the fortune-teller, BF_NPC_404_000, and about ten others) open the panel with
// SET_ADD_MONEY_PLANS(-100000000): beyond any wallet, the game's "nothing planned". Any plan that large is no price.
constexpr int kNoPlan = 100000000;
static int64_t plan_hook(uint8_t* ctx) {
  int n = flow::int_arg(ctx);
  g_plan = n <= -kNoPlan || n >= kNoPlan ? 0 : n;
  return g_plan_cmd(ctx);
}

std::string price_line() {
  if (!g_panel || g_plan >= 0) return {};
  int m = money();
  std::string s = std::format("{} {}", strings::kPrice, strings::count(-g_plan, strings::kYen));
  if (m >= 0) s += std::format(", {} {}", strings::kYouHave, strings::count(m, strings::kYen));
  return s;
}

static uint8_t* handle() {
  uint8_t* h = nullptr;
  if (g_get_handle) guarded([&] { h = g_get_handle(); });
  return h;
}

bool read(Stats& out) {
  uint8_t* h = handle();
  if (!h) return false;
  return guarded([&] {
    auto* pts = *(int32_t**)(h + 0x28);
    uint8_t* asset = *(uint8_t**)(h + 0x30);
    auto* tables = (TArray<TArray<int32_t>>*)(asset + 0x30);
    out.names = *(UObject**)(h + 0x38);
    for (int i = 0; i < 3; ++i) {
      out.points[i] = pts[i * 2 + 1];
      // Rank r (1-based) is reached at the running sum of the table's first r entries.
      int need = 0, level = 0;
      if (i < tables->num) {
        auto& t = tables->data[i];
        for (int r = 0; r < t.num && r < 6; ++r) { need += t.data[r]; if (out.points[i] >= need) level = r + 1; }
        int next_need = 0;
        for (int r = 0; r <= level && r < t.num && r < 6; ++r) next_need += t.data[r];
        out.next[i] = level < t.num && level < 6 ? next_need - out.points[i] : -1;
      }
      out.level[i] = level;
    }
  });
}

// DT_Hero_Parameter_Name: rows Level1..Level6, one column per stat (Brain, charm, Courage) -- the game's own words.
std::string rank_name(const Stats& s, int stat) {
  static const char* cols[3] = {"Brain", "charm", "Courage"};
  std::string out;
  if (s.names && stat >= 0 && stat < 3)
    guarded([&] {
      uint8_t* row = datatable_find(s.names, std::format("Level{}", s.level[stat]));
      FField* p = row ? find_prop(datatable_struct(s.names), cols[stat]) : nullptr;
      if (!p) return;
      out = value_string(p, row, 1);
      if (out.size() >= 2 && out.front() == '"' && out.back() == '"') out = out.substr(1, out.size() - 2);
    });
  return out.empty() ? std::format("{} {}", strings::kRank, s.level[stat]) : out;
}

// A stat that went up is announced when its points change (the game's "Stats up!" screen is sprites only): with
// the new rank's name when it ranked up.
void tick() {
  static Stats prev;
  static bool have = false;
  // The wallet: money notices ("Got 5,000 yen") are sprites, and shops take money silently.
  static int prev_money = -1;
  int m = money();
  bool load = screens::loading();   // a save loading: take the new values silently
  if (load) { have = false; prev_money = -1; g_panel = false; }
  if (take_new_mail()) speech::speak(std::string(strings::kNewMail), speech::Callout);
  // A money notice says its own gain (screens/get_item.cpp); the game pays on its confirm.
  bool told = g_told_money > 0 && m - prev_money == g_told_money;
  if (m >= 0 && prev_money >= 0 && m != prev_money) g_told_money = 0;
  // Returning to the title empties the wallet a moment before the title shows: not spending. Paying everything you
  // have is (1000 yen of Dis-Charm with 1000 yen went unsaid, 2026-11-24): a wallet that reaches 0 waits to be said
  // until the game is back in a shop, a list, under a script's money panel or in the field; a load or the title
  // drops it.
  static int zero_spent = 0;
  if (load || (m >= 0 && m != 0)) zero_spent = 0;
  if (m >= 0 && prev_money >= 0 && m != prev_money && !load && !told) {
    if (m != 0) speech::speak(m > prev_money ? std::format("{} {}", strings::kGot, strings::count(m - prev_money, strings::kYen))
                                             : std::format("{} {}", strings::kSpent, strings::count(prev_money - m, strings::kYen)), speech::Callout);
    else zero_spent = prev_money;
  }
  if (zero_spent > 0) {
    screens::Screen* cur = screens::current();
    const char* id = cur ? cur->id() : "";
    if (!strcmp(id, "title")) zero_spent = 0;
    else if (g_panel || !strcmp(id, "shop") || !strcmp(id, "velvet") || !strcmp(id, "generic_select") || (!cur && world::exploring())) {
      speech::speak(std::format("{} {}", strings::kSpent, strings::count(zero_spent, strings::kYen)), speech::Callout);
      zero_spent = 0;
    }
  }
  if (m >= 0) prev_money = m;
  Stats s;
  if (!read(s)) { have = false; return; }
  if (have && !load)
    for (int i = 0; i < 3; ++i) {
      if (s.points[i] > prev.points[i]) g_last_up = i;
      if (s.level[i] > prev.level[i])
        speech::speak(std::format("{}, {}", strings::fmt(strings::kRankUpFmt, strings::kSocialStats[i].c_str(), s.level[i]), rank_name(s, i)), speech::Callout);
      else if (s.points[i] > prev.points[i])
        speech::speak(std::format("{}, {}", strings::fmt(strings::kStatUpFmt, strings::kSocialStats[i].c_str()),
                                  strings::count(s.points[i] - prev.points[i], strings::kPoint, strings::kPoints)), speech::Callout);
    }
  prev = s;
  have = true;
}

// The mailbox in the game's work area (GET_RECEIVED_MAIL_NUM, FUN_14146d110: +0xC8CC the count; a mail received,
// FUN_14145f030: +0xC82C + 8 * i {u16 mail id, u8 flags: 1 received, 2 opened (counted by FUN_14146d330)}, at most
// 20).
static bool read_mail(core::UnreadMail& unread) {
  bool valid = false;
  return ue::known_build() && guarded([&] {
    uint8_t* g = screens::game_work();
    if (!g) return;
    int count = *(int32_t*)(g + 0xC8CC);
    if (count < 0 || count > (int)unread.size()) return;
    for (int i = 0; i < count; ++i) {
      uint8_t* slot = g + 0xC82C + i * 8;
      if (!(slot[2] & 2)) unread[i] = *(uint16_t*)slot;
    }
    valid = true;
  }) && valid;
}

// The field's mail key and icon both ask exe+0x11a7a60 (0x69ce3439). It checks the field type,
// script, input state and BIT 43. That bit alone stays on in the Dark Hour on 11/3. The operator
// also refuses the action during an encounter. Even if the key works, Fld_Utility_Main_Proc can
// show a message instead of OPEN_MAIL_MENU on any of the three flags below.
static bool mail_usable() {
  if (!ue::known_build() || !world::in_control() || screens::pause_top()) return false;
  static screens::Finder fields("FldManagerSubsystem"), enemies("FldEnemyManager");
  bool usable = false;
  return guarded([&] {
    UObject* field = fields.get();
    if (!field || get_bool(enemies.get(), "bBattle")) return;
    usable = screens::fn<bool (*)(UObject*)>(0x11a7a60)(field) &&
             !screens::game_bit(0x20000000 + 279) && !screens::game_bit(0x40000000 + 23) &&
             !screens::game_bit(0x20000000 + 572);
  }) && usable;
}

int unread_mail() {
  if (!mail_usable()) return -1;
  core::UnreadMail unread{};
  if (!read_mail(unread)) return -1;
  return (int)std::count_if(unread.begin(), unread.end(), [](auto id) { return id.has_value(); });
}

// The arrival runs before stats::tick. Read the inbox in both paths so an arrival can include
// a delivery from this frame, and neither can announce mail already opened or cleared.
bool take_new_mail() {
  static core::MailNotice notice;
  core::UnreadMail unread{};
  if (screens::loading() || !read_mail(unread)) { notice = {}; return false; }
  return notice.observe(unread) && notice.take(!poi::arrival_pending() && mail_usable());
}

// UGlobalWorkBpLib::GWorkGetMoney -- the wallet.
void money_told(int amount) { if (amount > 0) g_told_money = amount; }

int money() {
  Params p = party::gwork("GWorkGetMoney");
  return p.fn ? p.ret<int32_t>() : -1;
}

std::string describe() {
  Stats s;
  if (!read(s)) return {};
  std::string out;
  for (int i = 0; i < 3; ++i) out += std::format("{}{} {}", i ? ", " : "", strings::kSocialStats[i], rank_name(s, i));
  if (int m = money(); m >= 0) out += ". " + strings::count(m, strings::kYen);
  return out;
}

void install() {
  uintptr_t cs = scan::find("E8 ?? ?? ?? ?? 48 89 45 ?? 4C 8B E8 48 85 C0 0F 84 ?? ?? ?? ?? 8B 40 ??");
  if (cs) g_get_handle = (GetHandle_t)scan::rip(cs + 1);
  log::writef("stats: GetHeroParameterHandle={:#x}", g_get_handle ? (uintptr_t)g_get_handle - scan::exe_base() : 0);
  g_money_cmd = (flow::Command)flow::command("ADD_GET_ITEM_LIST_MONEY");
  log::writef("stats: ADD_GET_ITEM_LIST_MONEY={:#x}", g_money_cmd ? (uintptr_t)g_money_cmd - scan::exe_base() : 0);
  if (g_money_cmd) hooks::attach((void**)&g_money_cmd, (void*)&money_cmd_hook, "ADD_GET_ITEM_LIST_MONEY");
  struct { flow::Command* fn; void* hook; const char* name; } panel[] = {
      {&g_panel_open_cmd, (void*)&panel_open_hook, "CALL_MONEY_PANEL"},
      {&g_panel_close_cmd, (void*)&panel_close_hook, "CLOSE_MONEY_PANEL"},
      {&g_plan_cmd, (void*)&plan_hook, "SET_ADD_MONEY_PLANS"}};
  for (auto& p : panel)
    if ((*p.fn = (flow::Command)flow::command(p.name))) hooks::attach((void**)p.fn, p.hook, p.name);
  dev::route("/stats", [](const dev::Request&, int&) {
    return dev::on_game([] {
      Stats s;
      if (!read(s)) return std::string("no hero parameters\n");
      std::string o;
      for (int i = 0; i < 3; ++i) o += std::format("stat {} points {} level {}\n", i, s.points[i], s.level[i]);
      o += std::format("names table: {}\n", s.names ? full_name(s.names) : "null");
      if (s.names) for (auto& r : datatable_rows(s.names)) o += "  " + r.name + ": " + struct_string(datatable_struct(s.names), r.data, 1) + "\n";
      return o;
    });
  }, "the hero's social stats: points, ranks, rank-name table");
}
}  // namespace p3a::stats
