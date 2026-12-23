#include "core/item_filter.h"
#include <utility>

namespace p3a::core {
ItemEffects item_effects(int area, int hp, int sp, uint32_t status, uint32_t support) {
  // DatSkillNormal. Death is the revival / instant kill bit, separate from ordinary ailments.
  constexpr uint32_t death = 0x80000, mirrors = 0x4000 | 0x8000;
  ItemEffects mask = 0;
  if (area == 1 && (hp || sp || (status & death))) mask |= effect(ItemFilter::Recovery);
  if (area == 2 && (hp || sp || (status & death))) mask |= effect(ItemFilter::Damage);
  if (status & ~death) mask |= effect(ItemFilter::Ailments);
  if (support & ~mirrors) mask |= effect(ItemFilter::Support);
  if (support & mirrors) mask |= effect(ItemFilter::Protection);
  return mask ? mask : effect(ItemFilter::Other);
}

void ItemFilters::update(std::vector<ItemRow> rows) {
  rows_ = std::move(rows);
  // A temporary empty list during opening must not discard the filter on return from targeting.
  if (!rows_.empty() && start(-1) < 0) current_ = ItemFilter::All;
}

bool ItemFilters::includes(int i) const {
  return i >= 0 && i < (int)rows_.size() &&
         (current_ == ItemFilter::All || (rows_[i].effects & effect(current_)));
}

void ItemFilters::remember(int cursor) {
  if (includes(cursor)) remembered_[static_cast<int>(current_)] = {rows_[cursor].id, cursor};
}

int ItemFilters::start(int game_cursor) const {
  Place saved = remembered_[static_cast<int>(current_)];
  int next = -1, last = -1;
  for (int i = 0; i < (int)rows_.size(); ++i) {
    if (!includes(i)) continue;
    if (saved.cursor >= 0 && rows_[i].id == saved.id) return i;
    if (next < 0 && i >= saved.cursor) next = i;
    last = i;
  }
  // A used-up stack has vanished. Prefer the following match, then the last one left.
  if (saved.cursor < 0 && includes(game_cursor)) return game_cursor;
  return next >= 0 ? next : last;
}

bool ItemFilters::step(int dir, int cursor) {
  remember(cursor);
  constexpr int count = static_cast<int>(ItemFilter::Count);
  ItemFilter old = current_;
  do {
    current_ = static_cast<ItemFilter>((static_cast<int>(current_) + dir + count) % count);
    if (current_ == old) return false;
  } while (start(-1) < 0);
  return true;
}
}  // namespace p3a::core
