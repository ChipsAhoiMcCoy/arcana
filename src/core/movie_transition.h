#pragma once
#include "core/ad_fade.h"
#include <istream>
#include <span>
#include <string>
#include <vector>

namespace p3a::core::ad {
struct Page {
  Fade fade;
  std::string text;
};
// One invalid row rejects the whole track so playback can use the standard version.
std::vector<Page> read_pages(std::istream& in);

struct Stereo { float l, r; };
struct Transition {
  std::vector<float> out, back;   // interleaved stereo, 48 kHz
};
// Mana's interleaver has already mapped the source to L R C LFE LS RS.
Stereo ambience(const float* const* pcm, unsigned channels, unsigned frame);
Transition reflect(std::span<const Stereo> history, double down, double up);
}  // namespace p3a::core::ad
