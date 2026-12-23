#pragma once
#include "ad.h"
#include "ue/ue.h"
#include <memory>

namespace p3a::ad {
struct Scene;
namespace fade {
#if P3A_DEV_TOOLS
void install();
void stop();
bool armed();
std::shared_ptr<Scene> select(ue::UObject* m, const Clock& c);
bool take_confirm();
void mix(ue::UObject* m, const Clock& c, int box);
#else
inline void install() {}
inline void stop() {}
inline bool armed() { return false; }
inline std::shared_ptr<Scene> select(ue::UObject*, const Clock&) { return {}; }
inline bool take_confirm() { return false; }
inline void mix(ue::UObject*, const Clock&, int) {}
#endif
}  // namespace fade
}  // namespace p3a::ad
