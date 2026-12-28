#pragma once
#include <cstdint>
#include <map>
#include <string>
#include <utility>

namespace p3a::core {
// The full item id is (category << 12) | row. Different rows can share a display name
// even within one category, with different effects, prices and inventory counts.
struct ItemInfo {
  std::string category;
  uint32_t price = 0, sell = 0;
  uint16_t attack = 0, accuracy = 0, defence = 0, evasion = 0;
  uint16_t skill = 0;      // gear effect dialog, 0 for none
  uint16_t bonus[5] = {};  // Strength, Magic, Endurance, Agility, Luck
  uint16_t attr = 0xFFFF;  // weapon attack type
  int bag = -1, id = -1;
};

class ItemCatalog {
 public:
  void add(std::string name, ItemInfo info) {
    int id = info.id;
    rows_.try_emplace(id, std::move(name), std::move(info));
  }
  bool empty() const { return rows_.empty(); }
  void clear() { rows_.clear(); }
  std::string name_of(int id) const {
    auto it = rows_.find(id);
    return it == rows_.end() ? std::string() : it->second.name;
  }
  bool find(int id, ItemInfo& out) const {
    auto it = rows_.find(id);
    if (it == rows_.end()) return false;
    out = it->second.info;
    return true;
  }
  // Only the developer's name query lacks an id. Return the first matching row.
  int first_named(const std::string& name) const {
    for (const auto& [id, row] : rows_) if (row.name == name) return id;
    return -1;
  }

 private:
  struct Row { std::string name; ItemInfo info; };
  std::map<int, Row> rows_;
};
}  // namespace p3a::core
