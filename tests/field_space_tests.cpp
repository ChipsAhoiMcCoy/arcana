#include "doctest.h"
#include "core/field_space.h"
#include "core/radial_scan.h"
#include "core/sonar_field.h"
#include <cmath>

using namespace p3a::core;

namespace {
constexpr Vec3 square{-135, -1590, 87}, alley{45, -2190, 87};
constexpr Box door{{770, -2189, 95}, {48, 72, 96}, 180};
constexpr Vec3 npc{686, -2300, -4};
constexpr Box talk{{713.4f, -2316.5f, -4}, {}, 0, 120};
const auto outside = field_space(103, 101, 1, true);
const auto inside = field_space(103, 101, 3, true);
}  // namespace

TEST_CASE("field space: rotate about a physical anchor and translate, with a true inverse") {
  const FieldTransform t{{10, 20}, {-40, 50}, 90};
  const Vec3 p{18, 17, 45};
  CHECK(dist3(t.apply(p), {-37, 58, 45}) == 0);
  CHECK(dist3(t.inverse(t.apply(p)), p) == 0);
  const FieldTransform diagonal{{12, 51}, {450, -237}, -60};
  const Vec3 q{21, 102, -15};
  CHECK(dist3(diagonal.apply(diagonal.inverse(q)), q) < 0.001f);
  CHECK(dist3(diagonal.apply(p), diagonal.apply(q)) == doctest::Approx(dist3(p, q)));
}

TEST_CASE("field space: both landings share a north-south axis and keep the skipped distance") {
  const auto forward = outside.place(square, alley, nullptr);
  const auto back = inside.place(alley, square, nullptr);
  CHECK(forward.dist_m == doctest::Approx(6.26418));
  CHECK(back.dist_m == doctest::Approx(forward.dist_m));
  CHECK(outside.listener.bearing_to(square, forward.at, -90) == doctest::Approx(0));
  CHECK(std::abs(inside.listener.bearing_to(alley, back.at, 0)) == doctest::Approx(180));
  CHECK(inside.listener.hear(alley, back.at, 0).ahead == doctest::Approx(-1));
  CHECK(dist3(inside.listener.apply(alley), forward.at) == 0);
  CHECK(dist3(inside.listener.inverse(forward.at), alley) < 0.001f);
}

TEST_CASE("auto-walk crosses the mall passage only on a route to the other side") {
  const Vec3 entrance{-125, -1635, 87}, back{32, -2180, 87};
  const auto enter = outside.crossing(entrance, npc);
  CHECK(enter == AlleyCrossing::Enter);
  CHECK(outside.crossing(entrance, door.center) == enter);
  CHECK(inside.landed(enter, alley));
  CHECK_FALSE(outside.landed(enter, alley));
  CHECK_FALSE(inside.landed(enter, square));
  CHECK_FALSE(inside.landed(enter, {45, -2190, 435}));
  const auto leave = inside.crossing(back, square);
  CHECK(leave == AlleyCrossing::Leave);
  CHECK(outside.landed(leave, square));
  CHECK_FALSE(inside.landed(leave, alley));
  CHECK_FALSE(outside.landed(AlleyCrossing::None, square));

  CHECK(outside.crossing(entrance, square) == AlleyCrossing::None);
  CHECK(inside.crossing(back, npc) == AlleyCrossing::None);
  CHECK(outside.crossing({-125, 1270, 87}, npc) == AlleyCrossing::None);
  CHECK(outside.crossing({-125, -1635, 435}, npc) == AlleyCrossing::None);
  CHECK(outside.crossing(entrance, {100, -2030, 420}) == AlleyCrossing::None);
  for (auto space : {field_space(103, 101, 1, false), field_space(103, 101, 2, true),
                     field_space(103, 111, 1, true), FieldSpace{}}) {
    CHECK(space.crossing(entrance, npc) == AlleyCrossing::None);
    CHECK_FALSE(space.landed(leave, square));
  }
}

TEST_CASE("field space: turn the whole doorway and preserve the offset talk sphere") {
  const auto& t = outside.source(door.center);
  const Box b = t.body(door);
  CHECK(b.yaw == 90);
  CHECK(dist3(b.extent, door.extent) == 0);
  CHECK(t.body(talk).sphere == 120);
  CHECK(dist3(b.center, t.body(talk).center) == doctest::Approx(dist3(door.center, talk.center)));
  const auto exit = outside.place(square, door.center, &door);
  const auto person = outside.place(square, npc, &talk);
  CHECK(exit.dist_m == doctest::Approx(13.03418));
  CHECK(exit.at.x == doctest::Approx(square.x));
  CHECK(person.dist_m == doctest::Approx(dist3(square, t.apply(talk.center)) / 100 - 1.2f));
  CHECK(person.at.x < exit.at.x);
  const float bearings[] = {outside.listener.bearing_to(square, person.at, -90),
                            outside.listener.bearing_to(square, exit.at, -90)};
  const auto centers = scan_centers(bearings);
  CHECK(scan_pick(centers, 0) == 1);
  CHECK(scan_pick(centers, -6) == 0);
  // Classification follows the actor, even if the trigger extends outside the footprint.
  const Vec3 edge{895, -2150, 0};
  const Box offset{{930, -2150, 0}, {20, 40, 60}, 30};
  const auto nearest = outside.place(square, edge, &offset);
  CHECK(dist3(nearest.at, t.apply(trigger_nearest(offset, t.inverse(square)))) < 0.001f);
}

TEST_CASE("field space: the same playing ping stays ahead on entry and return") {
  const auto before = outside.place(square, door.center, &door);
  const auto after = inside.place(alley, door.center, &door);
  CHECK(dist3(before.at, after.at) < 0.001f);
  CHECK(after.dist_m == doctest::Approx(6.77));
  const auto heard = inside.listener.hear(alley, before.at, 0);
  CHECK(heard.dist_m == doctest::Approx(after.dist_m));
  CHECK(heard.pan == doctest::Approx(0));
  CHECK(heard.ahead == doctest::Approx(1));
  const auto returned = outside.listener.hear(square, after.at, -90);
  CHECK(returned.dist_m == doctest::Approx(before.dist_m));
  CHECK(returned.ahead == doctest::Approx(1));
  const auto person = inside.place(alley, npc, &talk);
  CHECK(person.dist_m == doctest::Approx(dist3(alley, trigger_nearest(talk, alley)) / 100));
  CHECK(inside.listener.hear(alley, person.at, 0).right == doctest::Approx(listener_spot(alley, talk.center, 0).right));
  const auto atDoor = inside.place({743, -2190, 87}, door.center, &door);
  CHECK(atDoor.inside);
  CHECK(atDoor.dist_m == 0);
  CHECK(dist3(atDoor.toward, inside.listener.apply(door.center)) == 0);
  CHECK(inside.place(talk.center, npc, &talk).inside);
  std::vector<SonarField::Item> items{{1, before.dist_m, 0}, {2, after.dist_m, 0},
                                      {3, outside.place(square, npc, &talk).dist_m, 1}, {4, person.dist_m, 1}};
  SonarField::choose(items, 10);
  REQUIRE(items.size() == 2);
  CHECK(items[0].id == 2);
  CHECK(items[1].id == 4);
}

TEST_CASE("field space: other floors, fields and unverified layouts stay physical") {
  for (auto space : {field_space(101, 141, 3, true), field_space(103, 111, 1, true),
                     field_space(123, 101, 3, true), field_space(103, 101, -1, true),
                     field_space(103, 101, 3, false)}) {
    CHECK(dist3(space.listener.apply(alley), alley) == 0);
    CHECK(dist3(space.place(square, door.center, &door).at, trigger_nearest(door, square)) == 0);
  }
  const Vec3 upper{100, -2030, 420};
  CHECK(dist3(outside.place(square, upper, nullptr).at, upper) == 0);
  CHECK(dist3(inside.place(alley, upper, nullptr).at, upper) == 0);
  CHECK(dist3(outside.place(square, {-190, -1700, 80}, nullptr).at, {-190, -1700, 80}) == 0);
}
