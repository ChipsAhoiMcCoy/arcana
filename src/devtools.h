#pragma once
// Dev tools for reaching and checking screens fast (devtools.cpp; docs/debug-http.md). Built only with P3A_DEV_TOOLS.
namespace p3a::devtools {
void install();   // the dev server's /open, /walk, /widgets, /menu/pick, /dev/* routes (nothing without P3A_DEV_TOOLS)
}  // namespace p3a::devtools
