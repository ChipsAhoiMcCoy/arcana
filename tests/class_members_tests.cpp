#include "doctest.h"
#include "core/class_members.h"
#include <algorithm>

TEST_CASE("late watches can combine class buckets after object slots are reused") {
  p3a::core::ClassMembers members;
  members.assign(0, 30);
  members.assign(1, 30);
  members.assign(9, 30);
  members.assign(9, 30);
  members.assign(10000, 10001);
  members.assign(1, 2);   // middle
  members.assign(9, 3);   // head
  members.assign(0, 3);   // last
  members.assign(9, 2);   // tail
  std::vector<int> out;
  members.append(30, out);
  members.append(50000, out);
  CHECK(out.empty());
  members.append(2, out);
  members.append(3, out);
  std::sort(out.begin(), out.end());
  CHECK(out == std::vector<int>{0, 1, 9});
  members.append(10001, out);
  CHECK(out.back() == 10000);
  members.reset(100);
  out.clear();
  members.append(2, out);
  members.append(10001, out);
  CHECK(out.empty());
  members.assign(2, 3);
  members.append(3, out);
  CHECK(out == std::vector<int>{2});
}
