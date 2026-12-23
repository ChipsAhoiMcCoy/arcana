#pragma once
#include "core/strings.h"

namespace p3a::core::ad {
inline constexpr std::string_view kKoromaruWalk = "LS_Event_Cmmu_600_850_C";

// The sequence calls its companion Aigis. Event_Cmmu_600_850_init replaces
// BindActor_PTFriend by date, before the first line of dialogue.
inline strings::Tr walk_companion(int month, int day) {
  if (month < 1 || month > 12 || day < 1 || day > 31) return strings::kWalkFriend;
  switch (month * 100 + day) {
    case 815: case 1005: case 107: return strings::kAigis;
    case 823: case 927: return strings::kAkihiko;
    case 827: case 1227: return strings::kJunpei;
    case 829: case 1221: return strings::kFuuka;
    case 830: case 1222: case 116: return strings::kMitsuru;
    case 916: case 923: return strings::kShinjiro;
    case 1010: case 1031: case 1120: return strings::kKen;
    case 1101: case 1223: return strings::kYukari;
    default: return strings::kWalkFriend;
  }
}

inline void fill_companion(std::string& line, std::string_view name) {
  constexpr std::string_view slot = "{companion}";
  if (auto pos = line.find(slot); pos != std::string::npos) line.replace(pos, slot.size(), name);
}
}  // namespace p3a::core::ad
