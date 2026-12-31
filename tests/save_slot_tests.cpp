#include "doctest.h"
#include "core/save_slot.h"

using p3a::core::save_slot_text;

TEST_CASE("A carried-over save keeps its date, level, difficulty, location and play time") {
  CHECK(save_slot_text({4, 17, true, false, false, false, false}, "Slot 1: Player, ",
                       "Friday, April 17th, Evening, Waning gibbous moon, level 84, Normal difficulty, Lounge",
                       "play time 109 hours 48 minutes") ==
        "Slot 1: Player, New Game Plus, Friday, April 17th, Evening, Waning gibbous moon, "
        "level 84, Normal difficulty, Lounge, play time 109 hours 48 minutes");
}

TEST_CASE("Only the clear-save date with an ending flag replaces the details") {
  for (bool good : {false, true}) {
    CHECK(save_slot_text({3, 5, good, !good, false, false, false}, "Slot 2: Player, ", "details", "time") ==
          "Slot 2: Player, Clear data, start a new game, time");
    CHECK(save_slot_text({3, 4, good, !good, false, false, false}, "", "details", "time") ==
          "New Game Plus, details, time");
    CHECK(save_slot_text({4, 5, good, !good, false, false, false}, "", "details", "time") ==
          "New Game Plus, details, time");
  }
  CHECK(save_slot_text({3, 5, false, false, false, false, false}, "", "details", "time") == "details, time");
}

TEST_CASE("Episode Aigis completion badges keep the details and only the list's own flags apply") {
  CHECK(save_slot_text({3, 31, true, false, true, false, false}, "", "details", "time") == "details, time");
  CHECK(save_slot_text({3, 31, false, false, true, true, false}, "", "details", "time") ==
        "Game cleared, details, time");
  for (bool normal : {false, true})
    CHECK(save_slot_text({3, 31, false, false, true, normal, true}, "", "details", "time") ==
          "Game cleared on Heartless, details, time");
  CHECK(save_slot_text({4, 17, false, false, false, true, true}, "", "details", "time") == "details, time");
}
