#include "doctest.h"
#include "core/ad_fade.h"
#include "core/ad_schedule.h"

using p3a::core::ad::Fade;

TEST_CASE("ad: fade windows leave dialogue at full volume and handle a late pause") {
  Fade f{2., .34, .24};
  CHECK(f.valid(1.5, 2.5));
  CHECK_FALSE(f.valid(1.8, 2.5));
  CHECK_FALSE(f.valid(1.5, 2.2));
  CHECK(f.leaving(1.5) == 1);
  CHECK(f.leaving(2.) == 0);
  CHECK(f.returning(2.28, 2.28) == 1);
  for (int fps : {24, 30, 60, 120}) {
    const double pause = f.at + 1.0/fps;
    CHECK(f.returning(pause, pause) == 0);
    CHECK(f.returning(2.25, pause) == 1);
    float out = 1, back = 0;
    for (double dt = 0; dt < .45; dt += 1.0/fps) {
      float a = f.leaving(f.at - f.down + dt), b = f.returning(pause + dt, pause);
      CHECK(a <= out);
      CHECK(b >= back);
      out = a;
      back = b;
    }
  }
}

TEST_CASE("ad: a reader box can wait indefinitely without consuming the next movie cue") {
  using namespace p3a::core::ad;
  Schedule s;
  s.load({{1.,0}, {2.,0}});
  REQUIRE(s.step({true,false,1.01}, {}).size() == 1);
  CHECK(s.step({true,false,1.04,false,true}, {false,true}).empty());
  for (int i = 0; i < 1000; ++i)
    REQUIRE(s.step({true,false,1.04,false,true}, {}).empty());
  CHECK(s.state(0) == State::Done);
  CHECK(s.state(1) == State::Pending);
  CHECK(s.step({true,false,1.04}, {}).empty());
  auto next = s.step({true,false,2.01}, {});
  REQUIRE(next.size() == 1);
  CHECK(next.front().cue == 1);
}
