#include "tutorial_text.h"
#include "lang.h"

namespace p3a::core::tutorial {
namespace {
struct Picture { const char* texture; const char* text; };
#include "tutorial_entries.inc"
}  // namespace

std::string picture(std::string_view texture) {
  for (auto& p : kPictures)
    if (texture == p.texture) return *p.text ? lang::tr(p.text) : std::string();
  return {};
}
int pictures() { return (int)(sizeof(kPictures) / sizeof(kPictures[0])); }
}  // namespace p3a::core::tutorial
