#include "core/field_space.h"
#include <cmath>

namespace p3a::core {
namespace {
constexpr Vec3 square{-135, -1590};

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
  Vec3 low, high;  // actor origins, never individual edges of a trigger
  FieldTransform transform;
  Box return_slab;
  bool contains(Vec3 p) const {
    return p.x >= low.x && p.x <= high.x && p.y >= low.y && p.y <= high.y && p.z >= low.z && p.z <= high.z;
  }
};

MallLayout mall_layout(const std::vector<std::string>& levels) {
  MallLayout layout = MallLayout::Unknown;
  for (const auto& level : levels) {
    if (!level.starts_with("LV_F103_101_AreaChange")) continue;
    // During a layout change don't mix an old entrance with a new landing.
    if (layout != MallLayout::Unknown) return MallLayout::Unknown;
    if (level == "LV_F103_101_AreaChange") layout = MallLayout::Standard;
    else if (level == "LV_F103_101_AreaChange_KeyFree_Event_350" ||
             level == "LV_F103_101_AreaChange_KeyFree_Event_475" ||
             level == "LV_F103_101_AreaChange_KeyFree_Event_600") layout = MallLayout::Event;
    else return MallLayout::Unknown;
  }
  return layout;
}

FieldSpace field_space(int major, int minor, int part, MallLayout layout) {
  if (major != 103 || minor != 101 || part < 1 || part > 3 || layout == MallLayout::Unknown) return {};
  // Lay the east-facing alley start due north of 1010, keeping the distance
  // skipped by the fade. The return trigger and the landing move independently.
  auto passage = [](Vec3 alley, float return_x, float yaw) {
    return FieldSpace::Segment{{return_x - 30, -2420, -100}, {900, -1960, 200},
      {alley, {square.x, square.y - flat(square, alley)}, -kAlleyTurn},
      {{return_x, -2190, 70}, {224, 26, 64}, yaw}};
  };
  static const auto standard = passage({45, -2190}, -30, 90);  // 1011
  static const auto event = passage({-35, -2190}, -170, 60);   // 3011, including event 600 via 475's script
  const auto& s = layout == MallLayout::Event ? event : standard;
  return {&s, part == 3 ? s.transform : FieldTransform{}, part};
}

const FieldTransform& FieldSpace::source(Vec3 p) const {
  static constexpr FieldTransform identity{};
  return segment && segment->contains(p) ? segment->transform : identity;
}

AlleyCrossing FieldSpace::crossing(Vec3 from, Vec3 target) const {
  if (!segment || (part != 1 && part != 3)) return AlleyCrossing::None;
  // The passage's two walk-in slabs. Allow for the capsule and the
  // last step before input was disabled. A detour into the wrong exit still ends the walk.
  const bool in_alley = part == 3;
  if (in_alley == segment->contains(target)) return AlleyCrossing::None;
  const Box slab = in_alley ? segment->return_slab : Box{{-190, -1700, 80}, {176, 26, 64}};
  if (!box_holds(slab, from, 75, 85)) return AlleyCrossing::None;
  return in_alley ? AlleyCrossing::Leave : AlleyCrossing::Enter;
}

bool FieldSpace::landed(AlleyCrossing crossing, Vec3 me) const {
  if (!segment || crossing == AlleyCrossing::None) return false;
  const bool entering = crossing == AlleyCrossing::Enter;
  return part == (entering ? 3 : 1) && flat(me, entering ? segment->transform.physical : square) < 100 &&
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
