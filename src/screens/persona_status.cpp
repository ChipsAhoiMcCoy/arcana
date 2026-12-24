// The game's plain Persona status page: APersonaStatus stays after it closes; +0x528 is 1 while it is shown (2 once
// closed; measured 2026-10-28; persona::status_page_up). The page is sprites: it is read from the entry it shows
// (persona::shown_status) with the game's affinity table. Q and E switch Personas. The camp's Persona list reads the
// same page for its own rows (build_status_page) and keeps the game's F / X from opening this one over it.
#include "screens/menu.h"
#include "screens/util.h"
#include "screens/persona_status.h"
#include "core/strings.h"
#include "core/text_clean.h"
#include "bmdfile.h"
#include "persona.h"
#include <cctype>
#include <format>

namespace p3a::screens {
using namespace ue;

// APersonaStatus +0x470 is shared by relearning and inheritance. Both sequences
// (exe+0x1513af0 and +0x1516980) confirm the visible row plus the scroll offset.
core::PersonaSkillList persona_skill_list(UObject* page) {
  if (!page || !ue::known_build()) return {};
  auto* p = (uint8_t*)page;
  auto& list = *(TArray<core::PersonaSkillChoice>*)(p + 0x470);
  if (!list.data || list.num <= 0 || list.num > 64 || list.num > list.max) return {};
  return {list.data, list.num, i32(p, 0x484), i32(p, 0x488)};
}

bool select_persona_skill(UObject* page, int i) {
  auto list = persona_skill_list(page);
  if (i < 0 || i >= list.count) return false;
  int top = list.top_for(i);
  cursor_sound();
  // The game's move updates both fields and restarts the highlight slide.
  ((void (*)(void*, int, int))(scan::exe_base() + 0x14c9c70))(page, top, i - top);
  return true;
}

std::string persona_skill_label(core::PersonaSkillChoice choice) {
  std::string name = persona::skill_name(choice.id), cost = choice.cost();
  if (cost.empty() && persona::skill_passive(choice.id)) cost = strings::kPassive;
  return cost.empty() ? name : name + ", " + cost;
}

// A Persona status page as lines to move through (one stop, "ps.<id>"), in sections (menu.h: the arrows walk every
// line top to bottom, Tab / Shift+Tab or a trigger press jump to a section and say its title): the name (after `lead`,
// "Result") with the `bonus` line if any and the EXP to the next level; the stats, one per line; each skill (its cost;
// its description after the position and on the review key); the skills it learns later; its affinities, one line
// per element, normal ones included ("Fire: weak", "Slash: normal").
// `before` (a level up): each stat says what it gained, each skill it did not have says "new".
// `name_item` (the camp's list, a game_item at `name_id`) replaces the name line.
ui::ControlId status_name_id(int persona) { return ui::ControlId::structural(std::format("ps.{}.name", persona)); }

void build_status_page(ui::GraphBuilder& b, const uint8_t* e, const std::string& lead, const std::string& bonus,
                       const uint8_t* before, const ui::ControlId* name_id, ui::NodeVtablePtr name_item,
                       const std::vector<std::pair<int, int>>* changes) {
  using M = MenuScreen;
  int id = e ? *(uint16_t*)(e + 2) : 0;
  if (!id || persona::name(id).empty()) return;
  std::string k = std::format("ps.{}", id);
  int level = *(uint16_t*)(e + 4);
  b.begin_stop(k);
  b.set_region(k + ".top");
  std::string name = persona::describe(id, level);
  if (!lead.empty()) name = lead + (lead.back() == '!' || lead.back() == '?' ? " " : ": ") + name;
  // A list row standing in for the name (the camp's Persona list) has no "ps." key: it carries the look itself.
  if (name_id && name_item) { M::look_persona(name_item, id); b.add_item(*name_id, name_item); }
  else b.add_item(ui::ControlId::structural(k + ".name"), M::item([name] { return name; }));
  if (!bonus.empty()) b.add_item(ui::ControlId::structural(k + ".bonus"), M::item([bonus] { return bonus; }));
  if (int next = persona::exp_to_next(e); next >= 0) {
    std::string l = std::format("{} {}", next, strings::kExpToNext);
    b.add_item(ui::ControlId::structural(k + ".exp"), M::item([l] { return l; }));
  }
  b.set_region(k + ".stats");
  b.push_context(strings::kStatsTitle.c_str());
  for (int i = 0; i < 5; ++i) {
    int v = persona::stat_total(e, i), up = before ? v - persona::stat_total(before, i) : 0;
    std::string l = std::format("{} {}", strings::kStatNames[i], v);
    if (up > 0) l += ", " + strings::fmt(strings::kUpByFmt, up);
    b.add_item(ui::ControlId::structural(std::format("{}.stat{}", k, i)), M::item([l] { return l; }));
  }
  b.pop_context();
  b.set_region(k + ".skills");
  b.push_context(strings::kSkills.c_str());
  for (int i = 0; i < 8; ++i) {
    int sid = *(uint16_t*)(e + 0xC + i * 2);
    if (!sid) continue;
    std::string l = persona::skill_name(sid), cost = persona::skill_tag(sid, e);
    if (!cost.empty()) l += ", " + cost;
    bool had = !before;
    for (int j = 0; before && j < 8; ++j) had |= *(uint16_t*)(before + 0xC + j * 2) == sid;
    if (!had) l += std::string(", ") + strings::kNew;
    // The skill a change would replace: "Patra would become Growth 2", and what the new one does.
    int to = 0;
    for (size_t j = 0; changes && j < changes->size(); ++j) if ((*changes)[j].first == sid) to = (*changes)[j].second;
    if (to && !persona::skill_name(to).empty()) {
      l = strings::fmt(strings::kWouldBecomeFmt, persona::skill_name(sid), persona::skill_name(to));
      std::string d = persona::skill_name(to), tag = persona::skill_tag(to, e);
      if (!tag.empty()) d += ", " + tag;
      if (std::string h = persona::skill_help(to); !h.empty()) d += ": " + h;
      auto v = M::item([l] { return l; }, {}, [sid] { return persona::skill_help(sid); });
      M::describe_with(v, [d] { return d; });
      b.add_item(ui::ControlId::structural(std::format("{}.skill{}", k, i)), v);
      continue;
    }
    auto v = M::item([l] { return l; }, {}, [sid] { return persona::skill_help(sid); });
    // A skill just learned says what it does; one already known keeps that for the detail buffer.
    if (!had) M::describe_with(v, [sid] { return persona::skill_help(sid); });
    else M::buffer_with(v, [sid] { return persona::skill_help(sid); });
    b.add_item(ui::ControlId::structural(std::format("{}.skill{}", k, i)), v);
  }
  b.pop_context();
  // What it learns by levelling, past its level (the game shows these only as they are learned).
  std::vector<persona::Learn> later;
  for (auto& l : persona::learnset(id)) if (l.level > level) later.push_back(l);
  if (!later.empty()) {
    b.set_region(k + ".learns");
    b.push_context(strings::kLearnsTitle.c_str());
    for (auto& l : later) {
      std::string t = persona::skill_name(l.skill), tag = persona::skill_tag(l.skill, e);
      if (!tag.empty()) t += ", " + tag;
      t += std::format(", {} {}", strings::kLearnsAt, l.level);
      int sid = l.skill;
      auto v = M::item([t] { return t; }, {}, [sid] { return persona::skill_help(sid); });
      M::buffer_with(v, [sid] { return persona::skill_help(sid); });
      b.add_item(ui::ControlId::structural(std::format("{}.learn{}", k, sid)), v);
    }
    b.pop_context();
  }
  b.set_region(k + ".aff");
  b.push_context(strings::kAffinitiesTitle.c_str());
  // Every icon of the page's row, normal ones too (the user's call, 2026-11-17: a sighted player sees all nine).
  auto lines = persona::affinity_lines(id);
  for (size_t i = 0; i < lines.size(); ++i) {
    std::string g = lines[i];
    b.add_item(ui::ControlId::structural(std::format("{}.aff{}", k, i)), M::item([g] { return g; }));
  }
  b.pop_context();
  // Its lore, the page the game shows for it on its own key (PersonaStatusCommentarySeq: BMD_PersonaHelp, one message
  // per Persona id). Nothing read it: the key that opens it on the camp's page was never found, and on that page the
  // mod keeps F. Here it is the page's last section, the game's own text.
  if (auto f = bmdfile::load("BMD_PersonaHelp"); f && f->ok && id < (int)f->dialogs.size() && !f->dialogs[id].pages.empty()) {
    std::string lore = bmdfile::text(f->dialogs[id].pages[0]);
    if (core::has_words(lore)) {
      b.set_region(k + ".lore");
      b.push_context(strings::kPersonaLoreTitle.c_str());
      b.add_item(ui::ControlId::structural(k + ".lore"), M::item([lore] { return lore; }));
      b.pop_context();
    }
  }
  b.set_region({});
}

// A bespoke page (menu.h, build_status_page): the Persona's name, each stat, each skill, what it learns later and its
// affinities, as lines to move through. Q and E (the game's) switch the Persona; Enter and the rest reach the game.
// Up wherever the game shows its plain page (+0x528 == 1), and in battle (GUI state 12, F on a skill list; a second
// instance). Skill learning has its own screen.
class PersonaStatusScreen : public MenuScreen {
  Finder ps_{"PersonaStatus"};
  Finder gui_{"BtlGuiStateManager"};
  Finder bp_{"BP_BtlGuiPersonaStatus_C"};   // IsStrategy: opened from Shift, Survey or a target, not a skill list
  bool battle_;   // the battle's own (GUI state 12: F from a skill list)
  int shown_ = 0;
 public:
  explicit PersonaStatusScreen(bool battle) : battle_(battle) {}
  const char* id() const override { return battle_ ? "battle_persona" : "persona_status"; }
  // Over whatever menu the page was opened from (the camp submenus are 17); in battle, over its lists.
  int priority() const override { return battle_ ? 26 : 20; }
  bool active() override {
    if (battle_) { UObject* g = gui_.get(); return g && get<uint8_t>(g, "nowState") == 12 && persona::shown_status(); }
    return persona::status_page_up(ps_.get());
  }
  std::string title() override { return strings::kPersonaStatus.c_str(); }
  void on_enter() override {
    if (!battle_) screens::set_keys(strings::kCampPersonaStatusKeys);
    else screens::set_keys([this] { UObject* b = bp_.get(); return std::string(b && get_bool(b, "IsStrategy") ? strings::kBattleMemberStatusKeys() : strings::kPersonaStatusKeys()); });
    shown_ = 0;
  }
  void on_tick() override {
    const uint8_t* e = persona::shown_status();
    int id = e ? *(uint16_t*)(e + 2) : 0;
    if (id && shown_ && id != shown_) focus(status_name_id(id));   // Q / E
    if (id) shown_ = id;
  }
  void build(ui::GraphBuilder& b) override { build_status_page(b, persona::shown_status(), {}, {}, nullptr, nullptr, {}); }
};

std::unique_ptr<Screen> make_persona_status() { return std::make_unique<PersonaStatusScreen>(false); }
std::unique_ptr<Screen> make_battle_persona() { return std::make_unique<PersonaStatusScreen>(true); }
}  // namespace p3a::screens
