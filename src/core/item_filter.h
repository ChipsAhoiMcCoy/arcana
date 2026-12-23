#pragma once
#include <array>
#include <cstdint>
#include <vector>

namespace p3a::core {
// One consumable can both heal and cure, or damage and inflict an ailment.
enum class ItemFilter { All, Recovery, Damage, Ailments, Support, Protection, Other, Count };
using ItemEffects = unsigned;
constexpr ItemEffects effect(ItemFilter f) { return 1u << static_cast<int>(f); }
ItemEffects item_effects(int target_area, int hp_type, int sp_type, uint32_t status, uint32_t support);

struct ItemRow {
  int id;
  ItemEffects effects;
};

// Positions in the navigator are dense. Every row still identifies the original game cursor.
class ItemFilters {
 public:
  void update(std::vector<ItemRow> rows);
  bool can_filter() const { return available_ != 0; }
  void remember(int cursor);
  bool step(int dir, int cursor);
  ItemFilter current() const { return current_; }
  bool includes(int cursor) const;
  int start(int game_cursor) const;
 private:
  ItemEffects available_ = 0;
  ItemFilter current_ = ItemFilter::All;
  struct Place { int id = 0, cursor = -1; };
  std::array<Place, static_cast<int>(ItemFilter::Count)> remembered_{};
  std::vector<ItemRow> rows_;
};
}  // namespace p3a::core
