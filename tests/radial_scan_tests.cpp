#include "doctest.h"
#include "core/poi_category.h"
#include "core/radial_scan.h"
#include <algorithm>
#include <cmath>
#include <random>

using namespace p3a::core;

namespace {
// A slow full sweep with the previous frame's selection still held.
void sweep(const std::vector<float>& bearings) {
  const auto centers = scan_centers(bearings);
  REQUIRE(centers.size() == bearings.size());
  for (int direction : {-1, 1}) {
    std::vector<int> visits(centers.size());
    int current = -1;
    for (int i = 0; i <= 360; ++i) {
      int next = scan_pick(centers, (float)(direction * i), current);
      REQUIRE(next >= 0);
      if (next != current) ++visits[next];
      current = next;
    }
    CHECK(std::count(visits.begin(), visits.end(), 0) == 0);
    CHECK(*std::max_element(visits.begin(), visits.end()) <= 2);  // can finish where we started
  }
}
}

TEST_CASE("radial scan reaches every point in both directions in crowded maps") {
  std::vector<float> packed, clusters, stacked;
  for (int i = 0; i < 120; ++i) packed.push_back(i * 3.0f);
  for (int i = 0; i < 64; ++i) clusters.push_back((i / 8) * 45.0f + (i % 8) * 0.5f);
  for (int i = 0; i < 48; ++i) stacked.push_back((i / 4) * 30.0f);
  sweep(packed);
  sweep(clusters);
  sweep(stacked);
  sweep({-180, 180, -179, 179, -1, 0, 1, 359});
  std::mt19937 rng(4123);
  for (int n = 1; n <= 160; n += 3) {
    std::vector<float> map;
    for (int i = 0; i < n; ++i) map.push_back((float)(rng() % 360) - 180.0f);
    sweep(map);
  }
}

TEST_CASE("radial scan keeps isolated bearings and stable boundaries around north") {
  CHECK(scan_pick({}, 12) == -1);
  auto stack = scan_centers(std::vector<float>{0, 90, 0, 0});
  CHECK(scan_pick(stack, 0) == 0);
  CHECK(scan_pick(stack, 5) != scan_pick(stack, -5));
  auto points = scan_centers(std::vector<float>{0, 0, -90, 90});
  CHECK(points[0] == doctest::Approx(-2.5));
  CHECK(points[1] == doctest::Approx(2.5));
  CHECK(points[2] == doctest::Approx(270));
  CHECK(points[3] == doctest::Approx(90));
  CHECK(scan_pick(points, 0) == 0);
  CHECK(scan_pick(points, 0.8f, 0) == 0);
  CHECK(scan_pick(points, 2, 0) == 1);
  CHECK(scan_pick(points, 359.2f, 1) == 1);
  CHECK(scan_pick(points, -2, 1) == 0);
  CHECK(scan_pick(points, -90, 20) == 2);
  auto north = scan_centers(std::vector<float>{-1, 1, 90});
  CHECK(north[0] == doctest::Approx(357.5));
  CHECK(north[1] == doctest::Approx(2.5));
  CHECK(north[2] == doctest::Approx(90));
}

TEST_CASE("both triggers choose once per direction and releasing them resumes on the same frame") {
  using Action = ScanWheel::Action;
  ScanWheel wheel;
  CHECK(wheel.sector == 0);
  CHECK(wheel.update(false, 1, 90) == Action::Scan);
  CHECK(wheel.update(true, 0.3f, 90) == Action::Idle);
  for (int i = 0; i < 8; ++i) {
    float angle = std::remainder(i * 45.0f, 360.0f);
    CHECK(wheel.update(true, 1, angle) == Action::Choose);
    CHECK(wheel.sector == (i == 7 ? 0 : i));
    CHECK(wheel.update(true, 1, angle + 23) == Action::Hold);
    CHECK(wheel.update(true, 0.5f, angle + 22) == Action::Hold);
  }
  CHECK(wheel.update(false, 1, -45) == Action::Resume);
  CHECK(wheel.sector == 0);
  CHECK(wheel.update(false, 1, -45) == Action::Scan);
  CHECK(wheel.update(false, 1, 90) == Action::Scan);
  CHECK(wheel.update(false, 0, 0) == Action::Idle);
  CHECK(wheel.update(false, 1, 45) == Action::Scan);
  CHECK(wheel.sector == 0);
  CHECK(wheel.update(true, 1, -45) == Action::Choose);
  CHECK(wheel.update(true, 1, 0) == Action::Hold);
  CHECK(wheel.update(true, 1, -45) == Action::Hold);
  CHECK(wheel.sector == 0);
  CHECK(wheel.update(true, 0, 0) == Action::Idle);
  CHECK(wheel.update(false, 1, 0) == Action::Scan);
}

TEST_CASE("the last spoken sector survives either release order and the next gesture starts fresh") {
  using Action = ScanWheel::Action;
  for (int direction = 0; direction < 8; ++direction) {
    const int sector = direction == 7 ? 0 : direction;
    ScanWheel wheel;
    const float angle = direction * 45.0f;
    CHECK(wheel.update(true, 1, angle) == Action::Choose);
    // The stick's new direction aims the scan, without silently changing category.
    CHECK(wheel.update(false, 1, angle + 45) == Action::Resume);
    CHECK(wheel.sector == sector);
    CHECK(wheel.update(true, 1, angle) == Action::Choose);
    CHECK(wheel.update(true, 0, 0) == Action::Idle);
    CHECK(wheel.update(false, 0, 0) == Action::Idle);
    CHECK(wheel.update(false, 1, 0) == Action::Scan);
    CHECK(wheel.sector == sector);
    CHECK(wheel.update(true, 1, angle) == Action::Choose);
    CHECK(wheel.update(false, 0.2f, 0) == Action::Idle);
    CHECK(wheel.update(false, 1, 0) == Action::Scan);
    CHECK(wheel.sector == sector);
  }
}

TEST_CASE("wheel and review categories include stairways, fragments and marked objectives") {
  using namespace p3a::poi;
  const Kind kinds[] = {Kind::Exit, Kind::Thing, Kind::Event, Kind::Enemy, Kind::Person, Kind::Shop};
  static_assert(std::size(kinds) == (int)Cat::Count);
  for (int i = 0; i < (int)Cat::Count; ++i) {
    CHECK(in_category(kinds[i], false, Cat::All));
    for (int j = 0; j < (int)Cat::Count; ++j) CHECK(in_category(kinds[i], false, (Cat)j) == (i == j));
  }
  CHECK(in_category(Kind::Way, false, Cat::Exits));
  CHECK(in_category(Kind::Fragment, false, Cat::Things));
  CHECK(review_kind(Kind::Door) == Kind::Exit);
  CHECK(review_kind(Kind::Shop) == Kind::Shop);
  CHECK(in_category(Kind::Door, false, Cat::Exits));
  CHECK(in_category(Kind::Door, true, Cat::Exits));
  CHECK_FALSE(in_category(Kind::Door, false, Cat::Things));
  CHECK_FALSE(in_category(Kind::Shop, false, Cat::Exits));
  CHECK(in_category(Kind::Door, true, Cat::Events));
}
