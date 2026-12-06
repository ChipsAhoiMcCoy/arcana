// The tutorial pictures' descriptions (core/tutorial_text, tutorial_entries.inc).
#include "doctest.h"
#include <string>
#include "core/tutorial_text.h"

using namespace p3a::core;

TEST_CASE("tutorial pictures: a described texture reads its picture, any other nothing") {
  CHECK(tutorial::pictures() > 0);
  std::string d = tutorial::picture("T_UI_Tutorial_Daily_280");
  CHECK(d.rfind("Picture: ", 0) == 0);
  CHECK(tutorial::picture("T_UI_Tutorial_Nope_999").empty());
  CHECK(tutorial::picture("").empty());
}

TEST_CASE("tutorial pictures: Episode Aigis's pictures are their own, never the main story's of the same name") {
  std::string main = tutorial::picture("T_UI_Tutorial_Dungeon_004"), aigis = tutorial::picture("T_UI_Tutorial_Dungeon_004_Astrea");
  CHECK(aigis.rfind("Picture: ", 0) == 0);
  CHECK(aigis != main);
  CHECK(!tutorial::picture("T_UI_Tutorial_Dungeon_043_Astrea").empty());   // one the main story does not have
  CHECK(tutorial::picture("T_UI_Tutorial_Dungeon_043").empty());
}
