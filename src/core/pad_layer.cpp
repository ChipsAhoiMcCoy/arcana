#include "core/pad_layer.h"

namespace p3a::core {
// Each newly pressed button is an event and becomes the held one; the held one repeats while it stays down.
void PadLayer::buttons(uint32_t s, uint32_t pressed, uint64_t now, PadLayerOutput& out) {
  for (uint32_t bit = 1; bit <= 0x8000; bit <<= 1)
    if (pressed & bit) { out.add((uint16_t)bit, false, on); held = bit; repeat_at = now + 450; }
  if (held && (s & held) && now >= repeat_at) { out.add((uint16_t)held, true, on); repeat_at = now + 130; }
}

// Decide once, at the first poll that sees the delay expire or the trigger released. A second trigger
// before delivery cancels the pending press in filter(), even if the poll also crosses the deadline.
void PadLayer::triggers(PadState& g, uint32_t trig, uint32_t pressed, uint64_t now, const PadLayerOptions& o, PadLayerOutput& out) {
  auto destination = [&](uint32_t bit) {
    if (o.claim_taps) return Destination::Menu;
    return bit == kPadRT && o.scanning ? Destination::Scan : Destination::Game;
  };
  auto resolve = [&] {
    uint8_t& value = pending == kPadLT ? g.lt : g.rt;
    if (destination(pending) != owner) {
      // A screen took or released the triggers during the wait. Never redirect the held press.
      hidden |= pending & trig;
    } else {
      if (value > peak) peak = value;
      if ((trig & pending) && now - pressed_at < o.delay_ms) {
        value = 0;
        return;
      }
      out.trigger = true;
      if (owner == Destination::Game) {
        // A quick tap ended before the game saw it. Deliver its actual pull for one poll, then
        // return to the live analog value. A held trigger passes through until released.
        if (value <= kTriggerPress) value = peak;
      } else {
        if (owner == Destination::Scan) out.scan_go = true;
        else out.tap = pending == kPadLT ? -1 : 1;
        hidden |= pending & trig;
        value = 0;
      }
    }
    pending = 0;
  };
  if (pending) resolve();
  // Releasing one trigger and pressing the other can be reported together.
  if (uint32_t t = pressed & kPadTriggers & ~hidden) {
    pending = t;
    owner = destination(t);
    pressed_at = now;
    peak = 0;
    resolve();  // Off delivers immediately.
  }
}

void PadLayer::filter(PadState& g, uint64_t now, const PadLayerOptions& o, PadLayerOutput& out) {
  const uint16_t physical = g.buttons;
  g.buttons |= o.injected;
  // A trigger counts as held where the game counts it pressed (Unreal's XInput reader: past
  // XINPUT_GAMEPAD_TRIGGER_THRESHOLD, 30 of 255) and until it falls under 15 (no flicker at the threshold).
  uint32_t trig = 0;
  if (g.lt > kTriggerPress || (g.lt >= kTriggerRelease && (prev & kPadLT))) trig |= kPadLT;
  if (g.rt > kTriggerPress || (g.rt >= kTriggerRelease && (prev & kPadRT))) trig |= kPadRT;
  uint32_t s = g.buttons | trig, pressed = s & ~prev;
  hidden &= s;   // released: no longer hidden
  bool both = (s & kPadTriggers) == kPadTriggers;
  if (o.modal || both) pending = 0;
  if (o.modal) {
    // A mod menu: the game sees nothing (sticks included); each new button goes to the menu. Triggers still held
    // when it closes count as the layer already open, so closing it from the layer does not announce the layer again.
    // With modal_layer (the contract's on-screen keyboard) both triggers still open the layer, so its keys (F1's
    // hints) work there; its buttons are marked as the layer's.
    if (o.modal_layer && both && !on) out.add(0, false);
    on = both;
    hidden |= s;
    buttons(s, pressed, now, out);
    prev = s;
    g = PadState{};
    return;
  }
  if (both && !on) { on = true; out.add(0, false); }
  else if (!both && on) on = false;
  if (on) {
    hidden |= s;
    buttons(s, pressed, now, out);
  } else {
    held = 0;
    triggers(g, trig, pressed, now, o, out);
  }
  prev = s;
  g.buttons &= ~(uint16_t)(hidden & 0xFFFF);
  // The layer gets first pick even in a list. Keep its buttons out of both the navigator and
  // the game through release, including when the player lets go of the triggers first.
  out.physical = g.buttons & physical;
  g.buttons &= ~o.menu_mask | o.injected;
  if (hidden & kPadLT) g.lt = 0;
  if (hidden & kPadRT) g.rt = 0;
}
}  // namespace p3a::core
