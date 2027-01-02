#pragma once
#include "core/ui_screen.h"

namespace p3a::ui {
// F1 takes a snapshot of the controls the current screen offers, including any
// remapped keys. Keep that list stable until the player dismisses it.
struct ControlsMenu : Screen {
  std::string title;
  std::string hints;
  std::string_view key() const override { return "controls"; }
  std::string screen_name() const override { return title; }
  void build(GraphBuilder& b) override;
};
}  // namespace p3a::ui
