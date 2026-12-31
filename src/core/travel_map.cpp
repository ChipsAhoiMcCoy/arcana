#include "core/travel_map.h"
#include "core/strings.h"
#include <algorithm>
#include <string_view>
#include <vector>

namespace p3a::core {
std::string map_icons(std::span<const MapMarker> markers, MapView view) {
  // A town pin combines icons of one type. The shortcut preview draws individual cards.
  std::string s;
  auto icon = [&](MapIcon kind, const char* label, const char* plural = nullptr) {
    auto count = std::count_if(markers.begin(), markers.end(), [kind](const auto& m) { return m.kind == kind; });
    if (!count) return;
    if (!s.empty()) s += ", ";
    if (view == MapView::Shortcut && count > 1)
      s += std::format("{}: {}", plural ? plural : label, count);
    else s += label;
  };
  icon(MapIcon::Request, strings::kIconRequest, strings::kTownRequest);
  icon(MapIcon::Link, strings::kIconLink, strings::kSocialLinks);
  icon(MapIcon::Episode, strings::kIconEpisode);
  icon(MapIcon::Dormitory, strings::kIconHangout);
  icon(MapIcon::Koromaru, strings::kIconWalk);
  return s;
}

std::string town_people(std::span<const MapMarker> ps) {
  std::string s;
  auto group = [&](MapIcon k, const char* head) {
    bool found = false;
    std::vector<std::string_view> names;
    for (const auto& p : ps) {
      if (p.kind != k && !(k == MapIcon::Dormitory && p.kind == MapIcon::Koromaru)) continue;
      if (!found) s += (s.empty() ? "" : ". ") + std::string(head);
      found = true;
      if (p.text.empty() || std::find(names.begin(), names.end(), p.text) != names.end()) continue;
      s += (names.empty() ? ": " : "; ") + p.text;
      names.push_back(p.text);
    }
  };
  // A request marks the destination but has no row in the Social Links panel.
  group(MapIcon::Link, strings::kTownLinks);
  group(MapIcon::Episode, strings::kIconEpisode);
  group(MapIcon::Dormitory, strings::kTownOthers);
  return s;
}
}  // namespace p3a::core
