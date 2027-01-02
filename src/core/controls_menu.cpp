#include "core/controls_menu.h"
#include "core/graph_builder.h"
#include "core/speech_text.h"
#include <sstream>

namespace p3a::ui {
void ControlsMenu::build(GraphBuilder& b) {
  b.begin_stop("controls");
  std::istringstream lines(hints);
  int index = 0;
  for (std::string row; std::getline(lines, row);) {
    if (row.empty()) continue;
    auto v = std::make_shared<NodeVtable>();
    v->announcements = {NodeAnnouncement::fixed(core::without_own_stop(row))};
    b.add_item(ControlId::structural("control" + std::to_string(index++)), v);
  }
}
}  // namespace p3a::ui
