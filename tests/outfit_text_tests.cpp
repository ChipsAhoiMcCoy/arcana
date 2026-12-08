#include "doctest.h"
#include "core/outfit_text.h"
#include <cstring>
#include <set>
#include <string>

using namespace p3a::core;

TEST_CASE("every outfit is described once, in plain ASCII") {
  CHECK(outfit::count() >= 124);   // the Costume items of both stories (build/desc/outfits/items.tsv)
  std::set<int> seen;
  for (int i = 0; i < outfit::count(); ++i) {
    int item = outfit::item_at(i);
    const char* t = outfit::english(i);
    INFO("outfit item ", item);
    CHECK(seen.insert(item).second);
    CHECK(std::strlen(t) > 80);
    for (const char* c = t; *c; ++c) CHECK((unsigned char)*c < 128);
    CHECK_FALSE(outfit::describe(item).empty());
  }
}

TEST_CASE("an item that is not an outfit has no description") {
  CHECK(outfit::describe(0).empty());      // the blank slot
  CHECK(outfit::describe(150).empty());    // the whole party's uniform set (no model of its own)
  CHECK(outfit::describe(4000).empty());
}
