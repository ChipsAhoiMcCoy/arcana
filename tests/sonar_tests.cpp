#include "doctest.h"
#include "core/sonar_cues.h"
#include "core/sonar_field.h"
#include <algorithm>
#include <cmath>
#include <map>

using namespace p3a::core;

namespace {
struct Fired { unsigned id; double at; };
// Runs the field for `seconds` in 10 ms frames over fixed items; returns every sound's start in order.
std::vector<Fired> run(SonarField& f, const std::vector<SonarField::Item>& items, double seconds, double from = 0.0) {
  std::vector<Fired> fired;
  for (double t = from; t < from + seconds; t += 0.01)
    for (auto& p : f.update(items, t)) fired.push_back({p.id, t});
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

TEST_CASE("sonar field: doubling distance adds the same time to each beat") {
  FieldParams p;
  CHECK(p.period_for(0) == doctest::Approx(0.14));
  CHECK(p.period_for(2) == doctest::Approx(0.14));
  CHECK(p.period_for(5) == doctest::Approx(0.379437));
  CHECK(p.period_for(10) == doctest::Approx(0.560563));
  CHECK(p.period_for(25) == doctest::Approx(0.80));
  CHECK(p.period_for(100) == doctest::Approx(0.80));
  CHECK(p.period_for(4) - p.period_for(2) == doctest::Approx(p.period_for(8) - p.period_for(4)));
  CHECK(p.period_for(3) - p.period_for(2) > p.period_for(10) - p.period_for(9));
}

TEST_CASE("Classic sonar uses the 0.13.0 rhythm and turns down distant points by 10 dB") {
  SonarField field;
  field.set_classic(true);
  const auto& p = field.params();
  CHECK(p.period_for(0) == doctest::Approx(0.15));
  CHECK(p.period_for(1) == doctest::Approx(0.15));
  CHECK(p.period_for(2) == doctest::Approx(0.269913));
  CHECK(p.period_for(5) == doctest::Approx(0.586799));
  CHECK(p.period_for(10) == doctest::Approx(1.055897));
  CHECK(p.period_for(20) == doctest::Approx(1.90));
  CHECK(p.period_for(40) == doctest::Approx(1.90));
  CHECK(p.focus_period(0) == doctest::Approx(0.25));
  CHECK(p.focus_period(5) == p.period_for(5));
  CHECK(p.background_gain(2.5f, 3.5f) == 1);
  CHECK(p.background_gain(2.5f, 3.51f) == doctest::Approx(0.316228));
  CHECK(p.background_gain(2.51f, 10) == 1);
}

TEST_CASE("Classic sonar staggers the opening set, then plays arrivals immediately and follows an approach") {
  for (int fps : {30, 60, 120}) {
    CAPTURE(fps);
    SonarField field;
    field.set_classic(true);
    CHECK(field.update({{7, 20, 0}}, 0).empty());
    field.reset();
    field.update({}, 0);
    const double frame = 1.0 / fps;
    auto first = field.update({{9, 10, 0}}, 1, frame);
    REQUIRE(first.size() == 1);
    CHECK(first[0].at == 1);
    std::vector<double> starts;
    for (int i = 1; i <= fps; ++i)
      for (const auto& ping : field.update({{9, 1, 0}}, 1 + i * frame, frame)) starts.push_back(ping.at);
    REQUIRE(starts.size() == 6);
    for (size_t i = 0; i < starts.size(); ++i) CHECK(starts[i] == doctest::Approx(1 + (i + 1) * 0.15));
    field.set_classic(false);
    CHECK(field.tracked() == 0);
    CHECK(field.params().focus_period(1) == doctest::Approx(0.14));
    field.update({}, 3);
    CHECK(field.update({{9, 10, 0}}, 4).empty());
  }
}

TEST_CASE("Classic sonar gives nearer arrivals priority and keeps matching sounds 60 ms apart") {
  SonarField field;
  field.set_classic(true);
  field.update({}, 0);
  const std::vector<SonarField::Item> items = {{1, 10, 0}, {2, 2, 0}, {3, 5, 1}};
  auto heard = field.update(items, 1);
  REQUIRE(heard.size() == 2);
  CHECK(heard[0].id == 2);
  CHECK(heard[1].id == 3);
  CHECK(field.update(items, 1.059).empty());
  heard = field.update(items, 1.06);
  REQUIRE(heard.size() == 1);
  CHECK(heard[0].id == 1);
}

TEST_CASE("sonar: approaching a chest at walking, running and dash speeds") {
  for (int fps : {30, 60, 120}) for (float speed : {4.45f, 8.9f, 11.8f}) {
    CAPTURE(fps);
    CAPTURE(speed);
    SonarField f;
    double frame = 1.0 / fps;
    f.update({}, 0);
    std::vector<double> at;
    for (double t = 0; t < 10 / speed + 0.75; t += frame) {
      float distance = std::max(0.0f, 10 - (float)t * speed);
      for (auto p : f.update({{5, distance, 1}}, t, frame + 0.01)) at.push_back(p.at);
    }
    REQUIRE(at.size() >= 7);
    CHECK(at.front() > 0);
    CHECK(at.front() < f.params().period_for(10));
    CHECK(at.front() < 10 / speed);
    double gap = f.params().period_for(10);
    for (size_t i = 1; i < at.size(); ++i) {
      double next = at[i] - at[i - 1];
      CHECK(next >= f.params().period_near - 1e-6);
      CHECK(next <= gap + 1e-6);
      gap = next;
    }
    CHECK(gap == doctest::Approx(f.params().period_near));
    // After a stall, skip missed beats and resume on the original grid.
    auto resumed = f.update({{5, 0, 1}}, 5, frame);
    REQUIRE(resumed.size() == 1);
    CHECK(resumed.front().at == 5);
    double expected = at.back();
    while (expected < 5 + f.params().collide_s) expected += f.params().period_near;
    CHECK(f.update({{5, 0, 1}}, 5.01, expected - 5.011).empty());
    auto next = f.update({{5, 0, 1}}, expected - 0.001, frame);
    REQUIRE(next.size() == 1);
    CHECK(next.front().at == doctest::Approx(expected));
  }
}

TEST_CASE("sonar: a close point reduces more distant sounds gradually") {
  const FieldParams p;
  CHECK(p.background_gain(0, 1) == 1);
  CHECK(p.background_gain(2.5f, 10) == 1);
  CHECK(p.background_gain(2.49f, 10) > 0.99f);
  CHECK(p.background_gain(1, 2.01f) > 0.99f);
  CHECK(p.background_gain(1, 5) < p.background_gain(1, 3));
  CHECK(p.background_gain(0, 40) == doctest::Approx(0.65));
}

TEST_CASE("sonar: stick focus keeps a nearby door on its existing beat through hold and release") {
  const int door = (int)SonarCue::Exit;
  const std::vector<SonarField::Item> items = {{1, 0.6f, door}, {2, 5.0f, door}};
  for (int fps : {30, 60, 120}) {
    CAPTURE(fps);
    SonarField field, uninterrupted;
    SonarSolo solo;
    const double frame = 1.0 / fps;
    std::vector<double> starts, expected;
    int others = 0;
    for (int i = 0; i < 3 * fps; ++i) {
      if (i == fps) solo = SonarField::stick_solo(items, 1, door);
      if (i == 2 * fps) solo = {};
      // The other door occasionally pushes this one past 140 ms. Preserve
      // those shifts too, exactly as if the player never touched the stick.
      for (const auto& p : uninterrupted.update(items, i * frame, frame + 0.01))
        if (p.id == 1) expected.push_back(p.at);
      for (const auto& p : field.update(items, i * frame, frame + 0.01)) {
        if (p.id == 1) {
          if (solo.allows(1, false)) starts.push_back(p.at);
        } else if (i >= fps && i < 2 * fps) {
          CHECK_FALSE(solo.allows(2, false));
          ++others;   // still on its own clock, just inaudible
        } else CHECK(solo.allows(2, false));
      }
    }
    CHECK(others >= 2);
    CHECK(starts.size() >= 20);
    CHECK(starts == expected);
  }
}

TEST_CASE("sonar: a queued pulse follows the current stick selection by point, not by sample") {
  const int door = (int)SonarCue::Exit;
  const std::vector<SonarField::Item> items = {{1, 0.5f, door}, {2, 0.5f, door}};
  auto solo = SonarField::stick_solo(items, 1, door);
  CHECK(solo.allows(1, false));
  CHECK_FALSE(solo.allows(1, true));  // no second clock after the route ping
  CHECK_FALSE(solo.allows(2, false));
  solo = SonarField::stick_solo(items, 2, door);
  CHECK_FALSE(solo.allows(1, false));
  CHECK(solo.allows(2, false));
  solo = SonarField::stick_solo(items, -1, -1);  // category wheel
  CHECK_FALSE(solo.allows(2, false));
  solo = SonarField::stick_solo(items, 3, door);  // out of range
  CHECK(solo.allows(3, true));
  CHECK_FALSE(solo.allows(3, false));
  CHECK_FALSE(solo.allows(2, true));
  solo = SonarField::stick_solo({}, 1, door);  // sonar off
  CHECK(solo.allows(1, true));
  CHECK_FALSE(solo.allows(1, false));
}

TEST_CASE("sonar field: a thing alone keeps its own rate") {
  SonarField a, b;
  int near_n = counts(run(a, {{1, 1.0f, 0}}, 10.0))[1];
  CHECK(near_n >= 71);
  CHECK(near_n <= 72);
  int far_n = counts(run(b, {{2, 25.0f, 0}}, 10.0))[2];
  CHECK(far_n >= 12);
  CHECK(far_n <= 13);
}

TEST_CASE("sonar field: things of different kinds keep their own rhythms in a crowd") {
  SonarField f, alone;
  // One at arm's length and five spread over the room, each of its own kind: none waits on another, so the near
  // one keeps the rate it has alone (it got a third of it when only one sound could play at a time).
  std::vector<SonarField::Item> items = {{1, 1.0f, 0}, {2, 3.0f, 1}, {3, 5.0f, 2}, {4, 6.0f, 3}, {5, 8.0f, 4}, {6, 10.0f, 5}};
  auto n = counts(run(f, items, 30.0));
  int solo = counts(run(alone, {{1, 1.0f, 0}}, 30.0))[1];
  CHECK(n[1] >= solo - 1);
  for (auto& it : items) {
    CAPTURE(it.id);
    double want = 30.0 / f.params().period_for(it.dist);
    CHECK(n[it.id] >= want * 0.85);
    CHECK(n[it.id] <= want + 2);
  }
}

TEST_CASE("sonar field: two of one kind never start together") {
  SonarField f;
  // Three of a kind beside the player and three of another a step away: same-kind starts stay collide_s apart,
  // different kinds may meet.
  std::vector<SonarField::Item> items = {{1, 1.0f, 2}, {2, 1.2f, 2}, {3, 1.5f, 2}, {4, 2.0f, 3}, {5, 2.0f, 3}, {6, 2.5f, 3}};
  std::vector<std::pair<int, double>> starts;
  for (double t = 0; t < 20.0; t += 0.01)
    for (auto& p : f.update(items, t)) starts.push_back({p.kind, t});
  std::map<int, double> last;
  bool met = false;
  double prev = -1;
  for (auto& [kind, at] : starts) {
    if (last.count(kind)) { CAPTURE(at); CHECK(at - last[kind] >= f.params().collide_s - 1e-9); }
    last[kind] = at;
    met |= at == prev;
    prev = at;
  }
  CHECK(met);   // the two kinds did sound in the same frame at times
  // And each of the three of a kind still sounds often, close to evenly.
  auto n = counts(run(f, items, 20.0, 20.0));
  for (unsigned id = 1; id <= 3; ++id) { CAPTURE(id); CHECK(n[id] >= 60); }
}

TEST_CASE("sonar field: matching cues reserve the gap inside a mixer block") {
  SonarField f;
  CHECK(f.params().collide_s == doctest::Approx(0.04));
  // These ids start less than 3 ms apart without the stagger's collision window.
  const std::vector<SonarField::Item> items = {{2, 2.0f, 0}, {3, 2.0f, 0}};
  CHECK(f.update(items, 0).empty());
  auto sounds = f.update(items, 0.12, 0.06);
  REQUIRE(sounds.size() == 2);
  CHECK(sounds[1].at - sounds[0].at == doctest::Approx(f.params().collide_s));
}

TEST_CASE("sonar field: eight nearby people share the same sound without losing anyone") {
  std::vector<SonarField::Item> people;
  for (unsigned id = 500; id < 508; ++id) people.push_back({id, 2.6f, (int)SonarCue::Person});
  for (int fps : {30, 60, 120}) {
    CAPTURE(fps);
    SonarField f;
    const double frame = 1.0 / fps;
    std::map<unsigned, int> heard;
    double last = -1;
    for (double t = 0; t < 4; t += frame) {
      for (const auto& ping : f.update(people, t, frame + 0.01)) {
        CHECK(ping.at - last >= f.params().collide_s - 1e-9);
        last = ping.at;
        ++heard[ping.id];
      }
    }
    for (const auto& person : people) CHECK(heard[person.id] >= 10);
  }
}

TEST_CASE("sonar field: arrivals stagger across a full beat, even in a running field") {
  SonarField f;
  const std::vector<SonarField::Item> items = {{1, 10, 0}, {2, 10, 0}};
  const double period = f.params().period_for(10);
  auto starts = [&](double now) {
    CHECK(f.update(items, now).empty());
    auto sounds = f.update(items, now + 0.01, period);
    REQUIRE(sounds.size() == 2);
    CHECK(sounds[0].at > now);
    CHECK(sounds[1].at < now + period);
    CHECK(sounds[1].at - sounds[0].at > period * 0.5);
    return sounds[1].at - now;
  };
  double first = starts(0);
  f.reset();
  f.update({}, 2);
  CHECK(starts(3) == doctest::Approx(first));
}

TEST_CASE("sonar field: moving closer changes the period after the reserved beat") {
  SonarField f;
  CHECK(f.update({{2, 10, 0}}, 0).empty());
  CHECK(f.update({{2, 1, 0}}, 0.2).empty());
  auto beat = f.update({{2, 1, 0}}, 0.52, 0.04);
  REQUIRE(beat.size() == 1);
  auto next = f.update({{2, 1, 0}}, 0.66, 0.04);
  REQUIRE(next.size() == 1);
  CHECK(next.front().at - beat.front().at == doctest::Approx(f.params().period_near));
}

TEST_CASE("sonar field: returning within grace skips missed beats and keeps the original rhythm") {
  SonarField f;
  const std::vector<SonarField::Item> items = {{9, 1, 0}};
  f.update(items, 0);
  auto first = f.update(items, 0.05, 0.04);
  REQUIRE(first.size() == 1);
  double t = first.front().at, period = f.params().period_near;
  f.update({}, t + period);
  CHECK(f.update(items, t + 5.5 * period).size() == 1);
  CHECK(f.update(items, t + 5.6 * period).empty());
  auto next = f.update(items, t + 5.9 * period, 0.03);
  REQUIRE(next.size() == 1);
  CHECK(next.front().at == doctest::Approx(t + 6 * period));
}

TEST_CASE("sonar field: a thing gone for a moment keeps its place, gone for long is forgotten") {
  SonarField f;
  run(f, {{5, 10.0f, 0}}, 3.0);
  f.update({}, 3.0);
  CHECK(f.tracked() == 1);   // within the grace
  f.update({}, 3.0 + f.params().grace_s + 0.1);
  CHECK(f.tracked() == 0);
  f.reset();
  CHECK(f.tracked() == 0);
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
  FieldParams p;
  for (int k = 0; k < (int)SonarCue::Count; ++k) {
    CAPTURE(k);
    std::vector<float> v = sonar_cue((SonarCue)k, rate, true);
    double len = (double)v.size() / rate;
    CHECK(len > 0.04);
    CHECK(len / 0.84 + p.gap_s <= p.period_near);   // played lower from behind too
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
  FieldParams p;
  CHECK((double)b.size() / rate / 0.84 + p.gap_s <= p.period_near);   // played lower from behind too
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

TEST_CASE("sonar field: with a horizon, each beat starts when it is due, not on the frame after it") {
  // 55 frames a second (not a divisor of the period), each update looking one frame ahead: the starts are exactly a
  // period apart.
  SonarField f, plain;
  const std::vector<SonarField::Item> items = {{1, 1.0f, 0}};
  const double frame = 1.0 / 55, T = f.params().period_for(1.0f);
  f.update({}, 0.0, frame);
  plain.update({}, 0.0);
  std::vector<double> starts, plain_starts;
  for (double t = frame; t < 3.0; t += frame) {
    for (auto& p : f.update(items, t, frame)) {
      CHECK(p.at >= t);
      CHECK(p.at <= t + frame + 1e-9);
      starts.push_back(p.at);
    }
    for (auto& p : plain.update(items, t)) plain_starts.push_back(p.at);
  }
  REQUIRE(starts.size() > 10);
  for (size_t i = 1; i < starts.size(); ++i) CHECK(starts[i] - starts[i - 1] == doctest::Approx(T).epsilon(1e-6));
  // Without a horizon the gaps vary by a frame.
  bool uneven = false;
  for (size_t i = 1; i < plain_starts.size(); ++i) uneven |= std::fabs(plain_starts[i] - plain_starts[i - 1] - T) > frame * 0.5;
  CHECK(uneven);
}
