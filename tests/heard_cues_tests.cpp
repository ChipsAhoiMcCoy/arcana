#include "doctest.h"
#include "core/heard_cues.h"
#include "core/title_art.h"

using p3a::core::HeardCues;

TEST_CASE("each title design has its own persistent description in the active episode") {
  using p3a::core::title_art;
  HeardCues heard;
  for (bool episode : {false, true}) {
    const auto prompt = episode ? "PressWait_Astrea" : "PressWait";
    const auto menu = episode ? "Select_Astrea" : "Select";
    CHECK_FALSE(*title_art(menu, {"LV_Title", "LV_Title_BG", "LV_Title_Before_Expansion"}).en);
    for (std::string level : {"LV_Title_Before", "LV_Title_After"}) {
      if (episode) level += "_Astrea";
      CHECK_FALSE(*title_art(episode ? "Select" : "Select_Astrea", {level}).en);
      auto art = title_art(prompt, {"LV_Title", level});
      REQUIRE(*art.en);
      CHECK(heard.add(HeardCues::id("Title", art.en)));
      CHECK(heard.heard("Title", title_art(menu, {level}).en));
    }
  }
  CHECK_FALSE(*title_art("Config", {"LV_Title_Before"}).en);
}

TEST_CASE("heard_cues: a description heard is known by its scene and text") {
  HeardCues h;
  CHECK_FALSE(h.heard("LS_Event_Extr_450_020_C", "You drink your coffee."));
  CHECK(h.add(HeardCues::id("LS_Event_Extr_450_020_C", "You drink your coffee.")));
  CHECK(h.heard("LS_Event_Extr_450_020_C", "You drink your coffee."));
  CHECK_FALSE(h.add(HeardCues::id("LS_Event_Extr_450_020_C", "You drink your coffee.")));   // not new
}

TEST_CASE("heard_cues: another scene or a rewritten text is new") {
  HeardCues h;
  h.add(HeardCues::id("LS_Event_Extr_460_010_C", "You work behind the counter."));
  CHECK_FALSE(h.heard("LS_Event_Extr_460_015_C", "You work behind the counter."));
  CHECK_FALSE(h.heard("LS_Event_Extr_460_010_C", "You work behind the café counter."));
}

TEST_CASE("heard_cues: the file's lines read back; malformed ones are left out") {
  HeardCues h;
  std::string id = HeardCues::id("LS_Event_Main_110_210_C", "Mitsuru sits on the sofa.");
  CHECK(h.add_line(id + "\r\n"));
  CHECK(h.heard("LS_Event_Main_110_210_C", "Mitsuru sits on the sofa."));
  CHECK_FALSE(h.add_line("garbage"));
  CHECK_FALSE(h.add_line("LS_X 12345"));
  CHECK_FALSE(h.add_line("LS_X 0123456789abcdeZ"));
  CHECK_FALSE(h.add_line(" 0123456789abcdef"));
  CHECK(h.size() == 1);
}
