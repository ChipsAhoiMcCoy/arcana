// Dev tools for checking screens fast (the dev server; docs/debug-http.md): open any modelled screen through the game's
// own commands and menus (/open, /open/list), walk the current menu and say what the mod would speak for every item,
// flagging empty, duplicate and placeholder text (/walk), show the screen's widget tree and drawn text beside what is
// spoken (/widgets), pick a menu item by its label (/menu/pick), and set story state (/dev/flag, /dev/count,
// /dev/event).
//
// Built only with P3A_DEV_TOOLS (CMake; off in release builds, which set P3A_VERSION). The routes exist only while the
// dev server runs (P3A_PORT, never a Steam launch), and the ones that change the game refuse the player's own game
// (a launch without P3A_NOFOCUS, p3.py play) unless asked with &player=1.
#include "devtools.h"
#if P3A_DEV_TOOLS
#include "core/walk_check.h"
#include "devserver.h"
#include "hooks.h"
#include "log.h"
#include "mod.h"
#include "msg.h"
#include "party.h"
#include "screens/menu.h"
#include "screens/screen.h"
#include "screens/umg.h"
#include "screens/util.h"
#include "bmdfile.h"
#include "seh.h"
#include "speech.h"
#include "textcap.h"
#include "ue/ue.h"
#include "world.h"
#include <windows.h>
#include <format>
#include <mutex>
#include <set>
#include <string>
#include <vector>

namespace p3a::devtools {
namespace {
using dev::Request;

bool player_game() { return !env_flag(L"P3A_NOFOCUS"); }
// The routes that change the game: refused in the player's game unless the request says &player=1.
bool refuse(const Request& r, int& status, std::string& out) {
  if (!player_game() || dev::arg(r, "player") == "1") return false;
  status = 403;
  out = "refused: this is the player's game (no P3A_NOFOCUS); add &player=1 to do it anyway\n";
  return true;
}

std::string screen_id() {
  return dev::on_game([] { auto* s = screens::current(); return std::string(s ? s->id() : ""); });
}

std::string focused() { return dev::on_game([] { return screens::menu::focused_id(); }); }

std::vector<std::string> speech_since(uint64_t cur) {
  std::vector<std::string> out;
  for (auto& [i, l] : speech::history().since(cur).first) out.push_back(l);
  return out;
}

std::string join(const std::vector<std::string>& v, const char* sep) {
  std::string out;
  for (auto& s : v) { if (!out.empty()) out += sep; out += s; }
  return out;
}

// ---- /walk ----

std::string walk_dry(bool tsv) {
  return dev::on_game([tsv] {
    auto* s = screens::current();
    std::string sid = s ? s->id() : "none";
    auto items = screens::menu::walk();
    if (items.empty()) {
      std::string d;
      if (s) guarded([&] { d = s->describe(); });
      return std::format("screen={} has no menu the mod navigates (a reader).\nreview key says: {}\n", sid,
                         d.empty() ? std::string("(nothing)") : d);
    }
    if (!tsv) return std::format("screen={}\n", sid) + core::format_walk(items);
    std::string out = "n\tstop\tregion\tkind\tfocused\tline\tflags\n";
    for (size_t i = 0; i < items.size(); ++i) {
      auto& it = items[i];
      out += std::format("{}\t{}\t{}\t{}\t{}\t{}\t{}\n", i + 1, it.stop, it.region,
                         it.has_value || it.adjusts ? "value" : it.activates ? "action" : "item", it.focused ? 1 : 0,
                         it.line, join(it.flags, "; "));
    }
    return out;
  });
}

// Presses Home, then Down until the focus stops moving, in every Tab-stop, and records what was spoken on each
// landing. Only moves: no Enter, no Left / Right (they change a value on a settings row). The focus is put back.
std::string walk_live(const Request& r, int& status) {
  int max = (int)dev::arg_int(r, "max", 120);
  struct Snap { std::vector<core::WalkItem> items; std::string focus; };
  auto snap = [] {
    Snap s;
    dev::on_game([&s] { s.items = screens::menu::walk(); s.focus = screens::menu::focused_id(); return std::string(); });
    return s;
  };
  Snap start = snap();
  if (start.items.empty()) return walk_dry(false);
  size_t start_index = 0;
  std::vector<std::string> stops;
  for (size_t i = 0; i < start.items.size(); ++i) {
    if (start.items[i].focused) start_index = i;
    if (stops.empty() || stops.back() != start.items[i].stop) {
      bool seen = false;
      for (auto& st : stops) if (st == start.items[i].stop) seen = true;
      if (!seen) stops.push_back(start.items[i].stop);
    }
  }
  std::string out = std::format("screen={} live walk: {} items in {} stop(s)\n", screen_id(), start.items.size(), stops.size());
  std::set<std::string> said;
  int steps = 0, flagged = 0;
  auto press = [&](const char* key) {
    uint64_t cur = speech::history().cursor();
    int st = 200;
    std::string res = dev::call(std::format("/key?k={}&settle=1", key), st);
    Snap now = snap();
    auto lines = speech_since(cur);
    std::string spoken = join(lines, " / ");
    return std::make_tuple(st, res, now, spoken);
  };
  for (size_t si = 0; si < stops.size() && steps < max; ++si) {
    if (si > 0) {
      auto [st, res, now, spoken] = press("tab");
      ++steps;
      if (st != 200) { out += std::format("tab: key not taken ({}): {}", st, res); break; }
    }
    auto [st0, res0, at, spoken0] = press("home");
    ++steps;
    out += std::format("-- stop {}\n", stops[si].empty() ? "(default)" : stops[si]);
    std::string last = at.focus, line = spoken0;
    std::set<std::string> visited;
    while (steps < max) {
      visited.insert(last);
      auto flags = core::text_flags(line);
      std::string dup = !line.empty() && !said.insert(core::loose(line)).second ? " duplicate line;" : "";
      if (!flags.empty() || !dup.empty()) ++flagged;
      out += std::format("  {}{}  [{}]{}{}\n", flags.empty() && dup.empty() ? "" : "! ", line.empty() ? "(silent)" : line, last,
                         flags.empty() ? "" : " FLAGS: " + join(flags, "; "), dup);
      auto [st, res, now, spoken] = press("down");
      ++steps;
      if (st != 200) { out += std::format("  down: key not taken ({}): {}", st, res); break; }
      if (now.focus == last || visited.count(now.focus)) break;   // the end of the list (an edge repeats) or a wrap
      last = now.focus;
      line = spoken;
    }
  }
  dev::on_game([start_index] { screens::menu::focus_index(start_index, false); return std::string(); });
  out += std::format("== {} key presses, {} flagged landings\n", steps, flagged);
  (void)status;
  return out;
}

// ---- /widgets ----

void tree(ue::UObject* w, std::string& out, int depth, std::vector<std::string>& texts) {
  using namespace ue;
  if (!w || depth > 40) return;
  bool vis = screens::umg::visible(w);
  std::string pad(depth * 2, ' ');
  std::string line = pad + name_of(class_of(w)) + " " + name_of(w);
  if (!vis) line += " (hidden)";
  if (is_a(w, "TextBlock") || is_a(w, "RichTextBlock")) {
    if (auto* t = field<FText>(w, "Text")) {
      std::string s = text(*t);
      line += " \"" + s + "\"";
      if (vis && !s.empty()) texts.push_back(s);
    }
  }
  out += line + "\n";
  if (!vis) return;
  if (is_a(w, "UserWidget")) {
    if (UObject* t = get<UObject*>(w, "WidgetTree")) tree(get<UObject*>(t, "RootWidget"), out, depth + 1, texts);
    return;
  }
  if (auto* slots = field<TArray<UObject*>>(w, "Slots"))
    for (int i = 0; i < slots->num; ++i) tree(get<UObject*>(slots->data[i], "Content"), out, depth + 1, texts);
}

std::string widgets(const Request& r) {
  bool full = dev::arg(r, "tree") == "1";
  int lines = (int)dev::arg_int(r, "speech", 30);
  uint64_t cur = speech::history().cursor();
  std::vector<std::string> recent = speech_since(cur > (uint64_t)lines ? cur - lines : 0);
  return dev::on_game([full, recent] {
    using namespace ue;
    std::string out, trees;
    std::vector<std::string> shown;
    // One scan of the object table per request: a dev route, never a tick (a scan costs about 1 ms).
    int roots = 0;
    for (UObject* w : find_all("UserWidget")) {
      bool top = false;
      guarded([&] { top = screens::umg::in_viewport(w); });
      if (!top) continue;
      ++roots;
      std::vector<std::string> texts;
      std::string t;
      guarded([&] { tree(w, t, 1, texts); });
      out += std::format("== widget {} ({}): {} text(s)\n", name_of(w), name_of(class_of(w)), texts.size());
      if (full) trees += t;
      for (auto& s : texts) { out += "  shown: " + s + "\n"; shown.push_back(s); }
    }
    if (!roots) out += "== no UMG widget in the viewport\n";
    auto drawn = textcap::snapshot(2);
    out += std::format("== drawn this frame (native font): {}\n", drawn.size());
    for (auto& d : drawn) { out += std::format("  drawn ({:.0f},{:.0f}): {}\n", d.x, d.y, d.text); shown.push_back(d.text); }
    // What the mod would say here: the whole menu walk, the focused item's details, the message window, the last lines.
    std::vector<std::string> spoken = recent;
    for (auto& it : screens::menu::walk()) spoken.push_back(it.line);
    if (auto* s = screens::current()) { std::string d; guarded([&] { d = s->describe(); }); spoken.push_back(d); }
    auto miss = core::unspoken(shown, spoken);
    out += std::format("== shown but not in any spoken line: {}\n", miss.size());
    for (auto& m : miss) out += "  ! " + m + "\n";
    if (full) out += "== trees\n" + trees;
    return out;
  });
}

// ---- /open ----

// A screen reachable by the game's own commands or menus. `from`: the state it starts from (field: exploring, no
// menu; camp: from the field through the camp menu; title: the title's boot screens or menu; any). Steps, "|"
// separated: field:major,minor (CALL_FIELD there, then wait until it settles), flow:CMD:a,b (a flowscript command,
// /flow/run), key:k1,k2 (settled keys), pick:Label (focus a menu item by label and press Enter), wait:screen_id
// (message pages on the way are advanced), route:/path?query. {id} and {tab} come from the request. `back`: steps
// /close runs once the screen is closed and the field is not back (a shop's script returns to its door with a
// CALL_FIELD the dev call never runs: without it the game stays between fields).
struct Target { const char* name; const char* from; const char* steps; const char* note; const char* back = ""; };
constexpr Target kTargets[] = {
  {"camp", "field", "key:tab|wait:camp", "the camp menu"},
  {"camp_skill", "field", "key:tab|wait:camp|pick:Skill|wait:camp_skill", ""},
  {"camp_item", "field", "key:tab|wait:camp|pick:Item|wait:camp_item", ""},
  {"camp_equip", "field", "key:tab|wait:camp|pick:Equip|wait:camp_equip", ""},
  {"camp_persona", "field", "key:tab|wait:camp|pick:Persona|wait:camp_persona", ""},
  {"camp_stats", "field", "key:tab|wait:camp|pick:Stats|wait:camp_stats", ""},
  {"camp_quest", "field", "key:tab|wait:camp|pick:Quest|wait:camp_quest", ""},
  {"camp_social", "field", "key:tab|wait:camp|pick:Social Link|wait:camp_social", ""},
  {"camp_calendar", "field", "key:tab|wait:camp|pick:Calendar|wait:camp_calendar", ""},
  {"camp_system", "field", "key:tab|wait:camp|pick:System|wait:camp_system", ""},
  {"config", "field", "key:tab|wait:camp|pick:System|wait:camp_system|pick:Config|wait:config|tab:{tab}",
   "&tab=Sound|Keyboard|... enters that tab (a label on the tab list)"},
  {"tutorial_list", "field", "key:tab|wait:camp|pick:System|wait:camp_system|pick:Tutorial|wait:tutorial_list", ""},
  {"dictionary", "field", "key:tab|wait:camp|pick:System|wait:camp_system|pick:Dictionary|wait:dictionary", ""},
  {"save_list", "field", "key:tab|wait:camp|pick:System|wait:camp_system|pick:Save Data|wait:save_load",
   "the save list only: never confirm a slot (the player's saves)"},
  {"load_list", "field", "key:tab|wait:camp|pick:System|wait:camp_system|pick:Load Data|wait:save_load", ""},
  {"title_menu", "title", "route:/title/skip?to=menu|wait:title_menu", "from a fresh launch's boot screens"},
  {"title_load", "title", "route:/title/skip?to=load|wait:save_load", "from a fresh launch's boot screens"},
  {"calendar", "field", "flow:CALL_CAMP_CALENDAR:|wait:camp_calendar", "the dorm room's calendar"},
  {"mail", "field", "flow:OPEN_MAIL_MENU:|wait:mail", ""},
  {"town_map", "field", "flow:CALL_LMAP:0|wait:town_map", "the area map (outside Tartarus)"},
  {"velvet", "field", "field:103,101|flow:CALL_VELVET_ROOM_LV:|wait:velvet",
   "the Velvet Room's menu, from Paulownia Mall (its door's script; called from the dorm it crashed the game)",
   "field:103,101,3001"},
  {"velvet_requests", "field", "field:103,101|flow:CALL_VELVET_REQUEST:|wait:camp_quest", "Elizabeth's requests at her counter"},
  {"missing_persons", "field", "field:103,101|flow:CALL_DISAPPEAR_LIST:|wait:camp_quest", "the police board"},
  {"weapon_shop", "field", "field:103,101|flow:CALL_WEAPON_SHOP_LV:|wait:shop", "from Paulownia Mall", "field:103,101,1005"},
  {"item_shop", "field", "field:103,101|flow:CALL_ITEM_SHOP_LV:|wait:shop", "from Paulownia Mall", "field:103,101,1008"},
  {"antique_shop", "field", "field:103,101|flow:CALL_ANTIQUE_SHOP_LV:|wait:shop", "from Paulownia Mall", "field:103,101,1007"},
  {"social_link", "field", "flow:CMM_CALL_CONF_COMMUNITY:{id},0|wait:camp_social_details",
   "&id=arcana id (as the Social Link scripts pass it)"},
  {"tutorial", "field", "flow:CALL_TUTORIAL:2,{id}", "&id=tutorial id (scripts use 33, 36, 38); the page reads as messages"},
  {"dictionary_term", "field", "flow:CALL_DICTIONARY:{id}", "&id=term id (scripts use 50)"},
  {"name_entry", "field", "flow:CALL_NAME_ENTRY:|wait:name_entry", "the contract's name entry"},
  {"get_item", "field", "flow:ADD_GET_ITEM_LIST:{id},1|flow:OPEN_GET_ITEM:|wait:get_item", "&id=item id (0x4033 a Megidolaon Gem)"},
  {"money_panel", "field", "flow:CALL_MONEY_PANEL:", "the money panel"},
  {"picture", "field", "flow:OPEN_PICTURE:{id},1", "&id=picture id; /picture?close=1 closes it"},
  {"credits", "any", "flow:CALL_STAFFROLL:|wait:credits", "long: the staff roll"},
  {"battle", "field", "flow:CALL_FIELDBATTLE:{id}|wait:battle",
   "&id=encounter (1 a weak one); never on a Tartarus floor (crashed at the results); relaunch between bare battles"},
};

const Target* target(const std::string& name) {
  for (auto& t : kTargets) if (name == t.name) return &t;
  return nullptr;
}

std::string replace_all(std::string s, const std::string& a, const std::string& b) {
  for (size_t p = 0; (p = s.find(a, p)) != std::string::npos; p += b.size()) s.replace(p, a.size(), b);
  return s;
}

// The state a target starts from, now: "field", "title", or the current screen's id.
std::string where() {
  return dev::on_game([] {
    auto* s = screens::current();
    if (s) {
      std::string id = s->id();
      if (id == "title" || id == "title_menu" || id == "movie") return std::string("title");
      return id;
    }
    if (msg::current().open) return std::string("message");
    return std::string(world::exploring() ? "field" : "busy");
  });
}

// Focuses the current menu's item whose label is `label` (else the first that contains it) and, with `enter`, presses
// Enter once the focus is there. Returns "" or the reason it could not.
std::string pick(const std::string& label, bool enter) {
  int idx = -1;
  std::string sid, choices;
  for (int attempt = 0; attempt < 40 && idx < 0; ++attempt) {
    auto items = std::vector<core::WalkItem>{};
    dev::on_game([&] { items = screens::menu::walk(); auto* s = screens::current(); sid = s ? s->id() : "none"; return std::string(); });
    choices.clear();
    std::string want = core::loose(label);
    for (size_t i = 0; i < items.size(); ++i) {
      std::string l = core::loose(items[i].label);
      choices += items[i].label + "; ";
      if (l == want) { idx = (int)i; break; }
      if (idx < 0 && l.find(want) != std::string::npos) idx = (int)i;   // keep looking for an exact match
    }
    if (idx < 0) Sleep(50);   // the menu may still be building its list
  }
  if (idx < 0) return std::format("no item \"{}\" on {} (items: {})", label, sid, choices);
  dev::on_game([idx] { screens::menu::focus_index((size_t)idx, true); return std::string(); });
  if (!enter) return {};
  // The menu drives the game's cursor to the focus; a settled Enter waits until the game took the move and takes OK.
  std::string want_id;
  dev::on_game([&] { auto it = screens::menu::walk(); if (idx < (int)it.size()) want_id = it[idx].id; return std::string(); });
  for (int i = 0; i < 100 && focused() != want_id; ++i) Sleep(20);
  int st = 200;
  std::string res = dev::call("/key?k=enter&settle=1", st);
  if (st != 200) return std::format("Enter not taken ({}): {}", st, res);
  return {};
}

// The last opened target's way back (Target::back), run by /close.
std::mutex g_back_mu;
std::string g_back;

// Runs "|"-separated steps (Target). Returns "" or the failed step's reason; `out` gets each step's outcome.
std::string run_steps(const std::string& steps, double secs, std::string& out) {
  ULONGLONG t0 = GetTickCount64();
  size_t s = 0;
  while (s <= steps.size()) {
    size_t e = steps.find('|', s); if (e == std::string::npos) e = steps.size();
    std::string step = steps.substr(s, e - s);
    s = e + 1;
    if (step.empty()) continue;
    size_t c = step.find(':');
    std::string op = step.substr(0, c), arg = c == std::string::npos ? "" : step.substr(c + 1);
    std::string err;
    if (op == "key") {
      int st = 200;
      std::string res = dev::call("/key?k=" + arg + "&settle=1", st);
      if (st != 200) err = std::format("key {} not taken ({}): {}", arg, st, res);
    } else if (op == "flow") {
      size_t c2 = arg.find(':');
      std::string cmd = arg.substr(0, c2), args = c2 == std::string::npos ? "" : arg.substr(c2 + 1);
      int st = 200;
      std::string res = dev::call("/flow/run?cmd=" + cmd + (args.empty() ? "" : "&args=" + args), st);
      out += std::format("  flow {}({}): {}", cmd, args, res);
      if (st != 200) err = std::format("flow {} failed ({})", cmd, st);
    } else if (op == "route") {
      int st = 200;
      std::string res = dev::call(arg, st);
      out += "  " + arg + ": " + res;
      if (st != 200) err = std::format("{} answered {}", arg, st);
    } else if (op == "field") {
      // Go to the field the command's own script runs in (CALL_VELVET_ROOM_LV called from the dorm crashed the game),
      // the way p3.py's field() does: only from a settled field (a CALL_FIELD during a field's init script crashed
      // it), then wait until the change is taken, then until the new field has settled with its own ids.
      size_t c2 = arg.find(','), c3 = arg.find(',', c2 + 1);
      std::string major = arg.substr(0, c2), minor = arg.substr(c2 + 1, c3 == std::string::npos ? std::string::npos : c3 - c2 - 1);
      std::string entry = c3 == std::string::npos ? "1" : arg.substr(c3 + 1);
      auto ready = [] { int st2 = 200; return dev::call("/area/ready", st2).starts_with("ready"); };
      auto until = [&](auto cond, int secs_max) {
        ULONGLONG s0 = GetTickCount64();
        while (!cond()) { if (GetTickCount64() - s0 > (ULONGLONG)secs_max * 1000) return false; Sleep(100); }
        return true;
      };
      int st2 = 200;
      if (entry == "1" && dev::call("/area", st2).starts_with(std::format("ids {} {} ", major, minor))) {
        out += "  already in " + arg + "\n";
      } else if (!until(ready, 10)) {
        err = "the field has not settled (a scene or a choice is running): finish it first";
      } else {
        int st = 200;
        std::string res = dev::call(std::format("/area/goto?major={}&minor={}&entry={}", major, minor, entry), st);
        out += "  goto " + arg + ": " + res;
        if (st != 200 || !res.starts_with("CALL_FIELD(")) err = "the field change was refused";
        else if (!until([&] { return !ready(); }, 10)) err = "the field change was not taken";
        else if (!until([&] { int s = 200; return ready() && dev::call("/area", s).starts_with(std::format("ids {} {} ", major, minor)) &&
                                   where() == "field"; }, 60))
          err = std::format("the field {} did not settle (now {})", arg, where());
      }
    } else if (op == "pick") {
      err = pick(arg, true);
    } else if (op == "tab") {
      if (!arg.empty()) err = pick(arg, true);
    } else if (op == "wait") {
      // Message pages on the way (a shop's first-visit description) are advanced, as p3.py's flows do; a choice is not.
      double left = secs - (GetTickCount64() - t0) / 1000.0;
      ULONGLONG w0 = GetTickCount64(), limit = (ULONGLONG)((left > 10 ? left : 10) * 1000);
      std::string seen;
      while ((seen = screen_id()) != arg && GetTickCount64() - w0 < limit) {
        if (seen.empty() && where() == "message") {
          int st = 200;
          dev::call("/key?k=enter&ms=120", st);
          out += "  advanced a message page\n";
          Sleep(300);
        } else {
          Sleep(50);
        }
      }
      if (seen != arg) err = std::format("waited for {}, the game is at {}", arg, seen.empty() ? where() : seen);
    }
    out += std::format("  {} {}\n", err.empty() ? "ok" : "FAILED", step);
    if (!err.empty()) return err;
  }
  return {};
}

// Until the field takes input again (at most `max` presses): Escape on a screen, Enter on a message page (a shop's
// goodbye), and once the game sits with no field, screen or message (a shop's script would have gone back to its
// door), the last opened target's way back. Answers where the game ended up.
std::string close_all(int max) {
  std::string out, at;
  int busy_polls = 0;
  for (int i = 0; i < max;) {
    at = where();
    if (at == "field" || at == "title" || at == "battle") break;
    if (at == "busy") {
      // A screen's own closing (a fade) passes by itself: give it a few seconds before the way back.
      if (++busy_polls < 40) { Sleep(100); continue; }
      std::string back;
      { std::lock_guard lk(g_back_mu); back = g_back; }
      if (back.empty()) break;
      std::string err = run_steps(back, 60, out);
      if (!err.empty()) return out + "way back failed: " + err + "\n";
      { std::lock_guard lk(g_back_mu); g_back.clear(); }
      busy_polls = 0;
      ++i;
      continue;
    }
    busy_polls = 0;
    int st = 200;
    if (at == "message") dev::call("/key?k=enter&ms=120", st), Sleep(300);
    else dev::call("/key?k=escape&settle=1&timeout=4", st);
    out += std::format("{} on {} ({})\n", at == "message" ? "enter" : "escape", at, st);
    ++i;
  }
  if (at == "field") { std::lock_guard lk(g_back_mu); g_back.clear(); return out + "field\n"; }
  return out + "stopped at " + at + (at == "busy" ? " (no field and no way back known: /open?screen=... then /close, or p3.py up)" : "") + "\n";
}

std::string open(const Request& r, int& status) {
  std::string name = dev::arg(r, "screen");
  const Target* t = target(name);
  if (!t) { status = 404; return std::format("no target \"{}\" (see /open/list)\n", name); }
  std::string out;
  if (refuse(r, status, out)) return out;
  std::string from = where();
  std::string need = t->from;
  if (need != "any" && from != need) {
    status = 409;
    return std::format("{} opens from {}, the game is at {} (/close first; /screen says where)\n", name, need, from);
  }
  std::string steps = replace_all(replace_all(t->steps, "{id}", dev::arg(r, "id", "1")), "{tab}", dev::arg(r, "tab"));
  ULONGLONG t0 = GetTickCount64();
  { std::lock_guard lk(g_back_mu); g_back = t->back; }
  std::string err = run_steps(steps, dev::arg_num(r, "timeout", 15), out);
  if (!err.empty()) { status = 500; return out + "  " + err + "\n"; }
  return std::format("opened {} in {} ms, screen={}\n", name, GetTickCount64() - t0, screen_id()) + out;
}

std::string list() {
  std::string out = "screen  from  note  (steps)\n";
  for (auto& t : kTargets) out += std::format("{}  {}  {}  ({})\n", t.name, t.from, t.note, t.steps);
  out += std::format("now at: {}\n", where());
  return out;
}

// ---- story state ----
std::string flow_run(const std::string& cmd, const std::string& args) {
  int st = 200;
  return dev::call("/flow/run?cmd=" + cmd + "&args=" + args, st);
}
}  // namespace

void install() {
  dev::route("/walk", [](const Request& r, int& status) {
    if (dev::arg(r, "live") == "1") {
      std::string out;
      if (refuse(r, status, out)) return out;
      return walk_live(r, status);
    }
    return walk_dry(dev::arg(r, "format") == "tsv");
  }, "[?format=tsv] every item of the current menu as the mod reads it, flagged (empty, duplicate, placeholder, raw id); "
     "?live=1[&max=120] presses Home and Down through every stop and records what was really spoken (dev)");
  dev::route("/widgets", [](const Request& r, int&) { return widgets(r); },
             "[?tree=1&speech=30] the screen's UMG widgets and drawn text, and what is shown but in no spoken line (dev)");
  dev::route("/open", [](const Request& r, int& status) { return open(r, status); },
             "?screen=NAME[&tab=X&id=N&timeout=15] open a screen through the game's own commands and menus (/open/list) (dev)");
  dev::route("/open/list", [](const Request&, int&) { return list(); }, "every /open target, where it starts from, and where the game is now");
  dev::route("/close", [](const Request& r, int& status) {
    std::string out;
    if (refuse(r, status, out)) return out;
    return close_all((int)dev::arg_int(r, "max", 16));
  }, "[?max=16] press Escape until the menus and messages are gone and the field takes input (dev)");
  dev::route("/menu/pick", [](const Request& r, int& status) {
    std::string out;
    if (dev::arg(r, "enter") == "1" && refuse(r, status, out)) return out;
    std::string err = pick(dev::arg(r, "label"), dev::arg(r, "enter") == "1");
    if (!err.empty()) status = 404;
    return (err.empty() ? std::string("ok, focus ") + screens::menu::focused_id() : err) + "\n";
  }, "?label=Text[&enter=1] focus the current menu's item with that label (and confirm it) (dev)");
  dev::route("/dev/flag", [](const Request& r, int& status) {
    std::string out, id = dev::arg(r, "id"), v = dev::arg(r, "v");
    if (id.empty()) { status = 400; return std::string("?id=0x20000062[&v=0|1]\n"); }
    if (!v.empty()) {
      if (refuse(r, status, out)) return out;
      out += flow_run(v == "0" ? "BIT_OFF" : "BIT_ON", id);
    }
    int n = (int)core::parse_int(id);
    return out + dev::on_game([n] { return std::format("flag {:#x} = {}\n", n, party::flag(n) ? 1 : 0); });
  }, "?id=N[&v=0|1] read or set a story flag (BIT_ON / BIT_OFF) (dev)");
  dev::route("/dev/count", [](const Request& r, int& status) {
    std::string out, id = dev::arg(r, "id"), v = dev::arg(r, "v");
    if (id.empty()) { status = 400; return std::string("?id=N[&v=value]\n"); }
    if (!v.empty()) {
      if (refuse(r, status, out)) return out;
      out += flow_run("SET_COUNT", id + "," + v);
    }
    return out + flow_run("GET_COUNT", id);
  }, "?id=N[&v=value] read or set a story counter (SET_COUNT / GET_COUNT) (dev)");
  // Spawn any actor class the game has loaded (GameplayStatics' deferred spawn, as ad_test.cpp spawns a movie player):
  // a screen's own actor without the situation that makes it (a DLC dialog, an online indicator), to hear its reader.
  dev::route("/dev/spawn", [](const Request& r, int& status) {
    std::string out;
    if (refuse(r, status, out)) return out;
    std::string cls_name = dev::arg(r, "class");
    return dev::on_game([cls_name, &status] {
      using namespace ue;
      UClass* cls = find_class(cls_name);
      UObject* gs = find_object("/Script/Engine.Default__GameplayStatics");
      UFunction* begin = gs ? find_function(class_of(gs), "BeginDeferredActorSpawnFromClass") : nullptr;
      UFunction* finish = gs ? find_function(class_of(gs), "FinishSpawningActor") : nullptr;
      if (!cls || !begin || !finish) { status = 404; return std::format("no class {} (or no spawn functions)\n", cls_name); }
      float xf[12] = {0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 1, 0};   // FTransform: identity rotation, origin, unit scale
      Params p(begin);
      p.set<UObject*>("WorldContextObject", gworld());
      p.set<UObject*>("ActorClass", (UObject*)cls);
      if (auto* t = p.at<float>("SpawnTransform")) memcpy(t, xf, sizeof xf);
      p.set<uint8_t>("CollisionHandlingOverride", 1);   // AlwaysSpawn
      call(gs, p);
      UObject* a = p.ret<UObject*>();
      if (!a) { status = 500; return std::string("spawn failed\n"); }
      Params q(finish);
      q.set<UObject*>("Actor", a);
      if (auto* t = q.at<float>("SpawnTransform")) memcpy(t, xf, sizeof xf);
      call(gs, q);
      return std::format("spawned {} {}\n", name_of(a), full_name(a));
    });
  }, "?class=Name spawn an actor of that class (/dev/destroy?class=Name removes them) (dev)");
  // Build one page of a loaded message file the way the game's UI does: the page wrapper over the file's buffer
  // (FUN_1412497a0, as its callers pass a UBmdAsset's buffer) and FBmdPage::CreateBmdPage (exe+0x1249820, the function
  // bmdpages.cpp hooks), so readers that wait for a file's pages (screens/addcontent.cpp) can be heard without the
  // situation that builds them. This build's addresses only.
  dev::route("/dev/bmdpage", [](const Request& r, int& status) {
    std::string out;
    if (refuse(r, status, out)) return out;
    std::string name = dev::arg(r, "name");
    int dialog = (int)dev::arg_int(r, "dialog", 0), page = (int)dev::arg_int(r, "page", 0);
    return dev::on_game([name, dialog, page, &status] {
      if (!ue::known_build()) { status = 409; return std::string("another build of the game\n"); }
      const void* buf = bmdfile::buffer(name.c_str());
      if (!buf) { status = 404; return std::format("{} is not loaded\n", name); }
      void* made = nullptr;
      bool ok = guarded([&] {
        void* wrapper = screens::fn<void* (*)(const void*)>(0x12497a0)(buf);
        made = wrapper ? screens::fn<void* (*)(void*, int, int, uint32_t)>(0x1249820)(wrapper, dialog, page, 0) : nullptr;
      });
      return std::format("{} dialog {} page {}: {}\n", name, dialog, page, !ok ? "faulted" : made ? "built" : "not built");
    });
  }, "?name=BMD_xxx&dialog=N[&page=0] build a page of a loaded message file as the game's UI does (dev)");
  // The controller-disconnected notice, as a pad dropping shows it: FUN_141241ea0(_, false) takes system text 9003
  // and opens the UMG dialog with it (FUN_1415670d0). Any key closes it, as in the game. This build's address.
  dev::route("/dev/disconnect", [](const Request& r, int& status) {
    std::string out;
    if (refuse(r, status, out)) return out;
    return dev::on_game([&status] {
      if (!ue::known_build()) { status = 409; return std::string("another build of the game\n"); }
      bool ok = guarded([] { screens::fn<void (*)(void*, char)>(0x1241ea0)(nullptr, 0); });
      return std::string(ok ? "shown\n" : "faulted\n");
    });
  }, "show the controller-disconnected notice as the game does (dev)");
  // New Game from clear data (AUIDataInheritanceActor): FUN_1413b75e0(0) spawns it and runs its setup, as the title's
  // New Game does when a clear save exists. A list of saves to carry over from: nothing is written unless one is
  // picked. This build's address.
  dev::route("/dev/inherit", [](const Request& r, int& status) {
    std::string out;
    if (refuse(r, status, out)) return out;
    return dev::on_game([&status] {
      if (!ue::known_build()) { status = 409; return std::string("another build of the game\n"); }
      void* a = nullptr;
      bool ok = guarded([&] { a = screens::fn<void* (*)(uint8_t)>(0x13b75e0)(0); });
      return std::string(!ok ? "faulted\n" : a ? "opened\n" : "not opened\n");
    });
  }, "open the New Game from clear data screen as the title does (dev)");
  dev::route("/dev/destroy", [](const Request& r, int& status) {
    std::string out;
    if (refuse(r, status, out)) return out;
    std::string cls_name = dev::arg(r, "class");
    return dev::on_game([cls_name] {
      using namespace ue;
      int n = 0;
      for (UObject* a : find_all(cls_name)) { guarded([&] { call_ret<bool>(a, "K2_DestroyActor"); }); ++n; }
      return std::format("destroyed {}\n", n);
    });
  }, "?class=Name destroy every actor of that class (dev)");
  dev::route("/dev/event", [](const Request& r, int& status) {
    std::string out;
    if (refuse(r, status, out)) return out;
    std::string major = dev::arg(r, "major"), minor = dev::arg(r, "minor");
    if (major.empty() || minor.empty()) { status = 400; return std::string("?major=N&minor=N[&cmm=1]\n"); }
    return flow_run(dev::arg(r, "cmm") == "1" ? "CALL_EVENT_CMM" : "CALL_EVENT", major + "," + minor);
  }, "?major=N&minor=N[&cmm=1] play an event scene by id (CALL_EVENT / CALL_EVENT_CMM); start from a settled field (dev)");
  log::writef("devtools: on ({} /open targets)", std::size(kTargets));
}
}  // namespace p3a::devtools
#else
namespace p3a::devtools {
void install() {}
}  // namespace p3a::devtools
#endif
