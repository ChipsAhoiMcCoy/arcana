#include "doctest.h"
#include "core/movie_transition.h"
#include "core/ad_schedule.h"
#include <limits>
#include <sstream>

using namespace p3a::core::ad;

TEST_CASE("movie pages are accepted as a whole, including the last line without a newline") {
  const std::string first = "#length 5.00\n1.00\t0.34\t0.31\tThe light moves.\n";
  std::istringstream in(first + "3.11\t0.12\t0.20\tHe turns.");
  auto pages = read_pages(in);
  REQUIRE(pages.size() == 2);
  CHECK(pages[0].fade.at == 1);
  CHECK(pages[1].fade.up == .2);
  CHECK(pages[1].text == "He turns.");
  for (const char* bad : {"1.5\t.25\t.30\tOverlap.", "0\t.3\t.3\tBackwards.", "3\t.3\t.3\t   ",
                          "4.90\t.25\t.30\tToo late.", "3\t.31\t.32bad", "3\t.08\t1\tLong.",
                          "2\t.01\t.3\tShort.", "3\tnan\t.1\tBad.", "4\t.25\t.25\tTwo\tcolumns."}) {
    std::istringstream broken(first + bad);
    CHECK(read_pages(broken).empty());
  }
  std::istringstream broken("#length 8junk\n2\t.3\t.3\tA.");
  CHECK(read_pages(broken).empty());
}

TEST_CASE("a movie page stays held after reader handoff and a manual pause, without a second reading") {
  std::istringstream in("#length 8\n1.00\t.34\t.31\tFirst.\n3.00\t.18\t.20\tSecond.\n5.00\t.34\t.31\tThird.");
  auto pages = read_pages(in);
  REQUIRE(pages.size() == 3);
  std::vector<Cue> cues;
  for (const auto& page : pages) cues.push_back({page.fade.at, 0});
  Schedule schedule;
  schedule.load(cues);
  for (int i = 0; i < 2; ++i) {
    auto f = pages[i].fade;
    REQUIRE(schedule.step({true, false, f.at - f.down}, {}).empty());
    const double held = f.at + .033;
    auto action = schedule.step({true, false, held}, {});
    REQUIRE(action.size() == 1);
    CHECK(action[0].act == Act::Play);
    CHECK(action[0].cue == i);
    // The reader accepted the text, but the box still owns the clock.
    Clock box{true, false, held, false, true};
    CHECK(schedule.step(box, {false, true}).empty());
    CHECK(schedule.state(i) == State::Done);
    CHECK(schedule.step(box, {}).empty());
    CHECK(schedule.step({true, true, held}, {}).empty());
    CHECK(schedule.step({true, false, held}, {}).empty());
    CHECK(f.returning(held, held) == 0);
    CHECK(f.returning(f.at + f.up, held) == 1);
    CHECK(schedule.state(i + 1) == State::Pending);
  }
  CHECK(schedule.step({true, false, 5.2, true}, {}).empty());
  CHECK(schedule.state(2) == State::Skipped);
  CHECK(schedule.step({false}, {}).empty());
  // A fresh start of the same movie arms all three pages again.
  schedule.load(cues);
  CHECK(schedule.step({true, false, 1}, {}).size() == 1);
  CHECK(schedule.state(2) == State::Pending);
}

TEST_CASE("movie ambience excludes centre and LFE and cancels centre-panned stereo speech") {
  const float a[] = {0, .5f}, b[] = {0, -.25f}, silence[] = {0, 0};
  const float* surround[] = {silence, silence, a, b, silence, silence};
  const float* stereo[] = {a, a};
  CHECK(ambience(surround, 6, 1).l == 0);
  CHECK(ambience(surround, 6, 1).r == 0);
  CHECK(ambience(stereo, 2, 1).l == 0);
  CHECK(ambience(stereo, 2, 1).r == 0);
  CHECK(ambience(nullptr, 1, 1).r == 0);
  surround[4] = a;
  CHECK(ambience(surround, 6, 1).l > 0);
}

TEST_CASE("movie tails and swells are bounded, stereo, tapered, and quiet on silence") {
  std::vector<Stereo> history(40800);
  CHECK(reflect(history, .3, .3).out.empty());
  history[0].r = std::numeric_limits<float>::infinity();
  CHECK(reflect(history, .3, .3).back.empty());
  for (size_t i = 0; i < history.size(); i += 257) history[i] = {1, 0};
  for (double d : {.08, .34, .6}) {
    auto wet = reflect(history, d, d);
    REQUIRE(wet.out.size() == 2 * size_t(std::lround((d + 1.15)*48000)));
    REQUIRE(wet.back.size() == 2 * size_t(std::lround((d + .38)*48000)));
    for (auto* clip : {&wet.out, &wet.back}) {
      const auto& v = *clip;
      REQUIRE(v.size() > 2);
      CHECK(v[0] == 0);
      CHECK(v[1] == 0);
      CHECK(v.back() == 0);
      CHECK(v[v.size()-2] == 0);
      CHECK(std::all_of(v.begin(), v.end(), [](float s) { return std::abs(s) <= .500001f; }));
      // Both transitions carry ambience into the extra 200 ms, even for the shortest dialogue gap.
      CHECK(std::any_of(v.end() - 2 * 9600, v.end(), [](float s) { return std::abs(s) > 1e-6f; }));
      float left = 0, right = 0;
      for (size_t i = 0; i < v.size(); i += 2) {
        left += v[i]*v[i]; right += v[i+1]*v[i+1];
      }
      CHECK(left > 0);
      CHECK(right > 0);
    }
  }
}
