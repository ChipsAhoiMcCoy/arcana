#include "core/movie_transition.h"
#include <sstream>

namespace p3a::core::ad {
std::vector<Page> read_pages(std::istream& in) {
  std::string line;
  if (!std::getline(in, line)) return {};
  std::istringstream header(line);
  std::string tag;
  double length;
  if (!(header >> tag >> length) || !(header >> std::ws).eof() || tag != "#length" || !(length > 0 && length <= 3600)) return {};
  std::vector<Page> pages;
  double end = 0;
  while (std::getline(in, line)) {
    std::istringstream row(line);
    Page page;
    auto& f = page.fade;
    if (!(row >> f.at >> f.down >> f.up) || !f.valid(end, length) ||
        f.down > .6 || f.up > .6 || f.down < .08 || f.up < .08 ||
        row.peek() != '\t' || !std::getline(row >> std::ws, page.text) || page.text.size() > 2048 ||
        page.text.find_first_of("\t\r") != std::string::npos) return {};
    end = f.at + f.up;
    pages.push_back(std::move(page));
  }
  return in.eof() ? pages : std::vector<Page>{};
}

Stereo ambience(const float* const* pcm, unsigned channels, unsigned frame) {
  if (channels == 6)
    return {pcm[0][frame] + .65f * pcm[4][frame], pcm[1][frame] + .65f * pcm[5][frame]};
  if (channels == 2) {
    const float side = .5f * (pcm[0][frame] - pcm[1][frame]);
    return {side, -.45f * side};
  }
  return {};
}

namespace {
constexpr int rate = 48000;
int frames(double seconds) { return int(std::lround(rate * seconds)); }

// Normalise the wet signal against recent ambience, with a peak ceiling and no
// attempt to raise digital silence or very quiet passages to a target loudness.
void scale(std::vector<float>& clip, float target) {
  std::vector<float> energy;
  float peak = 0, sum = 0;
  for (size_t i = 0; i < clip.size(); ++i) {
    peak = std::max(peak, std::abs(clip[i]));
    sum += clip[i] * clip[i];
    if (i % 960 == 959) { energy.push_back(sum / 960); sum = 0; }
  }
  if (energy.empty()) return;
  auto p90 = energy.begin() + energy.size() * 9 / 10;
  std::nth_element(energy.begin(), p90, energy.end());
  float gain = std::min(.5f / std::max(1e-6f, peak), target / std::max(.00001f, std::sqrt(*p90)));
  for (float& v : clip) v *= gain;
}
}  // namespace

Transition reflect(std::span<const Stereo> history, double down, double up) {
  if (history.empty() || !(down >= .08 && down <= .6 && up >= .08 && up <= .6)) return {};
  const int n = std::min(int(history.size()), frames(.85));
  const auto x = history.last(n);
  float energy = 0;
  const int recent = std::min(n, frames(.35));
  for (int i = 0; i < n; ++i) {
    const auto [l,r] = x[i];
    if (!(std::abs(l) <= 4 && std::abs(r) <= 4)) return {};
    if (i >= n - recent) energy += l*l + r*r;
  }
  const float level = std::min(.075f, std::sqrt(energy / (2 * recent)));
  if (level < .00001f) return {};

  // Staggered low-pass reflections, alternating sides. No dry copy. Process
  // only the portion that can reach the fade, once when entering its window.
  // Stretch the ambience on both sides even where dialogue leaves little room
  // to fade the movie itself. Keep the first reflection and spread the rest out.
  constexpr double extra = .20;
  constexpr int taps = 32;
  const int fall = frames(down), rise = frames(up + extra), peak = frames((up + extra) * .4);
  std::vector<Stereo> tail(fall + frames(.95 + extra));
  std::vector<float> window(n);
  for (int i = 0; i < n; ++i)
    window[i] = Fade::ease(i / (.12*rate)) * Fade::ease((n-i-1) / (.055*rate));
  for (int k = 0; k < taps; ++k) {
    double delay = .026 + k*.025 + .009*std::sin(2.3*k);
    float a = float(1 - std::exp(-6.283185 * (450 + 4800*std::exp(-5*delay)) / rate));
    float gain = float(std::exp(-4.8*delay));
    int offset = fall - n + frames(delay + extra * k / (taps - 1));
    Stereo first{}, second{};
    for (int i = std::max(0, -offset - 256); i < n; ++i) {
      Stereo s = x[i];
      if (!(k & 1)) std::swap(s.l, s.r);
      first.l += a * (s.l - first.l);
      first.r += a * (s.r - first.r);
      second.l += a * (first.l - second.l);
      second.r += a * (first.r - second.r);
      if (i + offset < 0) continue;
      float g = gain * window[i];
      auto& y = tail[i+offset];
      y.l += g * second.l;
      y.r += g * second.r;
    }
  }
  Transition t;
  t.out.resize(2 * tail.size());
  for (int i = 0; i < int(tail.size()); ++i) {
    float g = Fade::ease(double(i)/fall) * Fade::ease((fall+(.88+extra)*rate-i)/((.50+extra)*rate));
    t.out[2*i] = g * tail[i].l;
    t.out[2*i+1] = g * tail[i].r;
  }
  // Cross the crest of a reversed slice, then hand back to the dry movie.
  const int size = rise + frames(.18);
  t.back.resize(2 * size);
  for (int i = 0; i < size; ++i) {
    const auto s = tail[fall + std::abs(i-peak)];
    float g = Fade::ease(double(i)/peak) * Fade::ease(double(size-i-1)/(size-peak));
    t.back[2*i] = g * s.l;
    t.back[2*i+1] = g * s.r;
  }
  scale(t.out, level * .64f);
  scale(t.back, level * .70f);
  return t;
}
}  // namespace p3a::core::ad
