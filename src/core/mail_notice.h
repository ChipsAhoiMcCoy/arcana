#pragma once
#include <array>
#include <bitset>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace p3a::core {
// The game appends mail until it resets the inbox. Keep each unread ID in its original slot:
// a reset and fresh deliveries can happen in the same frame, with no change in unread count.
inline constexpr size_t kMailSlots = 20;
using UnreadMail = std::array<std::optional<uint16_t>, kMailSlots>;

class MailNotice {
 public:
  // The first snapshot after a load is silent. Drop a held notice if that mail was opened.
  bool observe(const UnreadMail& unread) {
    if (previous_) {
      for (size_t i = 0; i < unread.size(); ++i)
        if (unread[i] != (*previous_)[i]) pending_[i] = unread[i].has_value();
    }
    previous_ = unread;
    return pending_.any();
  }

  // An arrival and the standalone callout share one notice, even for several deliveries.
  bool take(bool can_open) {
    if (!can_open || pending_.none()) return false;
    pending_.reset();
    return true;
  }

 private:
  std::optional<UnreadMail> previous_;
  std::bitset<kMailSlots> pending_;
};
}  // namespace p3a::core
