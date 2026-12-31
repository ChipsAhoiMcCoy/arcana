#pragma once
#include "core/strings.h"

namespace p3a::core {
struct SaveProgress {
  int month, day;
  bool good_end, bad_end;
  bool episode_save, episode_clear, heartless_clear;
};

// BP_SaveLoadDraw uses the same date check for selected and unselected rows.
// The ending flags persist after carry-over. Episode Aigis draws separate badges.
inline std::string save_slot_text(SaveProgress p, std::string_view who, std::string_view details,
                                  std::string_view play_time) {
  std::string line(who);
  if (p.episode_save) {
    if (p.heartless_clear) line += strings::kHeartlessClear + ", ";
    else if (p.episode_clear) line += strings::kGameCleared + ", ";
  } else if (p.good_end || p.bad_end) {
    if (p.month == 3 && p.day == 5) return std::format("{}{}, {}", who, strings::kClearData, play_time);
    line += strings::kNewGamePlus + ", ";
  }
  return std::format("{}{}, {}", line, details, play_time);
}
}  // namespace p3a::core
