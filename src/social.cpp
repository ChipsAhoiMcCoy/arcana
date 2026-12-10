// Social links. Native only: UCommunityHandler +0x28 holds 25 pointers to per-link records {u16 arcana id, ...,
// progress* at +8: u16 rank, u16 points} (id 1 Fool .. 22 Aeon; measured 2026-10-27, points from rirurin's
// p3rpc.nativetypes CmmEntry). A link is reversed while story flag 0x1000003F + id is on (p3rpc.slplus
// CmmCheckReverse). The rank-up screens ("Thou hast established a new bond", "Rank 1 Fool, S.E.E.S.") are sprites:
// screens/rank_up.cpp reads the card's own rank and link and tells this module, which otherwise announces changes
// from this data. Names: DT_CommunityFormat_Name row "<id 2 digits><Japanese arcana>", CommunityName.
// Ranking up: UCommunityHandler +0xF0 CommunityEventDataAsset, +0x30 Tables[arcana] (0x30 each: NotRankUpTable,
// RankUpTable {s16 rank, s16 points, s16 major, s16 minor, s8 academics, charm, courage, u32 flags[4]} of 0x1C,
// LoverRankUpTable). A RankUpTable row is the event that reaches its rank: rank 1 carries the stats a link needs to
// begin (Empress Academics 6, Lovers Charm 6, Tower Courage 3), and the points (15-55) are per rank, the count
// starting over each time (read 2026-10-30). Story links (Fool, Death, Judgement) have no hangouts (2 NotRankUp rows).
#include "social.h"
#include "watch.h"
#include "core/strings.h"
#include "devserver.h"
#include "flow.h"
#include "gametext.h"
#include "hooks.h"
#include "log.h"
#include "msg.h"
#include "party.h"
#include "seh.h"
#include "screens/screen.h"
#include "speech.h"
#include "ue/scan.h"
#include <windows.h>
#include <algorithm>
#include <cstring>
#include <format>
#include <memory>

namespace p3a::social {
using namespace ue;

static UObject* handler() {
  static const int id = watch::want("CommunityHandler");
  return watch::get(id);
}

std::vector<Link> read() {
  std::vector<Link> out;
  UObject* h = handler();
  if (!h) return out;
  guarded([&] {
    auto** recs = (uint8_t**)((uint8_t*)h + 0x28);
    for (int i = 0; i < 25; ++i) {
      uint8_t* r = recs[i];
      if (!r) continue;
      // +8 points at the link's progress: u16 rank (Fool went 1 -> 2 after the first Tartarus visit; Magician became
      // 1 while +4 stayed 0 -- +4 is not "established"; 2026-10-27), then u16 points toward the next rank.
      uint16_t* prog = *(uint16_t**)(r + 8);
      int id = r[0], rank = prog ? prog[0] : 0, points = prog ? prog[1] : 0;
      if (id >= 1 && id <= 22) out.push_back(Link{id, rank, points});
    }
  });
  std::sort(out.begin(), out.end(), [](const Link& a, const Link& b) { return a.arcana < b.arcana; });
  return out;
}

std::string arcana_name(int id) { return id >= 1 && id <= 22 ? strings::kArcana[id].c_str() : std::to_string(id); }

int rank(int id) {
  for (auto& l : read()) if (l.arcana == id) return l.rank;
  return 0;
}

// Where a person is named before the player has formed their link (the field, town info), their arcana is not told:
// the player learns it when the link begins, as the game's own prompt shows it (the user's call, 2026-11-18).
std::string formed_arcana(int id) { return rank(id) > 0 ? arcana_name(id) : strings::kUnknownArcana.c_str(); }

bool reversed(int id) { return id >= 1 && id <= 22 && party::flag(0x1000003F + id); }

// A column of the arcana's row in DT_CommunityFormat_Name (rows "<id 2 digits><Japanese arcana>").
static std::string community_field(int id, const char* column) {
  UObject* t = gametext::table("DT_CommunityFormat_Name");
  if (!t) return {};
  std::string prefix = std::format("{:02}", id), out;
  for (auto& r : datatable_rows(t)) {
    if (r.name.rfind(prefix, 0) != 0) continue;
    FField* p = find_prop(datatable_struct(t), column);
    if (p) guarded([&] { out = value_string(p, r.data, 1); });
    break;
  }
  if (out.size() >= 2 && out.front() == '"') out = out.substr(1, out.size() - 2);
  return out == "None" ? std::string() : out;
}
// The link's partner as the game names it (CommunityName: "SEES", "Classmate", "Fuuka Yamagishi").
std::string partner(int id) { return community_field(id, "CommunityName"); }

// The person as the camp shows them: name A until the link is formed ("Jersey-Wearing Student"), B after
// ("Kazushi Miyamoto").
std::string person(int id) {
  std::string n = community_field(id, rank(id) > 0 ? "CampDispCommunityCharacterNameB" : "CampDispCommunityCharacterNameA");
  return n.empty() ? partner(id) : n;
}

// The field prompt over a Social Link partner shows their arcana and rank (AUIMiscCheckDraw: DT_UILayout_MiscCheck
// ARCANA_NAME, RANK): "Magician, rank 3" for the person of an established link, else "".
// The prompt itself shows no readiness; the mod adds it, as the town map's blue card shows it (the user's call,
// 2026-11-24).
std::string partner_rank(const std::string& name) { return arcana_rank(partner_arcana(name)); }

int community_arcana(const std::string& label) {
  if (label.empty()) return 0;
  for (auto& l : read())
    if (l.rank > 0 && partner(l.arcana) == label) return l.arcana;
  return 0;
}

std::string arcana_rank(int id) {
  if (!id) return {};
  for (auto& l : read())
    if (l.arcana == id) {
      std::string s = std::format("{}, {} {}", arcana_name(l.arcana), strings::kRank, l.rank >= 10 ? std::string(strings::kRankMax) : std::to_string(l.rank));
      if (reversed(l.arcana)) s += std::string(", ") + strings::kReversed;
      else if (ready(l)) s += std::string(", ") + strings::kReadyToRankUp;
      return s;
    }
  return {};
}

static std::string name_rank(int arcana, int rank) {
  std::string p = partner(arcana);
  std::string r = rank >= 10 ? strings::kRankMax.c_str() : std::to_string(rank);
  return std::format("{}{}, {} {}", arcana_name(arcana), p.empty() ? "" : " (" + p + ")", strings::kRank, r);
}

// The points the link needs for its next rank, or -1 when it ranks up through the story or is at MAX. The game's own
// test (exe+0x10b9160, "can rank up": the town map's blue card, CMM_CHK_LVUP's twin; read 2026-11-24): the arcana's
// LoverRankUpTable (+0x20) while the link is a romance (flags 0x10000150.. per arcana, BF_CmmuFlagSetting), else its
// RankUpTable (+0x10); the first row for the next rank, its flags not looked at.
static int lover_flag(int arcana) {
  switch (arcana) {
    case 3: return 0x10000150; case 4: return 0x10000151; case 7: return 0x10000152;
    case 9: return 0x10000153; case 12: return 0x10000154; case 22: return 0x10000155;
    default: return 0;
  }
}
static int points_needed(const Link& l) {
  if (l.rank < 1 || l.rank >= 10) return -1;
  UObject* h = handler();
  int need = -1;
  int lf = lover_flag(l.arcana);
  bool lover = lf && party::flag(lf);
  if (h) guarded([&] {
    UObject* a = *(UObject**)((uint8_t*)h + 0xF0);
    if (!a || !is_live(a)) return;
    auto* tables = (TArray<uint8_t>*)((uint8_t*)a + 0x30);
    if (!tables->data || l.arcana >= tables->num) return;
    uint8_t* t = tables->data + l.arcana * 0x30;
    if (((TArray<uint8_t>*)t)->num <= 2) return;   // a story link (Fool, Death, Judgement): no hangouts
    auto* rows = (TArray<uint8_t>*)(t + (lover ? 0x20 : 0x10));
    if (!rows->data || rows->num <= 0 || rows->num > 64) return;
    for (int i = 0; i < rows->num; ++i) {
      uint8_t* r = rows->data + i * 0x1C;
      if (*(int16_t*)r == l.rank + 1) { need = *(int16_t*)(r + 2); return; }
    }
  });
  return need;
}

// A link the game holds back (exe+0x10b94f0): a social stat or the story gates its next hangout. The town map draws
// its card grey, not blue, even with the points.
static bool locked(int arcana) {
  int f = 0;
  switch (arcana) {
    case 3: f = 0x100001a1; break; case 4: f = 0x100001b1; break; case 7: f = 0x100001e1; break;
    case 15: f = 0x10000261; break; case 16: f = 0x10000271; break; case 17: f = 0x10000281; break;
    case 18: f = 0x10000291; break; case 19: f = 0x100002a1; break; case 20: f = 0x100002b1; break;
  }
  if (f && party::flag(f)) return true;
  switch (arcana) {
    case 7: return party::flag(0x100001ee);
    case 9: return party::flag(0x10000208) || party::flag(0x1000020a);
    case 13: return party::flag(0x1000024f);
    case 16: return party::flag(0x1000027a);
    case 19: return party::flag(0x100002a8);
  }
  return false;
}

// Ready as the town map shows it (blue card): the points for the next rank, not reversed, not held back.
bool ready(const Link& l) {
  int need = points_needed(l);
  return need >= 0 && l.points >= need && !reversed(l.arcana) && !locked(l.arcana);
}

bool ready(int arcana) {
  for (auto& l : read()) if (l.arcana == arcana) return ready(l);
  return false;
}

int partner_arcana(const std::string& name) {
  if (name.empty()) return 0;
  // The camp names some partners by first name only ("Maiko", "Bebe"): those match the field label's first word. The
  // Old Couple's link names neither of them (their prompt gets nothing).
  // Looked for anywhere in the label: Japanese and Chinese write the family name first, with no space.
  for (auto& l : read())
    if (std::string p = l.rank > 0 ? person(l.arcana) : std::string();
        !p.empty() && (p == name || name.rfind(p + " (", 0) == 0 ||
                       (p.find(' ') == std::string::npos && name.find(p) != std::string::npos)))
      return l.arcana;
  return 0;
}

std::string describe(const Link& l) {
  std::string s = name_rank(l.arcana, l.rank);
  if (l.rank > 0 && reversed(l.arcana)) s += std::string(", ") + strings::kReversed;
  else if (ready(l)) s += std::string(", ") + strings::kReadyToRankUp;
  return s;
}

std::vector<std::string> summary_parts() {
  std::vector<std::string> links;
  for (auto& l : read()) if (l.rank > 0) links.push_back(describe(l));
  if (links.empty()) return {strings::kNoSocialLinks.c_str()};
  links.insert(links.begin(), std::format("{}: {}", strings::kSocialLinks, links.size()));
  return links;
}
std::string summary() {
  std::string out;
  for (auto& p : summary_parts()) out += (out.empty() ? "" : ". ") + p;
  return out;
}

static std::string g_last_change;

// The rank card comes from the flowscript command CMM_RANKUP(arcana, mode, 0) (every Social Link event calls it;
// mode 0 new link, 1 rank up, 2 MAX). Hooked: the link it names has its card coming in this conversation, and a rank
// change of that link (the data may move before or after the command) is the card's to speak.
static bool g_card_due[23] = {};
static int g_rankup_arcana = 0;      // the link of the last CMM_RANKUP: the card's when its own number is unreadable
static flow::Command g_rankup_cmd;
static int64_t rankup_hook(uint8_t* ctx) {
  int a = flow::int_arg(ctx);
  // The command runs every frame while its card is up (it waits on it): noted once.
  if (a >= 1 && a <= 22 && !g_card_due[a]) { g_card_due[a] = true; g_rankup_arcana = a; log::writef("social: CMM_RANKUP {}", arcana_name(a)); }
  return g_rankup_cmd(ctx);
}
static int g_prev[23] = {};          // rank per link at the last tick
static bool g_prev_rev[23] = {};

Card card(int arcana, int rank, int mode) {
  if (arcana < 1 || arcana > 22) arcana = g_rankup_arcana;
  if (arcana < 1 || arcana > 22)
    return {strings::kSocialLinkUp.c_str(), rank > 0 ? std::format("{} {}", strings::kRank.c_str(), rank) : strings::kSocialLinks.c_str()};
  g_card_due[arcana] = true;
  if (rank <= 0) rank = std::max(g_prev[arcana], 1);
  // The scripts show the reversal card (mode 3) before they set the reversed flag (CMM_RANKUP(a, 3), then
  // CMM_SET_REVERSE_POINT(a, 1)) and the recovery card (mode 4) after clearing it: the card's own mode says which.
  // The flag only when the mode is unknown (a reversal was read as a rank up, 2026-11-29).
  const char* what = mode == 3 ? strings::kSocialLinkReversed
                   : mode == 4 ? strings::kSocialLinkRestored
                   : mode >= 0 && mode <= 2 ? (rank == 1 ? strings::kNewSocialLink : rank >= 10 ? strings::kSocialLinkMaxed : strings::kSocialLinkUp)
                   : reversed(arcana) ? strings::kSocialLinkReversed
                   : g_prev_rev[arcana] ? strings::kSocialLinkRestored
                   : rank == 1 ? strings::kNewSocialLink
                   : rank >= 10 ? strings::kSocialLinkMaxed : strings::kSocialLinkUp;
  // The card names the arcana and rank; the partner as the camp's list names them ("Kenji Tomochika", not the
  // "Classmate" of the link's own record).
  std::string p = person(arcana);
  std::string r = rank >= 10 ? strings::kRankMax.c_str() : std::to_string(rank);
  return {what, std::format("{} {}{}, {} {}", arcana_name(arcana), strings::kSocialLink, p.empty() ? "" : ", " + p,
                            strings::kRank, r)};
}

namespace {
struct Pending { int arcana; std::string line; };
}
static std::vector<Pending> g_pending;

// A rank change or reversal waits for the conversation it happens in to end (no message window, no message session
// between windows, no rank card up); one whose card was called for is the card's and is dropped.
static void queue(int arcana, std::string line) {
  g_last_change = line;
  log::writef("social: {}", line);
  if (g_card_due[arcana]) return;
  g_pending.push_back(Pending{arcana, std::move(line)});
}

static void flush() {
  screens::Screen* cur = screens::current();
  bool card_up = cur && !strcmp(cur->id(), "rank_up");
  if (msg::current().blocking || msg::session_open() || card_up) return;
  for (auto& p : g_pending) if (!g_card_due[p.arcana]) speech::speak(p.line, speech::Callout);
  g_pending.clear();
  for (bool& d : g_card_due) d = false;   // the conversation is over: its cards have been shown
}

void tick() {
  static int prev_points[23] = {};
  static bool have = false;
  // A save loading is not news: the records that follow are a new baseline.
  if (screens::loading()) { have = false; g_pending.clear(); return; }
  auto links = read();
  if (links.empty()) { have = false; g_pending.clear(); return; }
  int cur[23] = {}, points[23] = {};
  bool rev[23] = {};
  for (auto& l : links) {
    cur[l.arcana] = l.rank; points[l.arcana] = l.points;
    if (l.rank > 0) rev[l.arcana] = reversed(l.arcana);
  }
  if (have) {
    for (int i = 1; i <= 22; ++i) {
      if (cur[i] > g_prev[i]) {
        log::writef("social: {} rank {} -> {} with {} of {} points (now {})", arcana_name(i), g_prev[i], cur[i], prev_points[i],
                    points_needed(Link{i, g_prev[i], prev_points[i]}), points[i]);
        queue(i, std::format("{}: {}", g_prev[i] == 0 ? strings::kNewSocialLink : strings::kSocialLinkUp, name_rank(i, cur[i])));
      } else if (cur[i] == g_prev[i] && cur[i] > 0 && points[i] > prev_points[i]) {
        // The notes over the partner's head after an answer: the points it earned. Said at once (it answers the choice).
        std::string line = std::format("{}: {}, {}", strings::kBondUp, arcana_name(i), strings::count(points[i] - prev_points[i], strings::kPoint, strings::kPoints));
        Link l{i, cur[i], points[i]};
        if (ready(l) && !ready(Link{i, cur[i], prev_points[i]})) line += std::string(", ") + strings::kReadyToRankUp;
        log::writef("social: {} (now {} of {})", line, points[i], points_needed(l));
        speech::speak(line, speech::Callout);
      }
      if (rev[i] != g_prev_rev[i] && cur[i] > 0 && cur[i] == g_prev[i])
        queue(i, std::format("{}: {}", rev[i] ? strings::kSocialLinkReversed : strings::kSocialLinkRestored, name_rank(i, cur[i])));
    }
  }
  memcpy(g_prev, cur, sizeof g_prev);
  memcpy(prev_points, points, sizeof prev_points);
  memcpy(g_prev_rev, rev, sizeof g_prev_rev);
  have = true;
  flush();
}

void install() {
  g_rankup_cmd = (flow::Command)flow::command("CMM_RANKUP");
  log::writef("social: CMM_RANKUP={:#x}", g_rankup_cmd ? (uintptr_t)g_rankup_cmd - scan::exe_base() : 0);
  if (g_rankup_cmd) hooks::attach((void**)&g_rankup_cmd, (void*)&rankup_hook, "CMM_RANKUP");
  dev::route("/social", [](const dev::Request& r, int&) {
    // ?partner=Kenji%20Tomochika: what the field prompt adds for that person
    std::string who = dev::arg(r, "partner");
    return dev::on_game([who] {
      std::string s = summary() + "\n";
      if (!who.empty()) s = std::format("partner '{}': '{}'\n", who, partner_rank(who)) + s;
      for (auto& l : read())
        if (l.rank > 0 || l.points > 0)
          s += std::format("{:2} {:<11} rank {:2} points {:3} of {:3}{}{} ({})\n", l.arcana, arcana_name(l.arcana), l.rank, l.points,
                           points_needed(l), reversed(l.arcana) ? " reversed" : "", ready(l) ? " ready" : "", person(l.arcana));
      if (!g_last_change.empty()) s += "last: " + g_last_change + "\n";
      return s;
    });
  }, "social links and ranks");
}
}  // namespace p3a::social
