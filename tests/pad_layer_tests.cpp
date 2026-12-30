// The controller's mod layer: both triggers open it, one delay covers game and mod triggers,
// a held button repeats, and a mod menu takes the whole controller.
#include "doctest.h"
#include <cstdint>
#include <utility>
#include <vector>
#include "core/pad_layer.h"

using namespace p3a::core;

namespace {
constexpr uint16_t kA = 0x1000, kB = 0x2000, kDown = 0x0002;

// One controller: poll() is one read of the pad at a time in milliseconds; `seen` is what the game gets.
struct Pad {
  PadLayer layer;
  PadLayerOptions opt;
  PadLayerOutput out;
  PadState seen;
  const PadState& poll(uint64_t now, uint16_t buttons, uint8_t lt = 0, uint8_t rt = 0) {
    out = PadLayerOutput{};
    seen = PadState{};
    seen.buttons = buttons; seen.lt = lt; seen.rt = rt;
    layer.filter(seen, now, opt, out);
    return seen;
  }
  // The call's events as (button, repeat) pairs.
  std::vector<std::pair<int, bool>> events() const {
    std::vector<std::pair<int, bool>> v;
    for (int i = 0; i < out.count; ++i) v.push_back({out.events[i].button, out.events[i].repeat});
    return v;
  }
};
using Events = std::vector<std::pair<int, bool>>;
}  // namespace

TEST_CASE("pad layer: buttons pass through while no trigger is held") {
  Pad p;
  CHECK(p.poll(0, kA).buttons == kA);
  CHECK(p.out.count == 0);
  CHECK(p.out.tap == 0);
  CHECK_FALSE(p.layer.on);
}

TEST_CASE("pad layer: both triggers open it once and hide themselves from the game") {
  Pad p;
  p.poll(0, 0, 255, 255);
  CHECK(p.layer.on);
  CHECK(p.events() == Events{{0, false}});
  CHECK(p.seen.lt == 0);
  CHECK(p.seen.rt == 0);
  p.poll(10, 0, 255, 255);
  CHECK(p.out.count == 0);   // still open: not announced again
  CHECK(p.layer.on);
}

TEST_CASE("pad layer: describe fires on the B press even during a pending trigger delay") {
  Pad p;
  p.opt.delay_ms = 150;
  p.poll(0, 0, 255, 0);
  CHECK(p.poll(10, kB, 255, 255).buttons == 0);
  CHECK(p.events() == Events{{0, false}, {kB, false}});
  CHECK(p.out.events[1].layer);
  p.poll(20, 0, 255, 255);
  CHECK(p.poll(30, kB, 255, 255).buttons == 0);
  CHECK(p.events() == Events{{kB, false}});
}

TEST_CASE("pad layer: a button in the layer is the mod's and repeats while held") {
  Pad p;
  p.poll(0, 0, 255, 255);
  p.poll(10, kDown, 255, 255);
  CHECK(p.events() == Events{{kDown, false}});
  CHECK(p.seen.buttons == 0);
  p.poll(459, kDown, 255, 255);
  CHECK(p.out.count == 0);
  p.poll(460, kDown, 255, 255);   // 450 ms after the press
  CHECK(p.events() == Events{{kDown, true}});
  p.poll(589, kDown, 255, 255);
  CHECK(p.out.count == 0);
  p.poll(590, kDown, 255, 255);   // then every 130 ms
  CHECK(p.events() == Events{{kDown, true}});
  p.poll(600, 0, 255, 255);
  p.poll(2000, 0, 255, 255);
  CHECK(p.out.count == 0);        // released: no more repeats
}

TEST_CASE("pad layer: battle submenus leave all party checks to the layer through release") {
  constexpr uint16_t checks[] = {1, 8, 2, 4, kA};  // clockwise from up, then A
  for (uint16_t button : checks) {
    Pad p;
    p.opt.menu_mask = 0xf | kA;
    p.opt.claim_taps = true;
    p.poll(0, 0, 255, 255);
    CHECK(p.poll(10, button, 255, 255).buttons == 0);
    CHECK(p.events() == Events{{button, false}});
    CHECK(p.out.physical == 0);
    CHECK(p.out.tap == 0);
    CHECK(p.poll(20, button).buttons == 0);
    CHECK(p.out.physical == 0);
    p.poll(30, 0);
    CHECK(p.poll(40, button).buttons == 0);
    CHECK(p.out.physical == button);
    CHECK(p.out.count == 0);
  }
}

TEST_CASE("pad layer: navigator presses can reach the game without feeding back into the menu") {
  Pad p;
  p.opt.menu_mask = kDown | kA;
  p.opt.injected = kDown;
  CHECK(p.poll(0, kA).buttons == kDown);
  CHECK(p.out.physical == kA);
  p.poll(10, 0);
  CHECK(p.out.physical == 0);
  CHECK(p.seen.buttons == kDown);
}

TEST_CASE("pad layer: the sticks still reach the game in the layer") {
  Pad p;
  p.out = PadLayerOutput{};
  p.seen = PadState{};
  p.seen.lt = p.seen.rt = 255; p.seen.lx = 20000; p.seen.ry = -5;
  p.layer.filter(p.seen, 0, p.opt, p.out);
  CHECK(p.seen.lx == 20000);
  CHECK(p.seen.ry == -5);
}

TEST_CASE("pad layer: what is held when the layer closes stays hidden until released") {
  Pad p;
  p.poll(0, 0, 255, 255);
  p.poll(10, kA, 255, 255);
  p.poll(20, kA, 0, 0);            // the triggers let go, A still down
  CHECK_FALSE(p.layer.on);
  CHECK(p.seen.buttons == 0);
  CHECK(p.out.count == 0);
  p.poll(1000, kA, 0, 0);
  CHECK(p.seen.buttons == 0);
  CHECK(p.out.count == 0);         // and it no longer repeats
  p.poll(1010, 0);
  CHECK(p.poll(1020, kA).buttons == kA);
}

TEST_CASE("pad layer: one trigger still held when the layer closes stays hidden too") {
  Pad p;
  p.poll(0, 0, 255, 255);
  p.poll(10, 0, 255, 0);
  CHECK_FALSE(p.layer.on);
  CHECK(p.seen.lt == 0);
  p.poll(500, 0, 255, 0);
  CHECK(p.seen.lt == 0);
  p.poll(510, 0, 0, 0);
  CHECK(p.poll(520, 0, 255, 0).lt == 0);     // a new press starts its own window
  CHECK(p.poll(570, 0, 255, 0).lt == 255);
}

TEST_CASE("pad layer: Off delivers a lone trigger immediately") {
  Pad p;
  p.opt.delay_ms = 0;
  CHECK(p.poll(0, 0, 0, 255).rt == 255);
  CHECK(p.poll(400, 0, 0, 255).rt == 255);
  CHECK(p.poll(410, 0, 0, 0).rt == 0);       // let go: no replay
  CHECK(p.out.count == 0);
  CHECK_FALSE(p.layer.on);
}

TEST_CASE("pad layer: the second trigger opens the layer and hides both from then on") {
  Pad p;
  CHECK(p.poll(0, 0, 0, 255).rt == 0);
  CHECK(p.poll(50, 0, 0, 255).rt == 255);     // the first one already went to the game
  p.poll(80, 0, 255, 255);
  CHECK(p.layer.on);
  CHECK(p.events() == Events{{0, false}});
  CHECK(p.seen.lt == 0);
  CHECK(p.seen.rt == 0);
}

TEST_CASE("pad layer: Off also delivers a menu tap on press") {
  Pad p;
  p.opt.delay_ms = 0;
  p.opt.claim_taps = true;
  p.poll(0, 0, 255, 0);
  CHECK(p.out.tap == -1);                    // LT
  CHECK(p.seen.lt == 0);
  p.poll(500, 0, 255, 0);                    // held on: one tap only, still hidden
  CHECK(p.out.tap == 0);
  CHECK(p.seen.lt == 0);
  p.poll(510, 0, 0, 0);
  CHECK(p.out.tap == 0);
  CHECK(p.seen.lt == 0);                     // no replay
  p.poll(520, 0, 0, 255);
  CHECK(p.out.tap == 1);                     // RT
}

TEST_CASE("pad layer: with taps claimed, the other trigger still opens the layer") {
  Pad p;
  p.opt.claim_taps = true;
  p.poll(0, 0, 255, 0);
  p.poll(30, 0, 255, 255);
  CHECK(p.out.tap == 0);
  CHECK(p.layer.on);
  CHECK(p.events() == Events{{0, false}});
}

TEST_CASE("pad layer: a trigger is held past the game's threshold (30) and until it falls under 15") {
  Pad p;
  p.poll(0, 0, 30, 30);
  CHECK_FALSE(p.layer.on);                  // not a press for the game either
  p.poll(5, 0, 31, 31);
  CHECK(p.layer.on);                        // where the game counts both pressed
  p.poll(10, 0, 255, 255);
  CHECK(p.layer.on);
  p.poll(20, 0, 20, 20);                    // easing off: still held
  CHECK(p.layer.on);
  CHECK(p.out.count == 0);
  p.poll(30, 0, 14, 20);
  CHECK_FALSE(p.layer.on);
}

TEST_CASE("pad layer: a mod menu takes every button and the game sees nothing") {
  Pad p;
  p.opt.modal = true;
  p.out = PadLayerOutput{};
  p.seen = PadState{};
  p.seen.buttons = kA | kDown; p.seen.lt = 200; p.seen.lx = 30000; p.seen.ly = -30000; p.seen.rx = 5; p.seen.ry = 7;
  p.layer.filter(p.seen, 0, p.opt, p.out);
  CHECK(p.events() == Events{{kDown, false}, {kA, false}});   // in bit order
  CHECK(p.seen.buttons == 0);
  CHECK(p.seen.lt == 0);
  CHECK(p.seen.lx == 0);
  CHECK(p.seen.ly == 0);
  CHECK(p.seen.rx == 0);
  CHECK(p.seen.ry == 0);
  p.poll(449, kA | kDown, 200, 0);
  CHECK(p.out.count == 0);
  p.poll(450, kA | kDown, 200, 0);          // the last one pressed (the highest bit) is the one that repeats
  CHECK(p.events() == Events{{kA, true}});
}

TEST_CASE("pad layer: triggers held through a mod menu are the layer already open when it closes") {
  Pad p;
  p.opt.modal = true;
  p.poll(0, 0, 255, 255);
  CHECK(p.out.count == 0);                  // no opening event inside the menu
  CHECK(p.layer.on);
  p.opt.modal = false;
  p.poll(10, kB, 255, 255);
  CHECK(p.events() == Events{{kB, false}}); // the layer's button, and no second opening
  CHECK(p.seen.buttons == 0);
  CHECK(p.seen.lt == 0);
  CHECK(p.seen.rt == 0);
}

TEST_CASE("pad layer: a button held when a mod menu closes stays hidden from the game") {
  Pad p;
  p.opt.modal = true;
  p.poll(0, kB);
  p.opt.modal = false;
  CHECK(p.poll(10, kB).buttons == 0);
  CHECK(p.out.count == 0);
  p.poll(20, 0);
  CHECK(p.poll(30, kB).buttons == kB);
}

TEST_CASE("the default 50 ms window applies to game triggers, menu taps and scanner RT") {
  Pad p;
  CHECK(p.opt.delay_ms == 50);
  for (unsigned delay : {25u, 50u, 75u, 100u, 150u}) {
    p.opt.delay_ms = delay;
    for (int mode : {0, 1, 2}) {
      p.opt.claim_taps = mode == 1;
      p.opt.scanning = mode == 2;
      CHECK(p.poll(1000, 0, 0, 90).rt == 0);
      CHECK_FALSE(p.out.trigger);
      CHECK(p.poll(1000 + delay - 1, 0, 0, 200).rt == 0);
      CHECK_FALSE(p.out.trigger);
      CHECK(p.out.tap == 0);
      CHECK_FALSE(p.out.scan_go);
      p.poll(1000 + delay, 0, 0, 180);
      CHECK(p.out.trigger);
      CHECK(p.seen.rt == (mode == 0 ? 180 : 0));
      CHECK(p.out.tap == (mode == 1 ? 1 : 0));
      CHECK(p.out.scan_go == (mode == 2));
      CHECK(p.poll(1300, 0, 0, 110).rt == (mode == 0 ? 110 : 0));
      CHECK_FALSE(p.out.trigger);
      CHECK_FALSE(p.out.scan_go);
      CHECK(p.out.tap == 0);
      CHECK(p.poll(1500, 0).rt == 0);
      CHECK_FALSE(p.out.trigger);
    }
  }
}

TEST_CASE("quick taps are delivered on release, even across a long gap between polls") {
  for (int release : {12, 50, 73}) {
    Pad p;
    CHECK(p.poll(0, 0, 80).lt == 0);
    CHECK(p.poll(10, 0, 200).lt == 0);
    CHECK(p.poll(release, 0).lt == 200);
    CHECK(p.out.trigger);
    CHECK(p.poll(100, 0).lt == 0);
    CHECK_FALSE(p.out.trigger);
    p.opt.claim_taps = true;
    p.poll(110, 0, 255);
    CHECK(p.out.tap == 0);
    CHECK(p.poll(110 + release, 0).lt == 0);
    CHECK(p.out.tap == -1);
    p.poll(200, 0);
    CHECK(p.out.tap == 0);
  }
}

TEST_CASE("either trigger can start a chord without a stray menu, scanner or game action") {
  for (int mode : {0, 1, 2}) {
    for (bool right : {true, false}) {
      Pad p;
      p.opt.claim_taps = mode == 1;
      p.opt.scanning = mode == 2;
      p.poll(0, 0, right ? 0 : 255, right ? 255 : 0);
      CHECK_FALSE(p.out.trigger);
      p.poll(49, kA, 255, 255);
      CHECK(p.layer.on);
      CHECK(p.events() == Events{{0, false}, {kA, false}});
      CHECK_FALSE(p.out.trigger);
      CHECK_FALSE(p.out.scan_go);
      CHECK(p.out.tap == 0);
      CHECK(p.seen.lt == 0);
      CHECK(p.seen.rt == 0);
      p.poll(80, 0, 0, 255);
      CHECK(p.seen.rt == 0);
      CHECK_FALSE(p.out.trigger);
      p.poll(110, 0);
      CHECK_FALSE(p.out.trigger);
    }
  }
}

TEST_CASE("a pending trigger cannot follow a menu or scan into another action") {
  Pad p;
  p.opt.claim_taps = true;
  p.poll(0, 0, 255);
  p.opt.claim_taps = false;
  CHECK(p.poll(60, 0, 255).lt == 0);
  CHECK_FALSE(p.out.trigger);
  p.poll(70, 0);
  p.opt.scanning = true;
  p.poll(80, 0, 0, 255);
  p.opt.scanning = false;
  CHECK(p.poll(130, 0, 0, 255).rt == 0);
  CHECK_FALSE(p.out.trigger);
  p.poll(140, 0);
  p.poll(150, 0, 255);
  p.opt.modal = true;
  p.poll(160, 0, 255);
  p.opt.modal = false;
  CHECK(p.poll(250, 0, 255).lt == 0);
  CHECK_FALSE(p.out.trigger);
}

TEST_CASE("scanner taps respect Off and a quick release, and LT stays available to the game") {
  Pad p;
  p.opt.scanning = true;
  p.poll(0, 0, 0, 255);
  CHECK(p.poll(15, 0).rt == 0);
  CHECK(p.out.scan_go);
  p.opt.delay_ms = 0;
  CHECK(p.poll(55, 0, 0, 255).rt == 0);
  CHECK(p.out.scan_go);
  p.poll(65, 0);
  CHECK(p.poll(75, 0, 180).lt == 180);
  CHECK_FALSE(p.out.scan_go);
}
