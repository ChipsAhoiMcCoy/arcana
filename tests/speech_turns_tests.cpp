#include "doctest.h"
#include "core/speech_turns.h"
#include <string>

using p3a::core::LineSource;
using p3a::core::SpeechTurns;

static bool cuts(SpeechTurns& t, LineSource s, bool protect = false) { return t.line(s, protect).interrupt; }

TEST_CASE("speech_turns: a player's line always interrupts, a callout and a follow-on never do") {
  SpeechTurns t;
  CHECK(cuts(t, LineSource::Player));
  CHECK(cuts(t, LineSource::Player));
  CHECK_FALSE(cuts(t, LineSource::Callout));
  t.press();
  CHECK_FALSE(cuts(t, LineSource::Callout));
  t.press();
  CHECK_FALSE(cuts(t, LineSource::Follow));
}

TEST_CASE("speech_turns: a game line interrupts only after a press since the last line") {
  SpeechTurns t;
  CHECK_FALSE(cuts(t, LineSource::Game));   // nothing pressed yet
  t.press();
  CHECK(t.moved_on());
  CHECK(cuts(t, LineSource::Game));
  CHECK_FALSE(t.moved_on());
  CHECK_FALSE(cuts(t, LineSource::Game));   // the press was answered by the line before
}

TEST_CASE("speech_turns: a line in between takes the press: the next game line queues") {
  SpeechTurns t;
  t.press();
  CHECK(cuts(t, LineSource::Player));       // the menu's answer to the press
  CHECK_FALSE(cuts(t, LineSource::Game));   // a notice the game then opens follows it
}

TEST_CASE("speech_turns: a trigger pull counts as moving on (RT opens Theurgy)") {
  SpeechTurns t;
  cuts(t, LineSource::Callout);
  t.trigger(false);
  CHECK(t.moved_on());
  CHECK(cuts(t, LineSource::Game));
}

TEST_CASE("speech_turns: opening the mod layer is not moving on") {
  SpeechTurns t;
  cuts(t, LineSource::Game);
  t.trigger(false);         // LT
  t.trigger(true);          // RT while LT is held: the layer's
  t.layer_opened();
  CHECK_FALSE(t.moved_on());
  CHECK_FALSE(cuts(t, LineSource::Game));
}

TEST_CASE("speech_turns: both triggers in one poll open the layer without counting") {
  SpeechTurns t;
  cuts(t, LineSource::Game);
  t.trigger(false);
  t.layer_opened();
  CHECK_FALSE(cuts(t, LineSource::Game));
}

TEST_CASE("speech_turns: a trigger answered by a line stays counted when the layer opens later") {
  SpeechTurns t;
  t.trigger(false);                     // RT: the game opens Theurgy
  CHECK(cuts(t, LineSource::Game));     // its title, interrupting
  t.trigger(true);                      // LT with RT still held: the layer
  t.layer_opened();                     // nothing to take back: the pull was answered
  CHECK_FALSE(t.moved_on());
  CHECK_FALSE(cuts(t, LineSource::Game));
}

TEST_CASE("speech_turns: an earlier lone trigger pull still counts after the layer opens") {
  SpeechTurns t;
  cuts(t, LineSource::Game);
  t.trigger(false);   // RT pressed and let go: the game's
  t.trigger(false);   // LT, then RT with it: the layer
  t.trigger(true);
  t.layer_opened();
  CHECK(t.moved_on());
  CHECK(cuts(t, LineSource::Game));
}

TEST_CASE("speech_turns: the layer's own buttons are presses") {
  SpeechTurns t;
  cuts(t, LineSource::Game);
  t.trigger(false);
  t.trigger(true);
  t.layer_opened();
  t.press();   // a button while the layer is open: a mod key
  CHECK(t.moved_on());
}

TEST_CASE("speech_turns: a protected line is cut by a press, not by a trigger pull") {
  SpeechTurns t;
  cuts(t, LineSource::Game, true);          // a level-up
  t.trigger(false);
  CHECK_FALSE(cuts(t, LineSource::Game));   // the Persona stock notice after a trigger: queued
  SpeechTurns u;
  cuts(u, LineSource::Game, true);
  u.press();
  CHECK(cuts(u, LineSource::Game));         // a real press: the player moved past it
}

TEST_CASE("speech_turns: with nothing pressed a game line queues behind a protected one") {
  SpeechTurns t;
  cuts(t, LineSource::Callout, true);       // a scene description
  CHECK_FALSE(cuts(t, LineSource::Game));   // the dialogue page after it
}

TEST_CASE("speech_turns: protection lasts through lines queued behind it") {
  SpeechTurns t;
  cuts(t, LineSource::Game, true);          // the level-up
  CHECK_FALSE(cuts(t, LineSource::Follow)); // its next part, queued
  t.trigger(false);
  CHECK_FALSE(cuts(t, LineSource::Game));   // still only a trigger: queued
  t.press();
  CHECK(cuts(t, LineSource::Game));
}

TEST_CASE("speech_turns: a line that interrupts ends the protection") {
  SpeechTurns t;
  cuts(t, LineSource::Game, true);
  CHECK(cuts(t, LineSource::Player));       // the player's own move
  t.trigger(false);
  CHECK(cuts(t, LineSource::Game));         // a trigger is enough again
}

TEST_CASE("speech_turns: a protected player line protects what follows") {
  SpeechTurns t;
  CHECK(cuts(t, LineSource::Player, true));  // a description the player asked for
  t.trigger(false);
  CHECK_FALSE(cuts(t, LineSource::Game));
}

TEST_CASE("speech_turns: the log tag names the source and the outcome") {
  SpeechTurns t;
  CHECK(std::string(t.line(LineSource::Player, false).tag) == "!player");
  CHECK(std::string(t.line(LineSource::Game, false).tag) == " game-queued");
  t.press();
  CHECK(std::string(t.line(LineSource::Game, false).tag) == "!game");
  CHECK(std::string(t.line(LineSource::Callout, false).tag) == " callout");
  CHECK(std::string(t.line(LineSource::Game, true).tag) == " game-queued protected");
  t.trigger(false);
  CHECK(std::string(t.line(LineSource::Game, false).tag) == " game-queued (protected; a trigger only)");
}
