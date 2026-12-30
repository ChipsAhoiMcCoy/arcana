#pragma once
#include "core/listener.h"
#include <string>
#include <vector>

namespace p3a::core {
// Physical to accessibility coordinates, in cm. Rotate about the physical anchor
// and place it at the map anchor. Height, sizes and handedness are unchanged.
struct FieldTransform {
  Vec3 physical{}, map{};
  float yaw = 0;
  Vec3 apply(Vec3 p) const;
  Vec3 inverse(Vec3 p) const;
  Box body(Box b) const;
  // Physical ear and facing (including the camera turn), already mapped target.
  float bearing_to(Vec3 me, Vec3 target, float facing) const;
  ListenerSpot hear(Vec3 me, Vec3 target, float facing) const;
};

inline constexpr float kAlleyTurn = 90.0f;  // physical turn of north, shared with the camera
enum class AlleyCrossing { None, Enter, Leave };

// A place in accessibility coordinates. Inside a trigger, listen at the hero
// (centred) but point the compass and stick toward the trigger's centre.
struct FieldPlace {
  Vec3 at, toward;
  float dist_m;
  bool inside;
};

struct FieldSpace {
  struct Segment;
  const Segment* segment = nullptr;
  FieldTransform listener{};
  int part = 0;
  const FieldTransform& source(Vec3 actor) const;
  FieldPlace place(Vec3 me, Vec3 actor, const Box* trigger) const;
  // Physical coordinates just before the field takes control and when it gives control back.
  AlleyCrossing crossing(Vec3 from, Vec3 target) const;
  bool landed(AlleyCrossing crossing, Vec3 me) const;
};

// Identify the pair of landings by the visible AreaChange level. Unknown = identity.
enum class MallLayout { Unknown, Standard, Event };
MallLayout mall_layout(const std::vector<std::string>& levels);
FieldSpace field_space(int major, int minor, int part, MallLayout layout);
}  // namespace p3a::core
