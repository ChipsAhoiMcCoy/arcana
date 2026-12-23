#include "doctest.h"
#include <ostream>
#include "core/heard_cues.h"
#include "core/koromaru_walk.h"

using namespace p3a::core::ad;

TEST_CASE("Koromaru walks: the companion follows the invitation on each walk date") {
  struct Walk { int month, day; const char* who; };
  constexpr Walk walks[] = {
    {8, 15, "Aigis"}, {8, 23, "Akihiko"}, {8, 27, "Junpei"}, {8, 29, "Fuuka"}, {8, 30, "Mitsuru"},
    {9, 16, "Shinjiro"}, {9, 23, "Shinjiro"}, {9, 27, "Akihiko"},
    {10, 5, "Aigis"}, {10, 10, "Ken"}, {10, 31, "Ken"}, {11, 1, "Yukari"}, {11, 20, "Ken"},
    {12, 21, "Fuuka"}, {12, 22, "Mitsuru"}, {12, 23, "Yukari"}, {12, 27, "Junpei"},
    {1, 7, "Aigis"}, {1, 16, "Mitsuru"}, {0, 0, "a friend"}, {1, 29, "a friend"}
  };
  for (auto [month, day, who] : walks) {
    CAPTURE(month);
    CAPTURE(day);
    CHECK(std::string_view(walk_companion(month, day).en) == who);
  }
}

TEST_CASE("Koromaru walks: suppression follows each companion across dates") {
  p3a::core::HeardCues heard;
  auto cue = [](int month, int day) {
    std::string line = "You and {companion} sit side by side.";
    fill_companion(line, walk_companion(month, day).en);
    return line;
  };
  CHECK(cue(10, 10) == "You and Ken sit side by side.");
  heard.add(p3a::core::HeardCues::id(kKoromaruWalk, cue(10, 10)));
  CHECK(heard.heard(kKoromaruWalk, cue(11, 20)));
  CHECK_FALSE(heard.heard(kKoromaruWalk, cue(12, 22)));
  CHECK_FALSE(heard.heard(kKoromaruWalk, cue(1, 7)));
}
