// A Persona learning a skill (a skill card from the camp Item menu; a level up when its eight slots are full): the
// Persona status page runs a learning sequence (APersonaStatus.Sequence_: PersonaStatusSkillCardSeq and its
// relatives) instead of the plain page (+0x528 stays 0). Native state, measured 2026-10-28 with Maragi on Satan:
// +0x460 the new skill's id (u16), +0x464 the cursor over the eight slots (0-3 the left column, 4-7 the right, the
// entry's skill order), +0x468 the previous cursor. The skills themselves are sprites: names come from the shown
// entry (APersonaStatusDraw +0x34C) and the game's skill table.
#include "screens/menu.h"
#include "screens/util.h"
#include "screens/persona_status.h"
#include "core/look_text.h"
#include "core/strings.h"
#include "msg.h"
#include "persona.h"
#include "seh.h"
#include "speech.h"
#include <format>

namespace p3a::screens {
using namespace ue;
namespace { bool g_learned = false; }
// A skill was learned here since the screen under it (the Velvet Room's level up) was last entered: that entry does
// not talk over "Learned ...". Taking it clears it.
bool take_skill_learned() { bool l = g_learned; g_learned = false; return l; }

// The eight slots as the game lays them out: two columns of four (0-3 left, 4-7 right).
class SkillLearnScreen : public MenuScreen {
  Finder ps_{"PersonaStatus"};
  // The cursor (+0x464) also reaches 9, the next skill to come (+0x358, while +0x458 > 0), and 10, the new skill itself
  // (its info card): up from the top row.
  Mirror& slots_ = mirror("slots", [this] {
    UObject* p = ps_.get();
    int c = p && new_skill(p) ? *(int32_t*)((uint8_t*)p + 0x464) : -1;
    return (c >= 0 && c < 8) || c == 9 || c == 10 ? c : -1;
  });
  int shown_ = 0, skill_ = 0;   // shown_: the Persona id on the page (Q and E switch Personas); skill_: being learned
  // Where the cursor last was while skill_ waited, and whether the eight slots were full: confirmed on the new skill's
  // own card (9 or 10) with the slots full, the skill was given up ("Forget Repel Wind?"), not learned.
  int last_cursor_ = -1;
  bool full_ = false;
  WeakObj page_;                // the status page skill_ belongs to: a page left without learning never claims a later one
  // The skill being learned: +0x460 (a skill card, a battle's level up), or, in a fusion's level up (the Velvet Room,
  // its Social Link bonus: +0x460 stays 0), the next skill at +0x358 while the cursor offers it (slot 9; seen
  // 2026-10-31: Mithras 24 -> 28, eight slots full, Tentarafoo waiting with the cursor on it).
  static int new_skill(UObject* p) {
    auto* q = (uint8_t*)p;
    if (remembering(p)) { int c = *(int32_t*)(q + 0x464); return c >= 0 && c < 8 ? recall_skill(p, *(int32_t*)(q + 0x484)) : 0; }
    if (int sid = *(uint16_t*)(q + 0x460)) return sid;
    int c = *(int32_t*)(q + 0x464);
    return *(int32_t*)(q + 0x458) > 0 && ((c >= 0 && c < 8) || c == 9) ? *(uint16_t*)(q + 0x358) : 0;
  }
  // Be Blue V's treatment, a teammate relearning a forgotten skill: the page's Sequence_ is a
  // PersonaStatusRememberSkillSeq. Measured 2026-11-24 (Yukari's Isis): +0x470 a TArray of {u32 skill, u32 SP cost},
  // the forgotten skills as the game lists them ("SELECT SKILL": Garu, Magaru, Dia ...), +0x484 the cursor over them
  // (it wraps; +0x480 the one before), +0x464 -1 while that list has the cursor. Enter on one moves the cursor to the
  // eight slots (+0x464 0-7, +0x48C 1) to choose the skill it replaces; C goes back to the list.
  static bool remembering(UObject* p) {
    UObject* s = p ? get<UObject*>(p, "Sequence_") : nullptr;
    return s && name_of(class_of(s)) == "PersonaStatusRememberSkillSeq";
  }
  static int recall_count(UObject* p) {
    auto* a = p ? (TArray<uint32_t>*)((uint8_t*)p + 0x470) : nullptr;
    return a && a->data && a->num > 0 && a->num <= 64 ? a->num : 0;
  }
  static int recall_skill(UObject* p, int i) {
    if (i < 0 || i >= recall_count(p)) return 0;
    int sid = 0;
    guarded([&] { sid = (int)((TArray<uint32_t>*)((uint8_t*)p + 0x470))->data[i * 2]; });
    return sid > 0 && sid < 0x10000 ? sid : 0;
  }
  Mirror& recall_ = mirror("recall", [this] {
    UObject* p = ps_.get();
    if (!p || !remembering(p) || *(int32_t*)((uint8_t*)p + 0x464) != -1) return -1;
    int c = *(int32_t*)((uint8_t*)p + 0x484);
    return c >= 0 && c < recall_count(p) ? c : -1;
  });
  static bool card(UObject* p) { return *(uint16_t*)((uint8_t*)p + 0x460) != 0; }   // the new skill has its own card (slot 10)
  bool learning(UObject* p) {
    UObject* seq = get<UObject*>(p, "Sequence_");
    if (!seq) return false;
    std::string c = name_of(class_of(seq));
    // A battle's level up (BtlResult UpdatePersonaStatus): the same page, its own sequence; only while a skill waits
    // for a slot, so a plain level up stays the Persona status page's.
    if (c == "PersonaStatusLvUpSeq") return (skill_ && WeakObj::of(p) == page_) || new_skill(p);
    return c == "PersonaStatusSkillCardSeq" || c == "PersonaStatusChangeSkillSeq" || c == "PersonaStatusRememberSkillSeq" ||
           c == "PersonaStatusSelectSkillSeq";
  }
  // The page's own skill list (APersonaStatus +0x310: 8 of {u32 flag, u32 skill}, count +0x354), as drawn: a fusion's
  // level up adds the skills it learned there (Agilao, Hama) before the entry has them (2026-10-31). Else the entry.
  int relearn_ = 0, relearn_slot_ = -1, relearn_old_ = 0;   // the treatment's choice while the slots have the cursor
  // The skill in slot i of the page's own list (APersonaStatus +0x310), 0 for none.
  int slot_sid(int i) {
    auto* p = (uint8_t*)ps_.get();
    int n = p ? *(int32_t*)(p + 0x354) : 0;
    return n > 0 && n <= 8 && i >= 0 && i < n ? (int)*(uint32_t*)(p + 0x310 + i * 8 + 4) : 0;
  }
  // The skill shown in slot i: the page's own list, else the entry's; 0 for an empty slot.
  int shown_sid(int i) {
    const uint8_t* e = persona::shown_status();
    auto* p = (uint8_t*)ps_.get();
    if (!e || !p || i < 0 || i >= 8) return 0;
    int n = *(int32_t*)(p + 0x354);
    return n > 0 && n <= 8 ? (i < n ? (int)*(uint32_t*)(p + 0x310 + i * 8 + 4) : 0) : *(uint16_t*)(e + 0xC + i * 2);
  }
  std::string slot_text(int i) {
    if (!persona::shown_status() || !ps_.get()) return {};
    int sid = shown_sid(i);
    if (!sid) return strings::kEmptySlot.c_str();
    std::string s = persona::skill_name(sid), cost = persona::skill_tag(sid);
    return cost.empty() ? s : s + ", " + cost;
  }
 public:
  // The status page's own select-slot handler (exe+0x14c8cb0, its mouse path): +0x464, the sound and the draw's
  // highlight slide. It refuses slots 9 / 10 when they are not offered and any slot while a popup is up.
  SkillLearnScreen() {
    slots_.keep_edges = true;   // the game's rows wrap between the two columns
    // The select handler refuses on the sequence's virtual +0x280 (the Forget popup, FUN_1414f76d0): moves wait it out.
    slots_.ready = [this] {
      UObject* p = ps_.get();
      UObject* seq = p ? get<UObject*>(p, "Sequence_") : nullptr;
      return seq && !(*(bool (***)(void*))seq)[0x280 / 8](seq);
    };
    slots_.set = [this](int i) {
      UObject* p = ps_.get();
      return p && ((bool (*)(void*, void*, int))(scan::exe_base() + 0x14c8cb0))(p, nullptr, i);
    };
    // The treatment's list has no select handler found: it is stepped with the arrows (it wraps).
    recall_.keep_edges = true;
    recall_.ready = slots_.ready;
  }
  const char* id() const override { return "skill_learn"; }
  // Over the victory screen its busy time is sped as the victory screen's is (menuspeed): the learning sequence's
  // steps; the slot list waiting for the player keeps the game's time.
  bool speeds_in_battle() override { return true; }
  // Over the camp Item list, the Velvet Room (a fusion's level up) and the victory screen, whose Persona page (27) it
  // is part of: there the result screen stayed in front with nothing to say while the game waited on the slot list
  // (Satan at level 89 with eight skills, 2026-11-11). Never up with the plain Persona status page.
  int priority() const override { return 28; }
  bool active() override {
    UObject* p = ps_.get();
    return p && !persona::status_page_up(p) && learning(p) && persona::shown_status();   // Sequence_ clears on close
  }
  // The area key: the Persona whose page this is (its slots carry no Persona key).
  std::string appearance() override {
    const uint8_t* e = persona::shown_status();
    return e ? core::look::persona(*(uint16_t*)(e + 2)) : MenuScreen::appearance();
  }
  std::string learn_line() {
    UObject* p = ps_.get();
    const uint8_t* e = persona::shown_status();
    int sid = p ? new_skill(p) : 0;
    if (!e || !sid) return {};
    return std::format("{}: {} {}", persona::name(*(uint16_t*)(e + 2)), strings::kLearnSkill, persona::skill_name(sid));
  }
  // Before the first press the line says it.
  std::string title() override {
    if (recall_.cursor() >= 0) {
      const uint8_t* e = persona::shown_status();
      return e ? std::format("{}: {}", persona::name(*(uint16_t*)(e + 2)), strings::kRelearnSkill) : std::string();
    }
    return slots_.cursor() < 0 ? std::string() : learn_line();
  }
  void on_enter() override {
    UObject* p = ps_.get();
    const uint8_t* e = persona::shown_status();
    if (!p || !e) return;
    shown_ = *(uint16_t*)(e + 2);
    if (!(WeakObj::of(p) == page_)) skill_ = 0;
    if (remembering(p)) { screens::set_keys(strings::kRelearnKeys); return; }
    if (int sid = new_skill(p)) {
      skill_ = sid;
      page_ = WeakObj::of(p);
      // A battle's level up (its own sequence) takes no Escape: the skill is given up on its own card, up from the
      // top row ("Forget Repel Wind?"; seen 2026-11-24 after the 1/31 Takaya fight).
      std::string seq = name_of(class_of(get<UObject*>(p, "Sequence_")));
      screens::set_keys(seq == "PersonaStatusSkillCardSeq" ? strings::kLearnSkillKeys
                        : seq == "PersonaStatusLvUpSeq"   ? strings::kLearnBattleKeys
                                                          : strings::kLearnLevelUpKeys);
    }
    else if (checking(p)) screens::set_keys(strings::kLevelUpKeys);
    else screens::set_keys(strings::kCBack);   // back on the page after the skill was learned
  }
  // A skill change offered after a fusion (the fusion rolls it, UICombineCalc: CombineMiscDataAsset's
  // SkillChangeBaseRate and the fusion count, COUNT 351): a PersonaStatusChangeSkillSeq holding the pairs it drew, old
  // skill in the low half and new in the high half of each (+0x38 the array, +0x40 its count). It is the page's
  // Sequence_ itself, or, when the new Persona levels up first (its Social Link's bonus), the level-up sequence's
  // (a PersonaStatusLvUpSeq) +0x170. The pairs are drawn before Igor asks ("A skill seems to be on the verge of
  // changing... Will you see this through?"): what each would become is said once per offer, after his question, once
  // its page is up (messages are read before screens each frame). Seen 2026-11-12 both ways: Ara Mitama after a level
  // up, "Bufu would become Spirit Drain. Agi would become Dodge Ice"; Lilim with none.
  WeakObj change_said_;
  static UObject* change_seq(UObject* p) {
    UObject* seq = p ? get<UObject*>(p, "Sequence_") : nullptr;
    if (!seq || !ue::known_build()) return nullptr;
    std::string kind = name_of(class_of(seq));
    UObject* change = kind == "PersonaStatusChangeSkillSeq" ? seq : nullptr;
    if (kind == "PersonaStatusLvUpSeq") guarded([&] { change = *(UObject**)((uint8_t*)seq + 0x170); });
    return change && is_live(change) ? change : nullptr;
  }
  // The pairs drawn: {old skill, new skill}.
  static std::vector<std::pair<int, int>> change_pairs(UObject* change) {
    std::vector<std::pair<int, int>> r;
    guarded([&] {
      auto* pairs = (TArray<uint32_t>*)((uint8_t*)change + 0x38);
      for (int i = 0; pairs->data && i < pairs->num && i < 8; ++i) r.push_back({int(pairs->data[i] & 0xFFFF), int(pairs->data[i] >> 16)});
    });
    return r;
  }
  // "Patra would become Growth 2", one sentence per pair, and with `help` what the new skill does; empty until the
  // pairs are drawn.
  static std::string change_line(UObject* change, bool help = false) {
    std::string line;
    guarded([&] {
      auto* pairs = (TArray<uint32_t>*)((uint8_t*)change + 0x38);
      for (int i = 0; pairs->data && i < pairs->num && i < 8; ++i) {
        int from = pairs->data[i] & 0xFFFF, to = pairs->data[i] >> 16;
        std::string a = persona::skill_name(from), b = persona::skill_name(to);
        if (a.empty() || b.empty()) continue;
        line += (line.empty() ? "" : ". ") + strings::fmt(strings::kWouldBecomeFmt, a, b);
        if (std::string h = help ? persona::skill_help(to) : std::string(); !h.empty()) line += ": " + h;
      }
    });
    return line;
  }
  // "Check skills" (Igor's third answer): the Persona's own page with the changing skill flashing between the two
  // names (seen 2026-11-29, Leanan Sidhe: Patra and Growth 2), no cursor and nothing drawn as text; Space goes back
  // to his question. Read as the status page, the change after the name.
  bool checking(UObject* p) { return p && slots_.cursor() < 0 && recall_.cursor() < 0 && !new_skill(p) && change_seq(p); }
  void background() override {
    UObject* p = ps_.get();
    UObject* change = change_seq(p);
    if (!change || WeakObj::of(change) == change_said_) return;
    if (msg::Current m = msg::current(); !m.open || m.text.empty()) return;   // Igor's question not up yet
    std::string line = change_line(change);
    if (line.empty()) return;   // not filled yet: asked again next tick
    change_said_ = WeakObj::of(change);
    speech::speak(line, speech::Follow);
  }
  void on_tick() override {
    UObject* p = ps_.get();
    const uint8_t* e = persona::shown_status();
    if (!p || !e) return;
    if (int id = *(uint16_t*)(e + 2); id && id != shown_) { shown_ = id; say(persona::describe(id, *(uint16_t*)(e + 4)), speech::Game); }
    // The treatment: Space on a slot swaps at once (no question) and the cursor goes back to the list, where the
    // replaced skill now waits: said when the slot holds the chosen skill ("Learned Garu, in place of Pulinpa").
    if (remembering(p)) {
      int c = *(int32_t*)((uint8_t*)p + 0x464);
      if (c >= 0 && c < 8) { relearn_ = new_skill(p); relearn_slot_ = c; relearn_old_ = slot_sid(c); }
      else if (relearn_) {
        if (slot_sid(relearn_slot_) == relearn_ && relearn_old_ != relearn_)
          say(strings::fmt(strings::kRelearnedFmt, persona::skill_name(relearn_), persona::skill_name(relearn_old_)), speech::Player);
        relearn_ = 0;
      }
    }
    if (skill_ && new_skill(p)) {
      int c = *(int32_t*)((uint8_t*)p + 0x464);
      if (c >= 0) last_cursor_ = c;
      full_ = *(int32_t*)((uint8_t*)p + 0x354) >= 8;
    }
    // The new skill's id clears once it is learned (the cursor goes to -1); the page then waits for C. Given up on its
    // card it clears too: that is not "Learned" (it said "Learned Repel Wind" after "Forget Repel Wind?", 2026-11-24).
    if (skill_ && new_skill(p) == 0) {
      screens::set_keys(strings::kCBack);
      if (!(full_ && (last_cursor_ == 9 || last_cursor_ == 10))) {
        say(std::format("{} {}", strings::kLearned, persona::skill_name(skill_)), speech::Game, speech::Protected);
        g_learned = true;
      }
      skill_ = 0;
      last_cursor_ = -1;
      full_ = false;
    }
  }
  void build(ui::GraphBuilder& b) override {
    // The treatment's list of forgotten skills: each with its cost and, after it, what it does.
    if (int at = recall_.cursor(); at >= 0) {
      UObject* p = ps_.get();
      int n = recall_count(p);
      recall_.count = n;
      b.begin_stop("recall");
      for (int i = 0; i < n; ++i) {
        int sid = recall_skill(p, i);
        auto v = game_item(recall_, i, [sid] {
          std::string c = persona::skill_tag(sid);
          return c.empty() ? persona::skill_name(sid) : persona::skill_name(sid) + ", " + c;
        });
        describe_with(v, [sid] { return persona::skill_help(sid); });
        b.add_item(slot("recall", i), v);
      }
      b.set_start(slot("recall", at));
      return;
    }
    if (UObject* p = ps_.get(); checking(p)) {
      std::vector<std::pair<int, int>> pairs = change_pairs(change_seq(p));
      build_status_page(b, persona::shown_status(), "", change_line(change_seq(p), true), nullptr, nullptr, {}, &pairs);
      return;
    }
    if (slots_.cursor() < 0) {
      // A card's page before its first press has no cursor yet, and with no line the menu never opened: the page said
      // nothing (2026-11-06). Its press is the game's. Learned: nothing to choose.
      std::string l = learn_line();
      if (l.empty()) return;
      b.begin_stop("card");
      int sid = new_skill(ps_.get());
      auto v = item([l] { return l; });
      describe_with(v, [sid] { return persona::skill_help(sid); });
      b.add_item(ui::ControlId::structural("card"), v);
      return;
    }
    b.begin_stop("slots");
    UObject* p = ps_.get();
    int sid = new_skill(p);
    // The treatment's slots have no card above them: the relearned skill is the title ("Isis: Learn Patra").
    if (!remembering(p)) {
    b.start_row("slots");
    if (card(p) && *(int32_t*)((uint8_t*)p + 0x458) > 0) {
      int next = *(uint16_t*)((uint8_t*)p + 0x358);
      auto v = game_item(slots_, 9, [next] { return std::format("{}: {}", strings::kNextSkill, persona::skill_name(next)); });
      buffer_with(v, [next] { return persona::skill_help(next); });
      v->speaks_own_position = true;
      b.add_item(slot("slots", 9), v);
    }
    {
      // Up from the top row: the new skill's own card (its cost and description on the right; seen 2026-10-30). Not a
      // way out: C declines. A fusion's level up offers it as the next skill instead (slot 9).
      int at = card(p) ? 10 : 9;
      auto v = game_item(slots_, at, [sid] {
        std::string c = persona::skill_tag(sid);
        return std::format("{}: {}{}", strings::kNewSkill, persona::skill_name(sid), c.empty() ? "" : ", " + c);
      });
      describe_with(v, [sid] { return persona::skill_help(sid); });
      v->speaks_own_position = true;
      b.add_item(slot("slots", at), v);
    }
    b.end_row();
    }
    // Two columns side by side: rows of two (slot r beside slot r + 4), arrows move as on screen.
    for (int r = 0; r < 4; ++r) {
      b.start_row("slots");
      for (int c = 0; c < 2; ++c) {
        int i = c * 4 + r;
        // Its place among the eight, not within its row of two; then what the skill there does, as every other
        // skill list reads it (the skill a new one would replace: it said only its name, 2026-12-04).
        auto v = game_item(slots_, i, [this, i] { return std::format("{}, {} {}", slot_text(i), strings::kSlot, strings::of(i + 1, 8)); });
        buffer_with(v, [this, i] { int sid = shown_sid(i); return sid ? persona::skill_help(sid) : std::string(); });
        v->speaks_own_position = true;
        b.add_item(slot("slots", i), v);
      }
      b.end_row();
    }
    b.set_start(slot("slots", slots_.cursor()));
  }
};

std::unique_ptr<Screen> make_skill_learn() { return std::make_unique<SkillLearnScreen>(); }
}  // namespace p3a::screens
