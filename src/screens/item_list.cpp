#include "screens/item_list.h"
#include "screens/util.h"
#include "dat.h"
#include "watch.h"
#include <format>

namespace p3a::screens {
namespace {
// FCommonItemList.skillId indexes DatSkillNormal in both stories. Resolve the reflected columns once
// per build. No game strings or hard-coded item numbers, and no table pointers kept across frames.
struct Effects {
  ue::TableRows common, skills;
  int skill = -1, area = -1, hp = -1, sp = -1, status = -1, support = -1;

  Effects() {
    static const int items = watch::want("CommonItemListTable", true);
    static const int normal = watch::want("DatSkillNormalTable", true);
    if (auto* t = dat::find(items, "DatItemCommonDataAsset")) common = ue::table_rows(t);
    if (auto* t = dat::find(normal, "DatSkillNormalDataAsset")) skills = ue::table_rows(t);
    if (!common || !skills) return;
    skill = ue::offset_of(common.row, "skillId");
    if (skill < 0) skill = ue::offset_of(common.row, "SkillID");
    area = ue::offset_of(skills.row, "targetarea");
    hp = ue::offset_of(skills.row, "hptype");
    sp = ue::offset_of(skills.row, "sptype");
    status = ue::offset_of(skills.row, "BadStatus");
    if (status < 0) status = ue::offset_of(skills.row, "badstatus");
    support = ue::offset_of(skills.row, "support");
  }
  core::ItemEffects read(int id) const {
    const auto other = core::effect(core::ItemFilter::Other);
    if ((id >> 12) != 4 || !common || !skills || skill < 0 || area < 0 || hp < 0 || sp < 0 || status < 0 || support < 0)
      return other;
    auto* row = common.at(id & 0xfff);
    int n = row ? *(uint16_t*)(row + skill) : 0;
    auto* r = n ? skills.at(n) : nullptr;
    if (!r) return other;
    return core::item_effects(r[area], r[hp], r[sp], *(uint32_t*)(r + status), *(uint32_t*)(r + support));
  }
};
}  // namespace

std::string ItemList::key() const {
  return std::format("items.{}.{}", category_, static_cast<int>(filters_.current()));
}

std::string ItemList::keys(const strings::Hint& base) const {
  std::string hint = base();
  if (can_filter()) hint += std::string("\n") + strings::kItemFilterKeys();
  return hint;
}

std::optional<ui::ControlId> ItemList::step(int dir, const MenuScreen& screen) {
  if (!filters_.step(dir, screen.focused_row(list_.key))) return {};
  // A filter change is the player's move. Drive the highlight to the new start, even if the old
  // game cursor also happens to match the new filter.
  list_.rekey_unfollowed(key());
  const int start = filters_.start(-1);
  // Camp and battle play the cue when the highlight moves. A new filter can keep the same native row.
  if (start >= 0 && list_.cursor() == start) cursor_sound();
  return MenuScreen::slot(list_.key, start);
}

std::vector<int> ItemList::begin(ui::GraphBuilder& b, const std::vector<int>& ids, int category) {
  if (category_ != category) {
    filters_ = {};
    category_ = category;
  }
  Effects effects;
  std::vector<core::ItemRow> rows;
  rows.reserve(ids.size());
  for (int id : ids) rows.push_back({id, effects.read(id)});
  filters_.update(std::move(rows));
  list_.key = key();
  std::vector<int> matches;
  for (int i = 0; i < (int)ids.size(); ++i)
    if (filters_.includes(i)) matches.push_back(i);
  static_assert(std::size(strings::kItemFilters) == static_cast<int>(core::ItemFilter::Count));
  if (can_filter()) b.push_context(strings::kItemFilters[static_cast<int>(filters_.current())].c_str());
  int start = filters_.start(list_.cursor());
  if (start >= 0) b.set_start(MenuScreen::slot(list_.key, start));
  return matches;
}
}  // namespace p3a::screens
