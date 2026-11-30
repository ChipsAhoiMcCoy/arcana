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
