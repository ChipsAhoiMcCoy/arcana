#include "doctest.h"
#include "core/net_action.h"
#include "core/graph_builder.h"
#include "core/navigator.h"

using namespace p3a::ui;

TEST_CASE("The online activity board speeds only its opening and needs both animations before cancel") {
  using Phase = p3a::core::NetActionPhase;
  using p3a::core::net_action_phase;
  CHECK(net_action_phase(3, false, false) == Phase::Download);
  CHECK(net_action_phase(3, false, true) == Phase::Download);
  CHECK(net_action_phase(4, true, true) == Phase::Opening);
  CHECK(net_action_phase(5, true, false) == Phase::Opening);
  CHECK(net_action_phase(5, false, true) == Phase::Opening);
  CHECK(net_action_phase(5, true, true) == Phase::Ready);
  CHECK(net_action_phase(6, true, true) == Phase::Inactive);
  CHECK(net_action_phase(7, false, false) == Phase::Inactive);
}

TEST_CASE("A silent download status answers an early move and gives way to the first real row once") {
  struct Board : Screen {
    bool ready = false;
    void build(GraphBuilder& b) override {
      b.begin_stop("net");
      auto v = std::make_shared<NodeVtable>();
      v->announcements.push_back(NodeAnnouncement::fixed(ready ? "Activity" : "Waiting"));
      if (ready) b.add_item(ControlId::structural("first"), v);
      else b.add_node(ControlId::structural("waiting"), v);
    }
  } board;
  std::vector<std::string> spoken;
  GraphNavigator nav(NavigatorHost{
      [&](std::string_view t, p3a::core::LineSource, bool) { spoken.emplace_back(t); },
      {}, {}, {}, {}, [](int i, int n) { return std::to_string(i) + " of " + std::to_string(n); }});
  nav.attach(&board);
  nav.settle_silently();
  nav.ensure_focus();
  CHECK(spoken.empty());
  nav.on_action(ui_actions::Down);
  CHECK(spoken == std::vector<std::string>{"Waiting"});
  board.ready = true;
  nav.focus_node(ControlId::structural("first"));
  nav.ensure_focus();
  nav.ensure_focus();
  CHECK(spoken == std::vector<std::string>{"Waiting", "Activity, 1 of 1"});
}
