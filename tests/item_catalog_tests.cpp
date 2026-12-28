#include "doctest.h"
#include "core/item_catalog.h"

using p3a::core::ItemCatalog;
using p3a::core::ItemInfo;

TEST_CASE("equipment with one display name keeps each variant's effect and bag slot") {
  ItemCatalog items;
  ItemInfo base;
  base.id = base.bag = 10;
  base.bonus[0] = 5;
  items.add("Spear", base);
  ItemInfo variant;
  variant.id = variant.bag = 11;
  variant.skill = 6;
  items.add("Spear", variant);

  ItemInfo row;
  CHECK(items.name_of(10) == items.name_of(11));
  CHECK(items.first_named("Spear") == 10);
  REQUIRE(items.find(11, row));
  CHECK(row.skill == 6);
  CHECK(row.bonus[0] == 0);
  CHECK(row.bag == 11);
  REQUIRE(items.find(10, row));
  CHECK(row.skill == 0);
  CHECK(row.bonus[0] == 5);
  CHECK(row.bag == 10);
  CHECK_FALSE(items.find(0x100a, row));
  items.clear();
  CHECK_FALSE(items.find(11, row));
  CHECK(items.name_of(10).empty());
}
