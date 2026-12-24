#include "doctest.h"
#include "core/boxes.h"
#include <cmath>
#include <vector>

using namespace p3a::core;

TEST_CASE("boxes: distances on the ground and in space") {
  CHECK(flat(Vec3{0, 0, 0}, Vec3{3, 4, 100}) == doctest::Approx(5.0f));   // height does not count
  CHECK(flat(Vec3{-1, -1, 0}, Vec3{-1, -1, 50}) == doctest::Approx(0.0f));
  CHECK(dist3(Vec3{0, 0, 0}, Vec3{2, 3, 6}) == doctest::Approx(7.0f));
  CHECK(dist3(Vec3{1, 2, 3}, Vec3{1, 2, 3}) == doctest::Approx(0.0f));
}

TEST_CASE("boxes: the angle between two headings") {
  CHECK(angle_diff(90.0f, 90.0f) == doctest::Approx(0.0f));
  CHECK(angle_diff(10.0f, 350.0f) == doctest::Approx(20.0f));     // across north
  CHECK(angle_diff(-170.0f, 170.0f) == doctest::Approx(20.0f));   // across south, Unreal's -180..180 yaws
  CHECK(angle_diff(0.0f, 180.0f) == doctest::Approx(180.0f));
  CHECK(angle_diff(30.0f, -60.0f) == doctest::Approx(90.0f));
}

TEST_CASE("boxes: the heading of a ground offset, Unreal's yaw") {
  CHECK(heading(1, 0) == doctest::Approx(0.0f));      // along +x
  CHECK(heading(0, 5) == doctest::Approx(90.0f));     // along +y
  CHECK(heading(0, -5) == doctest::Approx(-90.0f));
  CHECK(heading(-3, 0) == doctest::Approx(180.0f));
  CHECK(heading(10, 10) == doctest::Approx(45.0f));
  CHECK(heading(2, -2) == std::atan2(-2.0f, 2.0f) * 180.0f / kPi);   // the expression it replaced, exactly
}

TEST_CASE("box_holds: a point in an unturned box, its edge included") {
  Box b{Vec3{0, 0, 0}, Vec3{100, 50, 20}, 0};
  CHECK(box_holds(b, Vec3{99, 0, 0}, 0, 0));
  CHECK(box_holds(b, Vec3{100, 0, 0}, 0, 0));
  CHECK_FALSE(box_holds(b, Vec3{101, 0, 0}, 0, 0));
  CHECK(box_holds(b, Vec3{0, -49, 0}, 0, 0));
  CHECK_FALSE(box_holds(b, Vec3{0, -51, 0}, 0, 0));
}

TEST_CASE("box_holds: grown and shrunk on the ground, grown in height") {
  Box b{Vec3{10, 20, 30}, Vec3{100, 50, 20}, 0};
  CHECK(box_holds(b, Vec3{114, 20, 30}, 5, 0));        // 104 from the middle, grown to 105
  CHECK_FALSE(box_holds(b, Vec3{116, 20, 30}, 5, 0));
  CHECK(box_holds(b, Vec3{104, 20, 30}, -5, 0));       // 94 from the middle, shrunk to 95
  CHECK_FALSE(box_holds(b, Vec3{107, 20, 30}, -5, 0));
  CHECK_FALSE(box_holds(b, Vec3{10, 20, 55}, 0, 0));   // 25 above the middle, half height 20
  CHECK(box_holds(b, Vec3{10, 20, 55}, 0, 10));
  CHECK_FALSE(box_holds(b, Vec3{10, 20, 0}, 0, 5));    // and below
}

TEST_CASE("box_holds: a turned box") {
  // A long thin box turned a quarter: its length runs along y.
  Box quarter{Vec3{0, 0, 0}, Vec3{100, 10, 50}, 90};
  CHECK(box_holds(quarter, Vec3{0, 90, 0}, 0, 0));
  CHECK(box_holds(quarter, Vec3{0, -90, 0}, 0, 0));
  CHECK_FALSE(box_holds(quarter, Vec3{90, 0, 0}, 0, 0));
  // Turned an eighth: its length runs along the diagonal.
  Box eighth{Vec3{0, 0, 0}, Vec3{100, 10, 50}, 45};
  CHECK(box_holds(eighth, Vec3{60, 60, 0}, 0, 0));
  CHECK_FALSE(box_holds(eighth, Vec3{60, -60, 0}, 0, 0));
  CHECK(box_holds(eighth, Vec3{60, -60, 0}, 80, 0));   // 85 off its line, grown to 90
}

TEST_CASE("box_meets_body: a body touching the box's sides, corners and height") {
  // The strike's box as measured on floor 5: 90 x 60 x 50 half sizes, and a Shadow's body, 1 m round, 2 m tall.
  Box b{Vec3{0, 0, 0}, Vec3{90, 60, 50}, 0};
  CHECK(box_meets_body(b, Vec3{0, 0, 0}, 100, 100));          // inside
  CHECK(box_meets_body(b, Vec3{190, 0, 0}, 100, 100));        // its edge on the box's far side
  CHECK_FALSE(box_meets_body(b, Vec3{191, 0, 0}, 100, 100));
  CHECK(box_meets_body(b, Vec3{0, -160, 0}, 100, 100));       // and on a long side
  CHECK_FALSE(box_meets_body(b, Vec3{0, -161, 0}, 100, 100));
  // Off a corner the body is round: 60 + 60 off both sides is 85 away, inside its 100; 75 + 75 is 106, outside.
  CHECK(box_meets_body(b, Vec3{150, 120, 0}, 100, 100));
  CHECK_FALSE(box_meets_body(b, Vec3{165, 135, 0}, 100, 100));
  // Heights: the body's 100 above and below its middle against the box's 50.
  CHECK(box_meets_body(b, Vec3{0, 0, 150}, 100, 100));
  CHECK_FALSE(box_meets_body(b, Vec3{0, 0, 151}, 100, 100));
  CHECK_FALSE(box_meets_body(b, Vec3{0, 0, -151}, 100, 100));
}

TEST_CASE("box_meets_body: a turned box") {
  // Turned a quarter: its 90 runs along y, so a body 150 east is 90 + 60 off its narrow side.
  Box quarter{Vec3{0, 0, 0}, Vec3{90, 60, 50}, 90};
  CHECK(box_meets_body(quarter, Vec3{0, 190, 0}, 100, 100));
  CHECK_FALSE(box_meets_body(quarter, Vec3{0, 191, 0}, 100, 100));
  CHECK(box_meets_body(quarter, Vec3{160, 0, 0}, 100, 100));
  CHECK_FALSE(box_meets_body(quarter, Vec3{161, 0, 0}, 100, 100));
}

TEST_CASE("sphere_meets_body: Yukari's talk sphere on the July beach") {
  // Measured 2026-12-04: a 60 cm sphere at her feet (z -130), the hero's capsule 26.5 round and 85 half high, and
  // her own body keeping his middle 74 cm off. Her prompt was up at these heights and not at the others.
  const Vec3 c{0, 0, -130};
  CHECK(sphere_meets_body(c, 60, Vec3{74, 0, -29}, 26.5f, 85));
  CHECK(sphere_meets_body(c, 60, Vec3{74, 0, -38}, 26.5f, 85));
  CHECK_FALSE(sphere_meets_body(c, 60, Vec3{74, 0, -25}, 26.5f, 85));   // the sand above her: where the walk stopped
  CHECK_FALSE(sphere_meets_body(c, 60, Vec3{79, 0, -17}, 26.5f, 85));
  // His lower end level with her feet (middle 58.5 above), the reach is the two radii; `into` asks for that much overlap.
  CHECK(sphere_meets_body(c, 60, Vec3{86, 0, -71.5f}, 26.5f, 85));
  CHECK_FALSE(sphere_meets_body(c, 60, Vec3{86, 0, -71.5f}, 26.5f, 85, 5));
  CHECK_FALSE(sphere_meets_body(c, 60, Vec3{87, 0, -71.5f}, 26.5f, 85));
  CHECK(sphere_meets_body(c, 60, Vec3{0, 0, -50}, 26.5f, 85));   // standing in it
}

TEST_CASE("turned_about: the strike's box swung round the hero") {
  // The box 84 ahead of a hero at (100, 200) facing east (yaw 0).
  Box b{Vec3{184, 200, 10}, Vec3{90, 60, 50}, 0};
  Box north = turned_about(b, Vec3{100, 200, 0}, 90);   // turned to face +y
  CHECK(north.center.x == doctest::Approx(100.0f).epsilon(0.001));
  CHECK(north.center.y == doctest::Approx(284.0f));
  CHECK(north.center.z == doctest::Approx(10.0f));        // its height kept
  CHECK(north.yaw == doctest::Approx(90.0f));
  CHECK(north.extent.x == doctest::Approx(90.0f));
  Box west = turned_about(b, Vec3{100, 200, 0}, 180);
  CHECK(west.center.x == doctest::Approx(16.0f));
  CHECK(west.center.y == doctest::Approx(200.0f).epsilon(0.001));
  // A Shadow 2.5 m behind the hero: out of the box as he stands, in it once he turns (2.5 m < 84 + 90 + 100).
  Vec3 shadow{-150, 200, 0};
  CHECK_FALSE(box_meets_body(b, shadow, 100, 100));
  CHECK(box_meets_body(west, shadow, 100, 100));
  // And 2.8 m behind: past the reach whichever way he faces.
  CHECK_FALSE(box_meets_body(west, Vec3{-180, 200, 0}, 100, 100));
}

TEST_CASE("boxes_meet: unturned boxes apart, overlapping and touching") {
  Box a{Vec3{0, 0, 0}, Vec3{10, 10, 10}, 0};
  CHECK_FALSE(boxes_meet(a, Box{Vec3{25, 0, 0}, Vec3{10, 10, 10}, 0}));
  CHECK(boxes_meet(a, Box{Vec3{19, 0, 0}, Vec3{10, 10, 10}, 0}));
  CHECK(boxes_meet(a, Box{Vec3{20, 0, 0}, Vec3{10, 10, 10}, 0}));     // edges touching
  CHECK(boxes_meet(a, Box{Vec3{20, 20, 0}, Vec3{10, 10, 10}, 0}));    // corners touching
  CHECK_FALSE(boxes_meet(a, Box{Vec3{0, 21, 0}, Vec3{10, 10, 10}, 0}));
  CHECK(boxes_meet(a, a));
}

TEST_CASE("boxes_meet: heights must overlap") {
  Box a{Vec3{0, 0, 0}, Vec3{10, 10, 10}, 0};
  CHECK_FALSE(boxes_meet(a, Box{Vec3{0, 0, 25}, Vec3{10, 10, 10}, 0}));
  CHECK(boxes_meet(a, Box{Vec3{0, 0, 20}, Vec3{10, 10, 10}, 0}));   // one standing on the other
  CHECK(boxes_meet(a, Box{Vec3{0, 0, -15}, Vec3{10, 10, 10}, 0}));
}

TEST_CASE("boxes_meet: turned boxes") {
  Box a{Vec3{0, 0, 0}, Vec3{10, 10, 10}, 0};
  // Side by side these are 3 apart; turned an eighth, the second one's corner reaches into the first.
  CHECK_FALSE(boxes_meet(a, Box{Vec3{23, 0, 0}, Vec3{10, 10, 10}, 0}));
  CHECK(boxes_meet(a, Box{Vec3{23, 0, 0}, Vec3{10, 10, 10}, 45}));
  CHECK(boxes_meet(Box{Vec3{23, 0, 0}, Vec3{10, 10, 10}, 45}, a));
  // Off the first one's corner: the turned box's outline spans both of the first one's sides, yet they are apart.
  CHECK_FALSE(boxes_meet(a, Box{Vec3{20, 20, 0}, Vec3{10, 10, 10}, 45}));
  CHECK_FALSE(boxes_meet(Box{Vec3{20, 20, 0}, Vec3{10, 10, 10}, 45}, a));
  // A full turn changes nothing.
  CHECK(boxes_meet(a, Box{Vec3{19, 0, 0}, Vec3{10, 10, 10}, 360}));
  CHECK_FALSE(boxes_meet(a, Box{Vec3{25, 0, 0}, Vec3{10, 10, 10}, 360}));
}

TEST_CASE("boxes_meet: the strike's reach against a breakable") {
  // The hero at the origin facing yaw 180 (down the x axis): the strike's box is centred 84 cm ahead of him, 90 deep,
  // 60 to each side, 50 up and down. A breakable's own box is 40 x 40 x 75.
  Box strike{Vec3{-84, 0, 0}, Vec3{90, 60, 50}, 180};
  CHECK(boxes_meet(strike, Box{Vec3{-130, 0, 0}, Vec3{40, 40, 75}, 0}));        // 1.3 m ahead
  CHECK_FALSE(boxes_meet(strike, Box{Vec3{-300, 0, 0}, Vec3{40, 40, 75}, 0}));  // 3 m ahead
  CHECK(boxes_meet(strike, Box{Vec3{-130, 0, 0}, Vec3{40, 40, 75}, 30}));       // however the breakable is turned
  CHECK_FALSE(boxes_meet(strike, Box{Vec3{-300, 0, 0}, Vec3{40, 40, 75}, 30}));
  CHECK_FALSE(boxes_meet(strike, Box{Vec3{130, 0, 0}, Vec3{40, 40, 75}, 0}));   // 1.3 m behind him
  CHECK(boxes_meet(strike, Box{Vec3{-84, 95, 0}, Vec3{40, 40, 75}, 0}));        // beside the reach, overlapping its side
  CHECK_FALSE(boxes_meet(strike, Box{Vec3{-84, 105, 0}, Vec3{40, 40, 75}, 0}));
}

TEST_CASE("interaction distance: a talk sphere reaches into sonar range before its centre") {
  const Box talk{{686, -2300, -4}, {84, 84, 84}, 0, 120};
  const Vec3 square{-135, -1590, 87};
  const Vec3 near = trigger_nearest(talk, square);
  CHECK(dist3(square, talk.center) > 1000);
  CHECK(dist3(square, near) < 1000);
  CHECK(dist3(near, talk.center) == doctest::Approx(120.0f));
  CHECK(dist3(square, near) == doctest::Approx(dist3(square, talk.center) - 120.0f));
  CHECK(dist3(talk.center, trigger_nearest(talk, talk.center)) == 0);
}

TEST_CASE("interaction distance: a wide exit reaches past the scan's look-ahead") {
  const Box exit{{1670, -1710, 95}, {80, 1055, 100}, 90};
  const Vec3 street{755, -1350, 87};
  CHECK(dist3(street, exit.center) > 800);
  CHECK(dist3(street, trigger_nearest(exit, street)) == doctest::Approx(280.0f));
}

TEST_CASE("box_nearest: the side, the corner, and inside") {
  Box b{Vec3{0, 0, 0}, Vec3{400, 50, 100}, 0};   // a long counter, 8 m by 1 m
  Vec3 n = box_nearest(b, Vec3{300, 200, 0});   // beside its far end: straight across, not to the middle
  CHECK(n.x == doctest::Approx(300.0f)); CHECK(n.y == doctest::Approx(50.0f)); CHECK(n.z == doctest::Approx(0.0f));
  n = box_nearest(b, Vec3{600, -200, 300});     // off a corner, above it
  CHECK(n.x == doctest::Approx(400.0f)); CHECK(n.y == doctest::Approx(-50.0f)); CHECK(n.z == doctest::Approx(100.0f));
  n = box_nearest(b, Vec3{10, 20, 30});         // inside: the point itself
  CHECK(n.x == doctest::Approx(10.0f)); CHECK(n.y == doctest::Approx(20.0f)); CHECK(n.z == doctest::Approx(30.0f));
}

TEST_CASE("box_nearest: a turned box") {
  Box b{Vec3{100, 100, 0}, Vec3{400, 50, 100}, 90};   // the counter turned to run along y
  Vec3 n = box_nearest(b, Vec3{300, 400, 0});        // to its right, near its far end
  CHECK(n.x == doctest::Approx(150.0f)); CHECK(n.y == doctest::Approx(400.0f));
  n = box_nearest(b, Vec3{100, 900, 0});             // past its end
  CHECK(n.x == doctest::Approx(100.0f)); CHECK(n.y == doctest::Approx(500.0f));
}
