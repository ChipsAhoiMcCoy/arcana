#pragma once
#include "core/strings.h"
#include <vector>

namespace p3a::core {
// PressWait and PressWait_Astrea share a persistent level. Only the streamed set for the
// current episode identifies the artwork. Its Expansion level just adds actors.
inline strings::Tr title_art(bool episode, const std::vector<std::string>& levels) {
  for (const auto& level : levels) {
    if (episode) {
      if (level == "LV_Title_Before_Astrea") return strings::kTitleLounge;
      if (level == "LV_Title_After_Astrea") return strings::kTitleDorm;
    } else {
      if (level == "LV_Title_Before") return strings::kTitleClassroom;
      if (level == "LV_Title_After") return strings::kTitleDaylight;
    }
  }
  return {""};
}
}  // namespace p3a::core
