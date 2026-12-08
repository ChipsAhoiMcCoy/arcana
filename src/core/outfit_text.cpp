#include "outfit_text.h"
#include "lang.h"

namespace p3a::core::outfit {
namespace {
struct Outfit { int item; const char* text; };
#include "outfit_entries.inc"
}  // namespace

std::string describe(int item) {
  for (auto& o : kOutfits)
    if (o.item == item) return *o.text ? lang::tr(o.text) : std::string();   // in the mod's language
  return {};
}
int count() { return (int)(sizeof(kOutfits) / sizeof(kOutfits[0])); }
int item_at(int i) { return kOutfits[i].item; }
const char* english(int i) { return kOutfits[i].text; }
}  // namespace p3a::core::outfit
