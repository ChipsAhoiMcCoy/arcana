// The dev walk's checks (core/walk_check) and the navigator's walk over a real screen.
#include "doctest.h"
#include <memory>
#include <string>
#include <vector>
#include "core/graph_builder.h"
#include "core/navigator.h"
#include "core/walk_check.h"

using namespace p3a;

namespace {
bool has(const std::vector<std::string>& v, std::string_view s) {
  for (auto& e : v) if (e.find(s) != std::string::npos) return true;
  return false;
}
}  // namespace

TEST_CASE("text flags: clean lines pass, leftovers are named") {
  CHECK(core::text_flags("Bead Chain, 3 of 10").empty());
  CHECK(core::text_flags("Master Volume, 80").empty());
  CHECK(core::text_flags("Yukari's HP 120 of 150").empty());
  CHECK(has(core::text_flags(""), "empty"));
  CHECK(has(core::text_flags("   "), "empty"));
  CHECK(has(core::text_flags("Got {0} yen"), "placeholder {0}"));
  CHECK(has(core::text_flags("Got {money} yen"), "placeholder {money}"));
  CHECK(has(core::text_flags("Hello %s"), "placeholder %s"));
  CHECK(has(core::text_flags("ITEM_NAME_013"), "raw id ITEM_NAME_013"));
  CHECK(has(core::text_flags("Key 0x1F2"), "raw id 0x1F2"));
  CHECK(has(core::text_flags("<color=red>Fire</>"), "markup <color=red>"));
  CHECK(has(core::text_flags("None"), "null word None"));
  CHECK(has(core::text_flags("???"), "unknown ???"));
  CHECK(has(core::text_flags("/Game/Xrd777/UI/Foo"), "asset path"));
  CHECK(has(core::text_flags("Sound Output, Headphones (..., 5 of 5"), "cut short"));
  CHECK(core::text_flags("......").empty());          // the game's own pause in dialogue
  CHECK(core::text_flags("Well...... fine").empty());
  // Not identifiers: a capitalised word, a hyphenated term, a lone underscore.
  CHECK(core::text_flags("HP and SP").empty());
  CHECK(core::text_flags("Agi, 3 SP").empty());
  CHECK(core::text_flags("A_").empty());
}

TEST_CASE("loose comparison and unspoken lines") {
  CHECK(core::loose("  Master  Volume: 80% ") == "master volume 80");
  auto miss = core::unspoken({"Master Volume", "80", "BGM Volume", "---", "Voice Volume"},
                             {"Master Volume, 80, 1 of 3", "BGM volume, 50, 2 of 3"});
  REQUIRE(miss.size() == 1);
  CHECK(miss[0] == "Voice Volume");
}

TEST_CASE("check_walk: duplicates within a stop, empty values") {
  std::vector<core::WalkItem> w(4);
  w[0].label = w[0].line = "Save";
  w[1].label = w[1].line = "Load";
  w[2].label = w[2].line = "save";
  w[3].label = "Volume"; w[3].line = "Volume, 3 of 3"; w[3].has_value = true; w[3].value_empty = true;
  w[3].stop = "other";
  w[2].stop = w[1].stop = w[0].stop = "main";
  core::check_walk(w);
  CHECK(w[0].flags.empty());
  CHECK(w[1].flags.empty());
  CHECK(has(w[2].flags, "duplicate of #1"));
  CHECK(has(w[3].flags, "value row says no value"));
  std::string text = core::format_walk(w);
  CHECK(text.find("== 4 items, 2 flagged") != std::string::npos);
}

namespace {
ui::ControlId id(const char* s) { return ui::ControlId::structural(s); }
std::shared_ptr<ui::NodeVtable> vt(std::string label, std::string value = "", bool with_value = false) {
  auto v = std::make_shared<ui::NodeVtable>();
  v->announcements = {ui::NodeAnnouncement([label] { return label; }, false, ui::announcement_kinds::kLabel)};
  if (with_value) v->announcements.push_back(ui::NodeAnnouncement([value] { return value; }, true, ui::announcement_kinds::kValue));
  return v;
}
struct TwoStops : ui::Screen {
  std::string_view key() const override { return "two"; }
  bool is_active() override { return true; }
  std::string screen_name() const override { return "two"; }
  void build(ui::GraphBuilder& b) override {
    b.begin_stop("tabs");
    b.add_item(id("t1"), vt("Audio"));
    b.add_item(id("t2"), vt("Display"));
    b.begin_stop("rows");
    b.add_item(id("r1"), vt("Master Volume", "80", true));
    b.add_item(id("r2"), vt("BGM Volume", "", true));
    b.add_item(id("r3"), vt("{0}"));
  }
};
}  // namespace

TEST_CASE("navigator walk: every node, moves within a stop, flags") {
  TwoStops s;
  ui::GraphNavigator nav{ui::NavigatorHost{[](std::string_view, p3a::core::LineSource, bool) {}, {}, [] { return true; }, [] { return 0; },
                                           {}, [](int i, int n) { return std::to_string(i) + " of " + std::to_string(n); }}};
  nav.attach(&s);
  nav.ensure_focus();
  auto w = nav.walk();
  REQUIRE(w.size() == 5);
  CHECK(w[0].focused);
  CHECK(w[0].stop == "tabs");
  CHECK(w[2].stop == "rows");
  CHECK(w[2].line.find("Master Volume") != std::string::npos);
  CHECK(w[2].line.find("80") != std::string::npos);
  CHECK(w[2].has_value);
  CHECK(!w[2].value_empty);
  CHECK(w[3].value_empty);
  CHECK(has(w[3].flags, "value row says no value"));
  CHECK(has(w[4].flags, "placeholder {0}"));
  CHECK(w[1].line.find("2 of 2") != std::string::npos);
}
