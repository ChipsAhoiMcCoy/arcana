#pragma once
#include <cstdint>

namespace p3a::core {
// The controller's mod layer: both triggers held turn the controller into the mod's keys.
// While both triggers are down the game sees neither trigger nor any button (the sticks still walk); a button pressed
// then is the mod's, the held one repeating (first after 450 ms, then every 130 ms). A lone trigger goes to its
// original destination after the configured delay or on earlier release. Both together always open the layer.
// Anything held when the layer closes stays hidden until it is released.
//
// One PadLayer per controller; filter() takes each polled state in turn. Engine-free: the caller reads the pad and the
// clock, and gives the events to whoever handles the mod's buttons.

// Button bits are XInput's (0x0001 .. 0x8000); the triggers are two more bits above them.
constexpr uint32_t kPadLT = 0x10000, kPadRT = 0x20000, kPadTriggers = kPadLT | kPadRT;
// A trigger is pressed past kTriggerPress (the game's own threshold, XINPUT_GAMEPAD_TRIGGER_THRESHOLD) and stays so
// until it falls under kTriggerRelease.
constexpr uint8_t kTriggerPress = 30, kTriggerRelease = 15;

struct PadState {
  uint16_t buttons = 0;
  uint8_t lt = 0, rt = 0;                // 0 .. 255
  int16_t lx = 0, ly = 0, rx = 0, ry = 0;
};

constexpr unsigned kDefaultTriggerDelay = 50;

struct PadLayerOptions {
  bool modal = false;         // a mod menu has the controller: the game sees nothing, every new button is an event
  bool modal_layer = false;   // ...but both triggers still open the layer (its opening is an event; buttons there are layer ones)
  bool claim_taps = false;    // a lone trigger is the caller's (a menu's section jump): reported as a tap, never the game's
  bool scanning = false;      // the right stick is scanning points of interest: RT walks to the point
  unsigned delay_ms = kDefaultTriggerDelay;
  uint16_t menu_mask = 0;     // physical buttons the menu takes from the game after the layer
  uint16_t injected = 0;      // navigator and dev presses reach the layer but bypass menu navigation
};

struct PadLayerEvent { uint16_t button; bool repeat; bool layer; };   // button 0 = the layer opened; layer: both triggers held

// What one filter() call produced, in order.
struct PadLayerOutput {
  static constexpr int kMax = 20;   // at most: the opening, sixteen buttons, one repeat
  PadLayerEvent events[kMax];
  int count = 0;
  uint16_t physical = 0;      // real buttons left for menu navigation, excluding held layer presses
  bool trigger = false;             // a lone trigger was delivered this poll (speech follows delivery)
  bool scan_go = false;             // RT while scanning, once per press
  int tap = 0;                      // a claimed trigger: -1 LT, +1 RT, 0 none
  void add(uint16_t button, bool repeat, bool layer = true) { if (count < kMax) events[count++] = {button, repeat, layer}; }
};

struct PadLayer {
  bool on = false;                  // both triggers are down
  uint32_t prev = 0, hidden = 0, held = 0;
  uint64_t repeat_at = 0;

  // One polled state at `now_ms` (any steady millisecond clock): rewrites `g` to what the game may see and reports
  // the mod's button events and a claimed trigger tap in `out`.
  void filter(PadState& g, uint64_t now_ms, const PadLayerOptions& o, PadLayerOutput& out);

 private:
  enum class Destination { Game, Menu, Scan };
  uint32_t pending = 0;
  uint64_t pressed_at = 0;
  uint8_t peak = 0;
  Destination owner = Destination::Game;
  void triggers(PadState& g, uint32_t trig, uint32_t pressed, uint64_t now, const PadLayerOptions& o, PadLayerOutput& out);
  void buttons(uint32_t state, uint32_t pressed, uint64_t now, PadLayerOutput& out);
};
}  // namespace p3a::core
