#include "doctest.h"
#include "core/mail_notice.h"

using p3a::core::MailNotice;
static constexpr uint16_t first = 44, second = 45, third = 46;

TEST_CASE("mail: an inaccessible field holds the arrival and standalone notice until mail is usable") {
  MailNotice mail;
  CHECK_FALSE(mail.observe({}));
  CHECK(mail.observe({first}));
  CHECK_FALSE(mail.take(false));  // the area line
  CHECK(mail.observe({first}));
  CHECK_FALSE(mail.take(false));  // walking in the same restricted field
  CHECK(mail.observe({first, second}));  // another delivery while blocked
  CHECK(mail.take(true));
  CHECK_FALSE(mail.observe({first, second}));
  CHECK_FALSE(mail.take(true));
}

TEST_CASE("mail: a delivery said with the area is not repeated by the same frame's stats tick") {
  MailNotice mail;
  CHECK_FALSE(mail.observe({first}));   // unread at load
  CHECK(mail.observe({first, second}));
  CHECK(mail.take(true));
  CHECK_FALSE(mail.observe({first, second}));
  CHECK_FALSE(mail.take(true));
  CHECK(mail.observe({first, second, third}));
  CHECK(mail.take(true));
}

TEST_CASE("mail: only newly delivered mail that is still unread can be announced later") {
  MailNotice mail;
  mail.observe({first});
  CHECK(mail.observe({first, second}));
  CHECK_FALSE(mail.take(false));
  SUBCASE("the new message was opened, an older one remains") {
    CHECK_FALSE(mail.observe({first, std::nullopt}));
    CHECK_FALSE(mail.take(true));
  }
  SUBCASE("the older message was opened") {
    CHECK(mail.observe({std::nullopt, second}));
    CHECK(mail.take(true));
  }
  SUBCASE("inbox cleared") {
    CHECK_FALSE(mail.observe({}));
    CHECK_FALSE(mail.take(true));
  }
  SUBCASE("save load or unavailable inbox") {
    mail = {};
    CHECK_FALSE(mail.observe({first, second, third}));
    CHECK_FALSE(mail.take(true));
  }
}

TEST_CASE("mail: a reset and new delivery can reuse the same unread slot between ticks") {
  MailNotice mail;
  CHECK_FALSE(mail.observe({first}));
  CHECK(mail.observe({second}));
  CHECK(mail.take(true));
  CHECK_FALSE(mail.observe({second}));
}
