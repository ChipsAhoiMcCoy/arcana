#pragma once
#include "ad.h"
#include "ue/ue.h"

namespace p3a::ad::extended {
#if P3A_DEV_TOOLS
void install();
bool tick(ue::UObject* mana, const Clock& c);
bool holding();
bool armed();
void stop();
#else
inline void install() {}
inline bool tick(ue::UObject*, const Clock&) { return false; }
inline bool holding() { return false; }
inline void stop() {}
#endif
}
