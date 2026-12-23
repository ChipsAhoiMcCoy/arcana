#pragma once

namespace p3a::core::area {
// The place banner (UIAccessInfoDraw) shares its state with the travel list.
class AreaBanner {
 public:
  enum class Action { Wait, Read, Keep };

  Action observe(int state, bool new_actor) {
    // Loading a save starts at 0 with the hero already present, before the room name is ready.
    // Travelling from another field starts at 13 (leaving) or 14 (loading).
    if (state == 0 || state == 13 || state == 14) {
      arriving_ = true;
      return Action::Wait;
    }
    if (state == 2 || state == 3) {
      arriving_ = false;
      return Action::Read;
    }
    // State 1 also opens the travel list from a settled field. Keep that field's name.
    if (new_actor) arriving_ = true;
    if (state == 1 && arriving_) return Action::Wait;
    return Action::Keep;
  }

 private:
  bool arriving_ = true;
};
}  // namespace p3a::core::area
