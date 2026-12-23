#pragma once
#include "core/item_filter.h"
#include "screens/menu.h"

namespace p3a::screens {
// A filtered view of a game's list. Keep native slot numbers even for non-adjacent matches.
class ItemList {
 public:
  explicit ItemList(Mirror& list) : list_(list) {}
  void reset() { filters_ = {}; category_ = -1; }
  void remember(int i) { filters_.remember(i); }
  std::optional<ui::ControlId> step(int dir, const MenuScreen& screen);
  bool can_filter() const { return filters_.can_filter(); }
  std::string keys(const strings::Hint& base) const;
  // A filterable list wraps its rows in the selected filter's context.
  std::vector<int> begin(ui::GraphBuilder& b, const std::vector<int>& ids, int category = -1);
  void end(ui::GraphBuilder& b) const { if (can_filter()) b.pop_context(); }
 private:
  std::string key() const;
  Mirror& list_;
  core::ItemFilters filters_;
  int category_ = -1;
};
}  // namespace p3a::screens
