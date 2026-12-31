#pragma once
#include <span>
#include <string>

namespace p3a::core {
// A shortcut pin or a character icon, in the unzoomed map's coordinates.
struct MapPoint {
  int major, minor, part;
  float x, y;
  bool operator==(const MapPoint&) const = default;
};

// The minimap filters by field, area and part (usually a floor). Part zero icons
// are shared across parts. A negative part is omitted from the preview.
// If several shortcuts show that map, speak the marker at the nearest pin once.
inline int nearest_shortcut(std::span<const MapPoint> stops, MapPoint icon) {
  if (icon.part < 0) return -1;
  int closest = -1;
  float best = 0;
  for (int i = 0; i < (int)stops.size(); ++i) {
    const auto& s = stops[i];
    if (s.major != icon.major || s.minor != icon.minor || (icon.part && s.part != icon.part)) continue;
    float dx = icon.x - s.x, dy = icon.y - s.y;
    float distance = dx * dx + dy * dy;
    if (closest < 0 || distance < best) {
      closest = i;
      best = distance;
    }
  }
  return closest;
}

// Same order as the five arrays in FFldLmapData.
enum class MapIcon { Link, Episode, Dormitory, Koromaru, Request };
struct MapMarker { MapIcon kind; std::string text; MapPoint icon; };

// Pins carry icon types. Only Town Info labels the people behind them.
enum class MapView { Town, Shortcut };
std::string map_icons(std::span<const MapMarker> markers, MapView view);
std::string town_people(std::span<const MapMarker> markers);
}  // namespace p3a::core
