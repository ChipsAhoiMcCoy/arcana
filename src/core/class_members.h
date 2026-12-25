#pragma once
#include <vector>

namespace p3a::core {

// An object index belongs to at most one concrete class. Keep links by slot so
// recycling an index removes the old membership in constant time. No pointers,
// and memory is bounded by the high-water mark of the engine's object array.
class ClassMembers {
 public:
  void reset(int count) {
    links_.assign(count, Link{});
    heads_.assign(count, -1);
  }

  void assign(int index, int type) {
    if (index < 0 || type < 0) return;
    if (index >= (int)links_.size()) links_.resize(index + 1);
    if (type >= (int)heads_.size()) heads_.resize(type + 1, -1);
    Link& node = links_[index];
    if (node.type == type) return;
    if (node.prev >= 0) links_[node.prev].next = node.next;
    else if (node.type >= 0) heads_[node.type] = node.next;
    if (node.next >= 0) links_[node.next].prev = node.prev;
    node = {type, -1, heads_[type]};
    if (node.next >= 0) links_[node.next].prev = index;
    heads_[type] = index;
  }

  void append(int type, std::vector<int>& out) const {
    if (type < 0 || type >= (int)heads_.size()) return;
    for (int i = heads_[type]; i >= 0; i = links_[i].next) out.push_back(i);
  }

 private:
  struct Link { int type = -1, prev = -1, next = -1; };
  std::vector<Link> links_;
  std::vector<int> heads_;
};

}  // namespace p3a::core
