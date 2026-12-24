#pragma once

namespace p3a::core {
// The board can already have readable rows while its two animations still block cancel.
// Only Opening runs at menu speed. Keep the game's network timeout on its own clock.
enum class NetActionPhase { Download, Opening, Ready, Inactive };

constexpr NetActionPhase net_action_phase(int state, bool board_in, bool icon_in) {
  if (state == 3) return NetActionPhase::Download;
  if (state == 4) return NetActionPhase::Opening;
  if (state == 5) return board_in && icon_in ? NetActionPhase::Ready : NetActionPhase::Opening;
  return NetActionPhase::Inactive;
}
}  // namespace p3a::core
