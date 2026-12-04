#pragma once
#include <string>

// Lines said through NVDA and followed to their end. NVDA's controller cannot say whether it is speaking (Prism's
// is_speaking fails on it), but its speakSsml, called synchronously, returns once the line has been said or cut
// (NVDA 2024.1 and later). The mod's own RPC client (MIDL, third_party/nvda-controller) makes that call on a worker
// thread, one line at a time, and counts the lines handed over and the lines finished.
namespace p3a::nvda_follow {
bool start();   // binds to the running NVDA; false when it is not there or too old for speakSsml
void stop();    // cuts the line under way and ends the worker (unload): no thread of the mod is left in an RPC call
bool active();  // start succeeded
// Queues a line (UTF-16) after anything already said. interrupt: NVDA's speech and the lines not yet sent are cut first.
void speak(const std::wstring& text, bool interrupt);
// 1 a line queued here is still being said (or not yet sent), 0 every one has ended or was cut.
int state();
}  // namespace p3a::nvda_follow
