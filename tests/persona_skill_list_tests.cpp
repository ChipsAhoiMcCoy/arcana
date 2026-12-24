#include "doctest.h"
#include "core/persona_skill_list.h"
#include <array>
#include <bit>

using namespace p3a::core;

TEST_CASE("Persona skill choices keep the skill ID separate from HP, SP and chosen") {
  using Words = std::array<uint16_t, 4>;
  PersonaSkillChoice choices[] = {
      std::bit_cast<PersonaSkillChoice>(Words{115, 117, 0, 0}),
      std::bit_cast<PersonaSkillChoice>(Words{22, 0, 14, 1})};
  PersonaSkillList list{choices, 2, 0, 0};
  CHECK(list.skill(0) == 115);
  CHECK(list.skill(1) == 22);
  CHECK(list.data[0].cost() == "117 HP");
  CHECK(list.data[1].cost() == "14 SP");
  CHECK(PersonaSkillChoice{}.cost().empty());
  CHECK(list.data[1].chosen == 1);
  CHECK(list.skill(-1) == 0);
  CHECK(list.skill(2) == 0);
}

TEST_CASE("Relearning follows the same visible row through a scrolling skill list") {
  PersonaSkillChoice choices[14]{};
  choices[5].id = 127;
  choices[6] = {129, 105, 0, 0};
  choices[13].id = 871;
  PersonaSkillList list{choices, 14, 5, 0};
  CHECK(list.skill(list.index()) == 127);
  list.top = list.top_for(6);
  CHECK(list.top == 1);
  CHECK(list.skill(list.index()) == 129);
  CHECK(list.data[list.index()].cost() == "105 HP");
  list.top = list.top_for(13);
  CHECK(list.top == 8);
  CHECK(list.skill(list.index()) == 871);
  CHECK(list.top_for(0) == 0);
  list.row = -1;
  CHECK(list.index() == -1);
  list.row = 6;
  CHECK(list.index() == -1);
  CHECK(PersonaSkillList{}.index() == -1);
}
