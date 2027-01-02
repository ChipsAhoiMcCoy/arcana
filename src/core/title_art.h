#pragma once
#include "core/strings.h"
#include <string_view>
#include <vector>

namespace p3a::core {
// The prompt and menu share the artwork. The state identifies the episode and
// its streamed level identifies the design. Expansion levels just add actors.
inline strings::Tr title_art(std::string_view state, const std::vector<std::string>& levels) {
  const bool episode = state == "PressWait_Astrea" || state == "Select_Astrea";
  if (!episode && state != "PressWait" && state != "Select") return {""};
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
