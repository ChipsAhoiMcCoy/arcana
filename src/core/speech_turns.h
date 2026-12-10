#pragma once
// When a line cuts off what is being said: one rule for every line the mod speaks, from where the line comes from and
// what the player pressed since the last line. Engine-free; speech.cpp keeps one and asks it for every line.
//
// - Player: the line answers the player's press or focus move (a menu move, a mod key, a confirm's answer). Always
//   interrupts.
// - Game: the game brought it by itself (a notice, a screen it opens, the date changing, a dialogue page). Interrupts
//   only when the player moved on since the last line (a press or a trigger pull); otherwise what is being said is
//   something the player has not heard out, and the new line follows it.
// - Callout: the world around the player (battle hits, a Shadow turning, an objective). Always queues.
// - Follow: the rest of a line just said (a list's landing after its title, "Next" after a page, a status line's second
//   part). Always queues.
// - Protected (a mark on any line): a scene description, a cut-in, a level-up. Only a real button or key press since it
//   was spoken lets the next Game line cut it; a trigger pull alone does not (a trigger opens Theurgy, or is the first
//   half of the mod layer).
//
// Counting presses: a button or key press counts (press); a trigger pulled past the game's threshold counts too
// (trigger), unless the other trigger is already held (that pull opens the mod layer). When the layer opens, the first
// trigger's pull is taken back if no line has been spoken since it: opening the layer is not moving on. Walking (the
// left stick, the keyboard's movement keys while exploring) never counts: the caller does not report it.
#include <cstdint>

namespace p3a::core {
enum class LineSource : uint8_t { Player, Game, Callout, Follow };

struct SpeechVerdict {
  bool interrupt = false;
  const char* tag = "";   // for the log: "!player", "!game", " game-queued", ... (see line())
};

class SpeechTurns {
 public:
  void press() { ++real_; }
  void trigger(bool other_held) {
    if (other_held) return;
    ++trig_;
    first_trigger_ = trig_;
  }
  // Both triggers are held now (the layer's state, from the pad's filter).
  void layer_opened() {
    // The first pull counted alone: taken back unless a line has been spoken since it (then it was the game's press,
    // and that line already had its say).
    if (first_trigger_ && first_trigger_ == trig_ && trig_ > trig_spoken_) --trig_;
    first_trigger_ = 0;
  }
  bool moved_on() const { return real_ != real_spoken_ || trig_ != trig_spoken_; }
  // Decides how a line is spoken, and records it as the last line.
  SpeechVerdict line(LineSource src, bool protect) {
    SpeechVerdict v;
    switch (src) {
      case LineSource::Player: v = {true, protect ? "!player protected" : "!player"}; break;
      case LineSource::Callout: v = {false, protect ? " callout protected" : " callout"}; break;
      case LineSource::Follow: v = {false, protect ? " follow protected" : " follow"}; break;
      case LineSource::Game: {
        bool pressed = real_ != real_spoken_;
        bool pulled = trig_ != trig_spoken_;
        if (last_protected_) {
          if (pressed) v = {true, protect ? "!game protected" : "!game"};
          else v = {false, pulled ? " game-queued (protected; a trigger only)" : " game-queued (protected)"};
        } else if (pressed || pulled) {
          v = {true, protect ? "!game protected" : "!game"};
        } else {
          v = {false, protect ? " game-queued protected" : " game-queued"};
        }
        break;
      }
    }
    // A queued line does not end the last one's protection: it is still being said, the new one waits behind it.
    last_protected_ = v.interrupt ? protect : (last_protected_ || protect);
    real_spoken_ = real_;
    trig_spoken_ = trig_;
    return v;
  }

 private:
  uint64_t real_ = 0, trig_ = 0;                 // presses and trigger pulls so far
  uint64_t real_spoken_ = 0, trig_spoken_ = 0;   // their counts at the last line
  uint64_t first_trigger_ = 0;                   // trig_ after a lone pull, until the layer opens or another pull
  bool last_protected_ = false;                  // the line being said (or the last one queued behind it) is protected
};
}  // namespace p3a::core
