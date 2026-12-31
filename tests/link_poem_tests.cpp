#include "doctest.h"
#include "core/link_poem.h"

using p3a::core::LinkPoem;
namespace lang = p3a::core::lang;

TEST_CASE("Social Link poems use the narration slots for this card and stay on the last page") {
  for (int mode : {-1, 1, 3, 4, 5}) CHECK(LinkPoem::for_mode(mode).first == -1);
  uint8_t done[6]{};
  auto formed = LinkPoem::for_mode(0);
  auto maxed = LinkPoem::for_mode(2);
  CHECK(formed.page(done) == 0);
  done[0] = 1;
  CHECK(formed.page(done) == 1);
  done[1] = 1;
  CHECK(formed.page(done) == 1);
  for (int i = 2; i <= 5; ++i) {
    CHECK(maxed.page(done) == i);
    done[i] = 1;
  }
  CHECK(maxed.page(done) == 5);
}

TEST_CASE("Social Link poem and inserted Arcana follow the game even with English mod menus") {
  lang::set(lang::En);
  lang::load_text(lang::Ru, "Strength\tСила\nThe innermost power of the {} Arcana hath been set free.\tСокровенная сила аркана «{}» обрела свободу.\n");
  lang::set_game(lang::Ru);
  CHECK(LinkPoem::text(3, 12) == "Сокровенная сила аркана «Сила» обрела свободу.");
  CHECK(std::string(p3a::strings::kArcana[12]) == "Strength");
  lang::set_game(lang::En);
  CHECK(LinkPoem::text(0, 12).starts_with("I am thou"));
  CHECK(LinkPoem::text(1, 12).find("Strength Arcana") != std::string::npos);
  CHECK(LinkPoem::text(2, 12).find("matured") != std::string::npos);
  CHECK(LinkPoem::text(4, 12) == "We now bestow upon thee...");
  CHECK(LinkPoem::text(5, 12).find("Strength") != std::string::npos);
  CHECK(LinkPoem::text(1, 0).empty());
  CHECK(LinkPoem::text(3, 23).empty());
  CHECK(LinkPoem::text(-1, 12).empty());
  CHECK(LinkPoem::text(6, 12).empty());
}
