#include "doctest.h"
#include "core/travel_map.h"

using p3a::core::MapPoint;
using p3a::core::nearest_shortcut;

TEST_CASE("Travel map: a card by the faculty office goes to one hallway on either list") {
  // The school entrance list includes a third 1F pin. M starts with Town Map instead.
  MapPoint stops[] = {{101, 102, 1, 0, 44}, {101, 102, 1, -58, 27}, {101, 102, 1, 400, -35},
                      {101, 102, 2, -145, 23}, {101, 121, 0, 49, 34}};
  for (bool town : {true, false}) {
    if (!town) stops[0] = {-1, -1, 0, 0, 0};
    CHECK(nearest_shortcut(stops, {101, 102, 1, -135, 59}) == 1);
    CHECK(nearest_shortcut(stops, {101, 102, 1, 280, 37}) == 2);
    CHECK(nearest_shortcut(stops, {101, 102, 2, -58, 27}) == 3);
    CHECK(nearest_shortcut(stops, {101, 121, 0, -58, 27}) == 4);
  }
}

TEST_CASE("Travel map: only pins on a matching map can claim a marker") {
  MapPoint stops[] = {{102, 102, 1, 0, 0}, {102, 102, 2, 0, 0}, {102, 102, 3, 0, 0}};
  CHECK(nearest_shortcut(stops, {102, 102, 2, 0, 0}) == 1);
  CHECK(nearest_shortcut(stops, {102, 102, 0, 0, 0}) == 0);
  CHECK(nearest_shortcut(stops, {102, 102, -1, 0, 0}) == -1);
  CHECK(nearest_shortcut(stops, {102, 102, 4, 0, 0}) == -1);
  CHECK(nearest_shortcut(stops, {101, 102, 1, 0, 0}) == -1);
  CHECK(nearest_shortcut(stops, {102, 101, 1, 0, 0}) == -1);
}

TEST_CASE("Travel map: pins announce icon types and Town Info gives the names once") {
  using namespace p3a::core;
  MapMarker people[] = {{MapIcon::Link, "MAX Teacher", {}}, {MapIcon::Link, "MAX Teacher", {}},
                        {MapIcon::Episode, "Student", {}}};
  CHECK(map_icons(people, MapView::Town) == "Social Link, Linked Episode");
  CHECK(map_icons(people, MapView::Shortcut) == "Social Links: 2, Linked Episode");
  CHECK(town_people(people) == "Social Links here: MAX Teacher. Linked Episode: Student");
  MapMarker requests[] = {{MapIcon::Request, "", {}}, {MapIcon::Request, "Cat", {}}};
  CHECK(map_icons(requests, MapView::Town) == "request");
  CHECK(town_people(requests) == "Requests here: Cat");
  CHECK(map_icons({}, MapView::Shortcut).empty());
  CHECK(town_people({}).empty());
}
