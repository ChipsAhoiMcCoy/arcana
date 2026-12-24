#include "core/field_space.h"
#include <cmath>

namespace p3a::core {
namespace {
Vec3 transform(Vec3 p, Vec3 from, Vec3 to, float yaw) {
  const float x = p.x - from.x, y = p.y - from.y;
  if (yaw == 0) return {to.x + x, to.y + y, p.z};
  if (yaw == -90) return {to.x + y, to.y - x, p.z};
  if (yaw == 90) return {to.x - y, to.y + x, p.z};
  const float a = yaw * kPi / 180.0f, c = std::cos(a), s = std::sin(a);
  return {to.x + c * x - s * y, to.y + s * x + c * y, p.z};
}
}  // namespace

Vec3 FieldTransform::apply(Vec3 p) const { return transform(p, physical, map, yaw); }
Vec3 FieldTransform::inverse(Vec3 p) const { return transform(p, map, physical, -yaw); }
Box FieldTransform::body(Box b) const {
  b.center = apply(b.center);
  b.yaw += yaw;
  return b;
}

float FieldTransform::bearing_to(Vec3 me, Vec3 target, float facing) const {
  return bearing(apply(me), target, facing + yaw);
}

ListenerSpot FieldTransform::hear(Vec3 me, Vec3 target, float facing) const {
  return listener_spot(apply(me), target, facing + yaw);
}

struct FieldSpace::Segment {
  int major, minor, part;
  Vec3 low, high;  // actor origins, never individual edges of a trigger
  FieldTransform transform;
};

FieldSpace field_space(int major, int minor, int part, bool standard_layout) {
  if (!standard_layout || part < 1 || part > 3) return {};
  // BF_OBJ_103_101_015. Start 1010 faces south, 1011 east. Lay 1011
  // due north of 1010, keeping their ground separation through the fade.
  // The triggers (square y=-1700, alley x=-30) are 110 and 75 cm from
  // their respective landings. Snapping either to the opposite landing
  // would discard the skipped distance and cannot fit the return trip.
  constexpr Vec3 square{-135, -1590}, alley{45, -2190};
  static const FieldSpace::Segment segments[] = {
    // The Hit and Npc levels span both parts. This footprint covers the
    // ground-level alley from its return slab to the door, below the shops.
    {103, 101, 3, {-60, -2420, -100}, {900, -1960, 200},
     {alley, {square.x, square.y - flat(square, alley)}, -kAlleyTurn}},
  };
  for (const auto& s : segments)
    if (major == s.major && minor == s.minor)
      return {&s, part == s.part ? s.transform : FieldTransform{}};
  return {};
}

const FieldTransform& FieldSpace::source(Vec3 p) const {
  static constexpr FieldTransform identity{};
  if (!segment) return identity;
  const auto& s = *segment;
  return p.x >= s.low.x && p.x <= s.high.x && p.y >= s.low.y && p.y <= s.high.y &&
         p.z >= s.low.z && p.z <= s.high.z ? s.transform : identity;
}

FieldPlace FieldSpace::place(Vec3 me, Vec3 actor, const Box* trigger) const {
  const Vec3 from = listener.apply(me);
  const auto& t = source(actor);
  if (!trigger) {
    const Vec3 at = t.apply(actor);
    return {at, at, dist3(from, at) / 100.0f, false};
  }
  const Box box = t.body(*trigger);
  const Vec3 at = trigger_nearest(box, from);
  const float d = dist3(from, at);
  return {at, d == 0 ? box.center : at, d / 100.0f, d == 0};
}
}  // namespace p3a::core
