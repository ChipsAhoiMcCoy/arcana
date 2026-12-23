#include "doctest.h"
#include "core/item_filter.h"

using namespace p3a::core;
using F = ItemFilter;

TEST_CASE("item effects combine without treating revival or instant death as an ordinary ailment") {
  CHECK(item_effects(1, 5, 0, 0, 0) == effect(F::Recovery));
  CHECK(item_effects(1, 0, 11, 0, 0) == effect(F::Recovery));
  CHECK(item_effects(1, 11, 0, 0x80000, 0) == effect(F::Recovery));
  CHECK(item_effects(2, 0, 0, 0x80000, 0) == effect(F::Damage));
  CHECK(item_effects(2, 4, 0, 0x40, 0) == (effect(F::Damage) | effect(F::Ailments)));
  CHECK(item_effects(1, 11, 0, 0x1001ff, 0) == (effect(F::Recovery) | effect(F::Ailments)));
  CHECK(item_effects(1, 0, 0, 0x100, 0) == effect(F::Ailments));
  CHECK(item_effects(1, 0, 0, 0, 0x4000) == effect(F::Protection));
  CHECK(item_effects(1, 0, 0, 0, 0x8000) == effect(F::Protection));
  CHECK(item_effects(2, 0, 0, 0, 0xaa) == effect(F::Support));
  CHECK(item_effects(1, 0, 0, 0, 0x200) == effect(F::Support));
  CHECK(item_effects(1, 0, 0, 0, 0) == effect(F::Other));
}

TEST_CASE("filters skip gaps, wrap, and remember native item ids across a depleted stack") {
  ItemFilters f;
  ItemRow a{10, effect(F::Recovery)}, b{20, effect(F::Protection)}, c{30, effect(F::Recovery)};
  f.update({a,b,c});
  CHECK(f.start(1) == 1);
  REQUIRE(f.step(1, 1));
  CHECK(f.current() == F::Recovery);
  CHECK(f.start(-1) == 0);
  CHECK_FALSE(f.includes(1));
  CHECK(f.includes(2));
  REQUIRE(f.step(1, 2));
  CHECK(f.current() == F::Protection);
  CHECK(f.start(-1) == 1);
  REQUIRE(f.step(1, 1));
  CHECK(f.current() == F::All);
  CHECK(f.start(-1) == 1);
  REQUIRE(f.step(-1, 1));
  REQUIRE(f.step(-1, 1));
  CHECK(f.start(-1) == 2);
  f.update({});
  CHECK_FALSE(f.step(1, -1));
  f.update({b,c});
  CHECK(f.start(-1) == 1);
  f.update({b});
  CHECK(f.current() == F::All);
  CHECK(f.start(-1) == 0);
}

TEST_CASE("depletion lands on the next filtered match or the last remaining one") {
  ItemFilters f;
  ItemRow a{1, effect(F::Recovery)}, b{2, effect(F::Other)}, c{3, effect(F::Recovery)}, d{4, effect(F::Recovery)};
  f.update({a,c,b,d});
  REQUIRE(f.step(1, 0));
  f.remember(1);
  f.update({a,b,d});
  CHECK(f.start(0) == 2);
  f.remember(2);
  f.update({a,b});
  CHECK(f.start(1) == 0);
}

TEST_CASE("a long inventory keeps sparse native indices and a separate position in each filter") {
  ItemFilters f;
  std::vector<ItemRow> rows;
  for (int i = 0; i < 150; ++i) rows.push_back({0x4000 + i, effect(F::Other)});
  rows[24].effects = effect(F::Damage);
  rows[108].effects = effect(F::Damage) | effect(F::Ailments);
  rows[147].effects = effect(F::Ailments);
  f.update(rows);
  REQUIRE(f.step(1, 134));
  CHECK(f.current() == F::Damage);
  CHECK(f.start(-1) == 24);
  CHECK_FALSE(f.includes(107));
  CHECK(f.includes(108));
  REQUIRE(f.step(1, 108));
  CHECK(f.current() == F::Ailments);
  CHECK(f.start(-1) == 108);
  REQUIRE(f.step(-1, 147));
  CHECK(f.start(-1) == 108);
  REQUIRE(f.step(-1, 108));
  CHECK(f.start(-1) == 134);
}
