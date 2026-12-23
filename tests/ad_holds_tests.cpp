#include "doctest.h"
#include "core/ad_holds.h"

using p3a::core::ad::Holds;

TEST_CASE("ad: extended movie holds follow audio samples without accumulating frame rounding") {
  for (size_t period : {800, 1600, 2000}) {
    Holds h{{{10000, 4600}, {52000, 9100}, {119000, 44100}}};
    REQUIRE(h.valid(144000, 201800));
    size_t movie = 0, played = 0, pauses = 0, resumes = 0;
    while (movie < 144000 && played < 240000) {
      auto action = h.step(movie, played);
      if (action == Holds::Pause) {
        ++pauses;
        CHECK(h.step(movie, played) == Holds::None);  // manual pause freezes both clocks
      }
      if (action == Holds::Resume) ++resumes;
      if (!h.held) movie += period;
      played += period;
    }
    CHECK(pauses == 3);
    CHECK(resumes == 3);
    CHECK(played >= movie + 57800);
    CHECK(played < movie + 57800 + period);
  }
}

TEST_CASE("ad: extended movie validates its timeline and does not replay elapsed holds") {
  Holds h{{{1000, 900}, {2000, 300}}};
  CHECK_FALSE(h.valid(3000, 3300));
  CHECK_FALSE(h.valid(2000, 3200));
  CHECK(h.step(1100, 2010) == Holds::None);
  CHECK(h.step(2010, 3000) == Holds::Pause);
  CHECK(h.step(2010, 3209) == Holds::None);
  CHECK(h.step(2010, 3210) == Holds::Resume);
  CHECK(h.step(2010, 3210) == Holds::None);
  h.points[1].at = 500;
  CHECK_FALSE(h.valid(3000, 4200));
}
