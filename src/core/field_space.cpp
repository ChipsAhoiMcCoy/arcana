#include "core/field_space.h"
#include <cmath>

namespace p3a::core {
namespace {
constexpr Vec3 square{-135, -1590}, alley{45, -2190};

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
  bool contains(Vec3 p) const {
    return p.x >= low.x && p.x <= high.x && p.y >= low.y && p.y <= high.y && p.z >= low.z && p.z <= high.z;
  }
};

FieldSpace field_space(int major, int minor, int part, bool standard_layout) {
  if (!standard_layout || part < 1 || part > 3) return {};
  // BF_OBJ_103_101_015. Start 1010 faces south, 1011 east. Lay 1011
  // due north of 1010, keeping their ground separation through the fade.
  // The triggers (square y=-1700, alley x=-30) are 110 and 75 cm from
  // their respective landings. Snapping either to the opposite landing
  // would discard the skipped distance and cannot fit the return trip.
  static const FieldSpace::Segment segments[] = {
    // The Hit and Npc levels span both parts. This footprint covers the
    // ground-level alley from its return slab to the door, below the shops.
    {103, 101, 3, {-60, -2420, -100}, {900, -1960, 200},
     {alley, {square.x, square.y - flat(square, alley)}, -kAlleyTurn}},
  };
  for (const auto& s : segments)
    if (major == s.major && minor == s.minor)
      return {&s, part == s.part ? s.transform : FieldTransform{}, part};
  return {};
}

const FieldTransform& FieldSpace::source(Vec3 p) const {
  static constexpr FieldTransform identity{};
  return segment && segment->contains(p) ? segment->transform : identity;
}

AlleyCrossing FieldSpace::crossing(Vec3 from, Vec3 target) const {
  if (!segment || (part != 1 && part != 3)) return AlleyCrossing::None;
  // The two walk-in slabs of BF_OBJ_103_101_015. Allow for the capsule and the
  // last step before input was disabled. A detour into the wrong exit still ends the walk.
  const bool in_alley = part == 3;
  if (in_alley == segment->contains(target)) return AlleyCrossing::None;
  const Box slab = in_alley ? Box{{-30, -2190, 70}, {26, 224, 64}}
                            : Box{{-190, -1700, 80}, {176, 26, 64}};
  if (!box_holds(slab, from, 75, 85)) return AlleyCrossing::None;
  return in_alley ? AlleyCrossing::Leave : AlleyCrossing::Enter;
}

bool FieldSpace::landed(AlleyCrossing crossing, Vec3 me) const {
  if (!segment || crossing == AlleyCrossing::None) return false;
  const bool entering = crossing == AlleyCrossing::Enter;
  return part == (entering ? 3 : 1) && flat(me, entering ? alley : square) < 100 &&
         me.z >= segment->low.z && me.z <= segment->high.z;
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
