#include "doctest.h"
#include "core/sonar_cues.h"
#include "core/sonar_field.h"
#include "core/spatializer.h"
#include <algorithm>
#include <cmath>
#include <map>

using namespace p3a::core;

namespace {
using Mode = SonarField::Mode;
struct Fired { unsigned id; double at; };
// Runs the field for `seconds` in 10 ms frames over fixed items; returns every sound's start in order.
std::vector<Fired> run(SonarField& f, const std::vector<SonarField::Item>& items, double seconds, Mode mode = Mode::Sweep) {
  std::vector<Fired> fired;
  for (double t = 0; t < seconds; t += 0.01)
    for (unsigned id : f.update(items, t, mode, 10)) fired.push_back({id, t});
  return fired;
}
std::map<unsigned, int> counts(const std::vector<Fired>& fired) {
  std::map<unsigned, int> n;
  for (auto& x : fired) ++n[x.id];
  return n;
}
}  // namespace

TEST_CASE("sonar: exits and people sound even at the edge of a crowded field") {
  std::vector<SonarField::Item> items = {
    {1, 3.8f, (int)SonarCue::Shop}, {2, 5.3f, (int)SonarCue::Count}, {3, 6.0f, (int)SonarCue::Shop},
    {4, 7.6f, (int)SonarCue::Shop}, {5, 9.4f, (int)SonarCue::Thing}, {6, 9.6f, (int)SonarCue::Exit},
    {7, 10.0f, (int)SonarCue::Person}, {8, 10.1f, (int)SonarCue::Shop}
  };
  SonarField::choose(items, 10);
  SonarField field;
  auto heard = counts(run(field, items, 3.0));
  for (unsigned id = 1; id <= 7; ++id) { CAPTURE(id); CHECK(heard[id] >= 2); }
  CHECK(heard[8] == 0);
}

TEST_CASE("sonar: only unlimited cues may start beyond the exact range") {
  const float over = std::nextafter(10.0f, 11.0f);
  std::vector<SonarField::Item> items = {
    {1, 10, 0}, {2, over, 1}, {3, 10.49f, 2}, {4, over, 3, true}
  };
  SonarField::choose(items, 10);
  REQUIRE(items.size() == 2);
  CHECK(items[0].id == 1);
  CHECK(items[1].id == 4);
  CHECK(items[1].dist == over);
  SonarField field;
  auto heard = counts(run(field, items, 3.0));
  CHECK(heard[1] >= 2);
  CHECK(heard[2] == 0);
  CHECK(heard[3] == 0);
  CHECK(heard[4] >= 2);
}

TEST_CASE("sonar: all nearby people sound, with distant events and selected-only guidance") {
  std::vector<SonarField::Item> items = {{1, 2, 1}, {2, 1, 1}, {3, 50, 4, true}, {4, 4, 1}, {5, 11, 1}};
  SonarField::choose(items, 10);
  SonarField field;
  auto heard = counts(run(field, items, 5.0));
  for (unsigned id = 1; id <= 4; ++id) { CAPTURE(id); CHECK(heard[id] >= 2); }
  CHECK(heard[5] == 0);
  items = {{5, 100, 1, true}};
  SonarField::choose(items, 10);
  CHECK(items.size() == 1);
}

TEST_CASE("sonar sweep: all kinds share one left-to-right pass, followed by a rest") {
  CHECK(SonarField::gap_for(1) == doctest::Approx(0.2));
  CHECK(SonarField::gap_for(6) == doctest::Approx(0.125));
  CHECK(SonarField::gap_for(25) == doctest::Approx(0.1));
  SonarField f;
  std::vector<SonarField::Item> items{{1, 2, 1, false, 1}, {2, 5, 2, false, -4}, {3, 3, 2, false, 0}};
  auto step = [&](double t) { return f.update(items, t, Mode::Sweep, 10); };
  CHECK(step(0) == std::vector<unsigned>{2});
  CHECK(step(0.199).empty());
  items[0].right = -6;   // order changes on the next pass only
  CHECK(step(0.2) == std::vector<unsigned>{3});
  CHECK(step(0.4) == std::vector<unsigned>{1});
  CHECK(step(0.799).empty());
  CHECK(step(0.8) == std::vector<unsigned>{1});
  CHECK(step(6) == std::vector<unsigned>{2});  // no catch-up burst
  CHECK(step(6.01).empty());
}

TEST_CASE("sonar sweep: disappeared sources stay silent and arrivals join the next pass") {
  SonarField f;
  std::vector<SonarField::Item> items{{1, 1, 0}, {2, 1, 0}};
  CHECK(f.update(items, 0, Mode::Sweep, 10) == std::vector<unsigned>{1});
  items[1].id = 3;
  CHECK(f.update(items, 0.2, Mode::Sweep, 10).empty());
  CHECK(f.update(items, 0.61, Mode::Sweep, 10) == std::vector<unsigned>{1});
  CHECK(f.update(items, 0.82, Mode::Sweep, 10) == std::vector<unsigned>{3});
  f.reset();
  CHECK(f.tracked() == 0);
  CHECK(f.update(items, 0.83, Mode::Sweep, 10) == std::vector<unsigned>{1});
}

TEST_CASE("sonar sweep: a crowd takes longer without dropping points, across frame rates") {
  std::vector<SonarField::Item> items;
  for (unsigned id = 1; id <= 20; ++id) items.push_back({id, 4, int(id % 4)});
  for (int fps : {30, 60, 120}) {
    SonarField f;
    unsigned count = 0;
    double last = -1;
    for (int frame = 0; frame < 4 * fps && count < 21; ++frame) {
      double t = double(frame) / fps;
      for (unsigned id : f.update(items, t, Mode::Sweep, 10)) {
        CHECK(id == count % 20 + 1);
        CHECK(t - last >= (count == 20 ? 0.4 : 0.1) - 1e-9);
        last = t;
        ++count;
      }
    }
    CHECK(count == 21);
  }
}

TEST_CASE("sonar pulse: logarithmic rhythm, 10 foot reference and adjustable far endpoint") {
  CHECK(SonarField::period_for(0, 10) == doctest::Approx(0.3));
  CHECK(SonarField::period_for(3.048f, 12.192f) == doctest::Approx(0.3));
  CHECK(SonarField::period_for(6.096f, 12.192f) == doctest::Approx(0.45));
  CHECK(SonarField::period_for(12.192f, 12.192f) == doctest::Approx(0.6));
  CHECK(SonarField::period_for(5, 5) == doctest::Approx(0.6));
  CHECK(SonarField::period_for(200, 15) == doctest::Approx(0.6));
}

TEST_CASE("sonar pulse: arrivals start by pan and keep their phase through a stall") {
  SonarField f;
  std::vector<SonarField::Item> items{{1, 10, 0, false, -10}, {2, 10, 0}, {3, 10, 0, false, 10}};
  auto step = [&](double t) { return f.update(items, t, Mode::Pulse, 10); };
  CHECK(step(0).empty());
  CHECK(step(0.01) == std::vector<unsigned>{1});
  CHECK(step(0.29).empty());
  CHECK(step(0.30) == std::vector<unsigned>{2});
  CHECK(step(0.6) == std::vector<unsigned>{1, 3});
  CHECK(step(2.35).size() == 3);
  CHECK(step(2.36).empty());
  CHECK(step(2.41) == std::vector<unsigned>{1, 3});
  items.clear();
  CHECK(step(2.42).empty());
  CHECK(f.tracked() == 0);
  items.push_back({2, 1, 0, false, 0});
  CHECK(step(2.43).empty());
  CHECK(step(2.57).empty());
  CHECK(step(2.59) == std::vector<unsigned>{2});
}

TEST_CASE("sonar pulse: moving across the listener keeps the beat, approaching changes the next interval") {
  SonarField f;
  std::vector<SonarField::Item> items{{1, 10, 0, false, 0}};
  auto step = [&](double t) { return f.update(items, t, Mode::Pulse, 10); };
  CHECK(step(0).empty());
  items[0].right = -1;
  items[0].dist = 1;
  CHECK(step(0.29).empty());
  CHECK(step(0.30).size() == 1);
  CHECK(step(0.59).empty());
  CHECK(step(0.60).size() == 1);
  items.push_back({2, 1.524f, 0, false, 1.524f});  // halfway to the right at half the pan width
  CHECK(step(0.61).empty());
  CHECK(step(0.83).empty());
  CHECK(step(0.84) == std::vector<unsigned>{2});
  CHECK(step(0.91) == std::vector<unsigned>{1});
}

TEST_CASE("sonar: changing modes clears the previous schedule") {
  SonarField f;
  const std::vector<SonarField::Item> items{{1, 1, 0}};
  CHECK(f.update(items, 0, Mode::Sweep, 10).size() == 1);
  CHECK(f.update(items, 0.01, Mode::Pulse, 10).empty());
  CHECK(f.update(items, 0.17, Mode::Pulse, 10).size() == 1);
  CHECK(f.update(items, 0.18, Mode::Sweep, 10).size() == 1);
  CHECK(f.update(items, 0.5, Mode::Pulse, 10).empty());
}

TEST_CASE("sonar: review and field levels fall faster than Shadow signals") {
  CHECK(sonar_gain(0) == 1);
  CHECK(sonar_gain(3.048f) == doctest::Approx(0.5));
  CHECK(sonar_gain(10) == doctest::Approx(3.048 / 13.048));
  CHECK(sonar_gain(100) == doctest::Approx(0.08));
  CHECK(distance_gain(10) > sonar_gain(10));
}

TEST_CASE("sonar cues: short, clean at both ends, one loudness") {
  const int rate = 48000;
  for (int k = 0; k < (int)SonarCue::Count; ++k) {
    CAPTURE(k);
    std::vector<float> v = sonar_cue((SonarCue)k, rate);
    REQUIRE(v.size() > (size_t)rate * 11 / 100);  // over 0.11 s: a 45 to 100 ms set was too clipped (2026-11-13)
    CHECK(v.size() < (size_t)rate * 2 / 10);      // under 0.2 s
    double peak = 0;
    bool finite = true;
    for (float s : v) { finite = finite && std::isfinite(s); peak = std::max(peak, (double)std::fabs(s)); }
    CHECK(finite);
    CHECK(peak <= kCuePeak + 1e-4);
    CHECK(std::fabs(v.front()) < 0.01);
    CHECK(std::fabs(v.back()) < 0.01);
    // As loud as each other to the ear; none is held under it by its peak.
    CHECK(cue_loudness(v, rate) == doctest::Approx(kCueLoudness).epsilon(0.01));
    // The same sound every time.
    CHECK(sonar_cue((SonarCue)k, rate) == v);
  }
}

TEST_CASE("sonar cues: the brief forms fit the fastest rhythm") {
  const int rate = 48000;
  for (int k = 0; k < (int)SonarCue::Count; ++k) {
    CAPTURE(k);
    std::vector<float> v = sonar_cue((SonarCue)k, rate, true);
    double len = (double)v.size() / rate;
    CHECK(len > 0.04);
    CHECK(len / 0.84 + 0.04 <= SonarField::period_for(0, 10));   // played lower from behind too
    CHECK(v != sonar_cue((SonarCue)k, rate));
    double peak = 0;
    for (float s : v) peak = std::max(peak, (double)std::fabs(s));
    CHECK(peak <= kCuePeak + 1e-4);
    CHECK(std::fabs(v.front()) < 0.01);
    CHECK(std::fabs(v.back()) < 0.01);
    CHECK(cue_loudness(v, rate) == doctest::Approx(kCueLoudness).epsilon(0.01));
  }
}

TEST_CASE("signal cues: short, clean at both ends, the sonar's loudness") {
  const int rate = 48000;
  for (int k = 0; k < (int)SignalCue::Count; ++k) {
    CAPTURE(k);
    std::vector<float> v = signal_cue((SignalCue)k, rate);
    REQUIRE(v.size() > (size_t)rate * 7 / 100);  // over 70 ms
    CHECK(v.size() < (size_t)rate * 3 / 10);     // under 0.3 s
    double peak = 0;
    bool finite = true;
    for (float s : v) { finite = finite && std::isfinite(s); peak = std::max(peak, (double)std::fabs(s)); }
    CHECK(finite);
    CHECK(peak <= kCuePeak + 1e-4);
    CHECK(std::fabs(v.front()) < 0.01);
    CHECK(std::fabs(v.back()) < 0.01);
    CHECK(cue_loudness(v, rate) == doctest::Approx(kCueLoudness).epsilon(0.01));
    CHECK(signal_cue((SignalCue)k, rate) == v);
  }
}

TEST_CASE("cue loudness: weighted as the ear hears, and a short sound counts as quieter") {
  const int rate = 48000;
  auto tone = [&](double hz, double seconds) {
    std::vector<float> v((size_t)(rate * seconds));
    for (size_t i = 0; i < v.size(); ++i) v[i] = (float)(0.5 * std::sin(2.0 * 3.14159265358979 * hz * i / rate));
    return v;
  };
  // A 1 kHz tone reads near its own RMS (BS.1770 is set to about +0.7 dB there).
  CHECK(cue_loudness(tone(1000.0, 0.2), rate) == doctest::Approx(0.5 / std::sqrt(2.0)).epsilon(0.1));
  // The same level at 3 kHz, where the ear is keen, reads louder; at 60 Hz, where it is dull, quieter.
  CHECK(cue_loudness(tone(3000.0, 0.2), rate) > cue_loudness(tone(1000.0, 0.2), rate) * 1.2);
  CHECK(cue_loudness(tone(60.0, 0.2), rate) < cue_loudness(tone(1000.0, 0.2), rate) * 0.9);
  // Half the ear's window long, it reads quieter than the same tone held.
  CHECK(cue_loudness(tone(1000.0, 0.05), rate) < cue_loudness(tone(1000.0, 0.2), rate) * 0.75);
  CHECK(cue_loudness({}, rate) == 0.0);
}

// The share of a sound's energy above `hz` (a two-pole high-pass, then the energies compared).
static double share_above(const std::vector<float>& v, double hz, int rate) {
  const double a = std::exp(-2.0 * 3.14159265358979 * hz / rate);
  double lp1 = 0, lp2 = 0, all = 0, high = 0;
  for (float s : v) {
    lp1 = a * lp1 + (1 - a) * s;
    lp2 = a * lp2 + (1 - a) * lp1;
    double h = s - lp2;
    all += (double)s * s; high += h * h;
  }
  return all > 0 ? high / all : 0;
}

TEST_CASE("signal cues: the Shadow's growl is carried where ears and small headphones hear it") {
  const int rate = 48000;
  CHECK(share_above(signal_cue(SignalCue::Shadow, rate), 400.0, rate) > 0.5);
}

TEST_CASE("sonar cues: each remaining sound is distinct") {
  for (int a = 0; a < (int)SonarCue::Count; ++a)
    for (int b = a + 1; b < (int)SonarCue::Count; ++b)
      for (bool brief : {false, true})
        CHECK(sonar_cue((SonarCue)a, 48000, brief) != sonar_cue((SonarCue)b, 48000, brief));
}

TEST_CASE("file cues: the file's silence cut, clean ends, the common loudness; the brief form fits the fastest rhythm") {
  const int rate = 48000;
  // A file as Grim Dark's entrance cue is: silence before it, a decaying tone, a long silence after.
  std::vector<float> file(rate * 6 / 10, 0.0f);
  const size_t start = rate * 34 / 1000, len = rate * 3 / 10;
  for (size_t i = 0; i < len; ++i)
    file[start + i] = 0.6f * std::exp(-(float)i / (rate * 0.08f)) * std::sin(2.0f * 3.14159265f * 700.0f * (float)i / rate);
  std::vector<float> v = file_cue(file, rate);
  REQUIRE(!v.empty());
  CHECK(v.size() < file.size() - start);            // the silence after is gone
  CHECK(v.size() <= len + (size_t)rate / 50);       // and the one before
  CHECK(std::fabs(v.front()) < 0.01);
  CHECK(std::fabs(v.back()) < 0.01);
  double peak = 0;
  for (float s : v) peak = std::max(peak, (double)std::fabs(s));
  CHECK(peak <= kCuePeak + 1e-4);
  CHECK(cue_loudness(v, rate) == doctest::Approx(kCueLoudness).epsilon(0.01));

  std::vector<float> b = file_cue(file, rate, true);
  CHECK((double)b.size() / rate / 0.84 + 0.04 <= SonarField::period_for(0, 10));   // played lower from behind too
  CHECK(std::fabs(b.back()) < 0.01);
  CHECK(cue_loudness(b, rate) == doctest::Approx(kCueLoudness).epsilon(0.01));

  CHECK(file_cue(std::vector<float>(1000, 0.0f), rate).empty());   // a silent file: the made sound stands in
  CHECK(file_cue({}, rate).empty());
}

TEST_CASE("drone_loop: one second, seamless, at the common level") {
  const int rate = 48000;
  std::vector<float> v = drone_loop(rate);
  REQUIRE(v.size() == (size_t)rate);
  // The step from its last sample round to its first is no bigger than the steps inside it.
  float worst = 0;
  for (size_t i = 1; i < v.size(); ++i) worst = std::max(worst, std::fabs(v[i] - v[i - 1]));
  CHECK(std::fabs(v.front() - v.back()) <= worst);
  double sum = 0, peak = 0;
  for (float s : v) { sum += (double)s * s; peak = std::max(peak, (double)std::fabs(s)); }
  CHECK(peak <= kCuePeak + 1e-6);
  CHECK(std::sqrt(sum / v.size()) <= kCueLoudness + 1e-6);
  CHECK(std::sqrt(sum / v.size()) > kCueLoudness * 0.5);
}
