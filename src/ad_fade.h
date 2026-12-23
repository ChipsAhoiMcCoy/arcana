#pragma once
#include "ad.h"
#include "ue/ue.h"
#include <memory>

namespace p3a::ad {
struct Scene;
namespace fade {
void install();
void stop();
std::shared_ptr<Scene> select(ue::UObject* m, const Clock& c, const std::string& key, bool embedded);
float gain();
void mix(ue::UObject* m, const Clock& c, int box);
}  // namespace fade
}  // namespace p3a::ad
