#include "doctest.h"
#include "core/controls_menu.h"
#include "core/navigator.h"
#include "core/speech_text.h"
#include "core/strings.h"

using namespace p3a;

namespace {
struct ControlsTest {
  ui::ControlsMenu menu;
  std::vector<std::string> spoken;
  ui::GraphNavigator nav{ui::NavigatorHost{
      [this](std::string_view s, core::LineSource, bool) { spoken.emplace_back(s); },
      {}, [] { return true; }, {}, {}, core::place_of}};

  void open(std::string hints) {
    nav.screen_closed(&menu);
    menu.hints = std::move(hints);
    nav.attach(&menu);
    nav.settle_silently();
    nav.announce_current();
  }
};
}  // namespace

TEST_CASE("Controls speaks one row per move and starts fresh on the next screen") {
  using namespace ui::ui_actions;
  ControlsTest t;
  t.open(strings::kTitleMenuKeys.keyboard.en);
  REQUIRE(t.spoken.size() == 1);
  CHECK(t.spoken.back() == "Up and down arrows choose, 1 of 3");
  t.nav.on_action(Down);
  CHECK(t.spoken.back() == "Space confirms, 2 of 3");
  t.nav.on_action(End);
  CHECK(t.spoken.back() == "Z plays the credits, 3 of 3");
  t.nav.on_action(Down);
  CHECK(t.spoken.back() == "Z plays the credits, 3 of 3");
  t.nav.on_action(Home);
  CHECK(t.spoken.back() == "Up and down arrows choose, 1 of 3");
  t.nav.on_action(Down);
  t.open(strings::kDialogueKeys.pad.en);
  REQUIRE(t.spoken.size() == 7);
  CHECK(t.spoken.back() == "Conversation keys: A next, 1 of 4");
  t.nav.on_action(Down);
  CHECK(t.spoken.back() == "L3 log, 2 of 4");
}

TEST_CASE("Controls preserves explanations, localized punctuation and conditional rows") {
  ControlsTest t;
  t.open(std::string(strings::kTartarusKeys.keyboard.en) + "\n\n" + strings::kDetailKeys.pad.en);
  t.nav.on_action(ui::ui_actions::Down);
  CHECK(t.spoken.back() == "N the navigator's support skills, such as Escape Route, 2 of 3");
  t.nav.on_action(ui::ui_actions::Down);
  CHECK(t.spoken.back() == "The right stick, up and down, reads the details of what is in focus, 3 of 3");
  t.open("上下で選択\nAで決定\nBで戻ります。");
  t.nav.on_action(ui::ui_actions::Down);
  CHECK(t.spoken.back() == "Aで決定, 2 of 3");
  t.open(strings::kSpaceContinues.keyboard.en);
  CHECK(t.nav.walk().size() == 1);
  CHECK(t.spoken.back().starts_with("Space continues"));
  CHECK(strings::inline_hint(strings::kYesNoHint.keyboard.en) == "Space for yes, C for no.");
}
