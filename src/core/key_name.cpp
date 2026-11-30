#include "core/key_name.h"
#include "core/strings.h"
#include <format>

namespace p3a::core {
// The codes are sprites of the game's key-glyph sheet (SPR_UI_Keyhelp_Camp_Button, read from its texture 2026-11-29):
// one block per keyboard layout the game draws (Japanese/English, then French, Italian, German, Spanish, Russian,
// Turkish, Chinese), the mouse buttons among them. A key is named by what it is, not by the label its layout prints
// ("Maj" and "Umsch" are both Left Shift); a letter or accented letter is said as itself.
std::string config_key_name(int v) {
  static const char* kRows = "QWERTYUIOPASDFGHJKLZXCVBNM";
  static const char* kDigits = "1234567890";
  // UTF-8 letters by code: French/Italian 498-504, German 522-526, Spanish 535, Russian 540-571, Turkish 573-574.
  static const char* kFr[] = {"é", "è", "à", "ù", "ç", "ì", "ò"};
  static const char* kRu[] = {"й", "ц", "у", "к", "е", "н", "г", "ш",
                              "щ", "з", "х", "ъ", "ф", "ы", "в", "а",
                              "п", "р", "о", "л", "д", "ж", "э", "я",
                              "ч", "с", "м", "и", "т", "ь", "б", "ю"};
  if (v == 0) return strings::kKeyNotSet.c_str();
  if (v >= 421 && v <= 430) return std::string(1, kDigits[v - 421]);
  if (v >= 431 && v <= 440) return std::string(1, kRows[v - 431]);
  if (v >= 441 && v <= 449) return std::string(1, kRows[10 + v - 441]);
  if (v >= 450 && v <= 456) return std::string(1, kRows[19 + v - 450]);
  if (v >= 483 && v <= 492) return strings::fmt(strings::kKeyNumpad, kDigits[v - 483]);
  if (v >= 498 && v <= 504) return kFr[v - 498];
  if (v >= 540 && v <= 571) return kRu[v - 540];
  const char* s = nullptr;
  switch (v) {
    case 457: s = strings::kKeyMinus; break;
    case 458: s = strings::kKeyCaret; break;
    case 459: s = strings::kKeyYen; break;
    case 460: s = strings::kKeyAt; break;
    case 461: s = strings::kKeyLeftBracket; break;
    case 462: s = strings::kKeySemicolon; break;
    case 463: s = strings::kKeyColon; break;
    case 464: s = strings::kKeyRightBracket; break;
    case 465: s = strings::kKeyComma; break;
    case 466: s = strings::kKeyPeriod; break;
    case 467: s = strings::kKeySlash; break;
    case 468: s = strings::kKeyBackslash; break;
    case 469: s = strings::kKeySpace; break;
    case 470: s = strings::kKeyBackspace; break;
    case 471: case 575: s = strings::kKeyTab; break;
    case 472: case 513: case 518: case 527: case 536: case 576: s = strings::kKeyCapsLock; break;
    case 473: case 514: case 519: case 528: case 537: s = strings::kKeyLeftShift; break;
    case 474: case 515: case 520: case 529: case 538: s = strings::kKeyRightShift; break;
    case 577: s = strings::kKeyShiftName; break;
    case 475: case 530: case 578: s = strings::kKeyLeftCtrl; break;
    case 476: case 531: case 579: s = strings::kKeyRightCtrl; break;
    case 477: s = strings::kKeyLeftAlt; break;
    case 478: s = strings::kKeyRightAlt; break;
    case 496: case 580: s = strings::kKeyAlt; break;
    case 482: case 516: case 521: case 532: case 539: case 581: case 582: s = strings::kKeyEnter; break;
    case 583: s = strings::kKeyMouseLeft; break;
    case 584: s = strings::kKeyMouseRight; break;
    case 479: s = strings::kKeyMouseMiddle; break;
    case 480: case 481: return strings::fmt(strings::kKeyMouseButton, v - 476);
    case 493: s = strings::kKeyEquals; break;
    case 494: s = strings::kKeyApostrophe; break;
    case 495: s = strings::kKeyHash; break;
    case 497: s = strings::kKeyAmpersand; break;
    case 505: s = strings::kKeyQuote; break;
    case 506: s = strings::kKeyUnderscore; break;
    case 507: s = strings::kKeyLeftParen; break;
    case 508: s = strings::kKeyRightParen; break;
    case 509: s = strings::kKeyDollar; break;
    case 510: s = strings::kKeyAsterisk; break;
    case 511: s = strings::kKeyExclamation; break;
    case 512: s = strings::kKeyLessThan; break;
    case 517: s = strings::kKeyPlus; break;
    case 522: return "ß";
    case 523: s = strings::kKeyAcute; break;
    case 524: return "ü";
    case 525: return "ö";
    case 526: return "ä";
    case 533: s = strings::kKeyInvertedExclamation; break;
    case 534: s = strings::kKeyGrave; break;
    case 535: return "ñ";
    case 572: s = strings::kKeyTilde; break;
    case 573: return "ğ";
    case 574: return "ş";
    default: break;
  }
  if (s) return s;
  return std::format("{} {}", strings::kKeyCode, v);
}

// The Gamepad page's codes: sprites of the same sheet, the controller's glyphs (Xbox 0-17, its italic LT / RT 51-53,
// LB / RB 203-219, Y 222; PlayStation 301-348 and its italic set 604-639; Switch 391-409). 0 is LB here.
std::string config_pad_name(int v) {
  const char* s = nullptr;
  switch (v) {
    case 0: case 203: case 207: case 218: s = strings::kPadLB; break;
    case 1: case 52: s = strings::kPadLT; break;
    case 12: case 204: case 208: case 219: s = strings::kPadRB; break;
    case 13: case 53: s = strings::kPadRT; break;
    case 2: case 301: case 391: s = strings::kPadDpad; break;
    case 3: case 306: case 396: case 606: s = strings::kPadDpadRight; break;
    case 16: case 303: case 393: s = strings::kPadDpadLeftRight; break;
    case 17: case 305: case 395: case 605: s = strings::kPadDpadDown; break;
    case 82: case 367: case 307: case 397: case 607: s = strings::kPadDpadLeft; break;
    case 364: case 304: case 394: case 604: s = strings::kPadDpadUp; break;
    case 4: case 316: case 406: case 616: s = strings::kPadL3; break;
    case 6: case 319: case 409: case 619: s = strings::kPadR3; break;
    case 5: case 320: s = strings::kPadLeftStick; break;
    case 7: case 321: s = strings::kPadRightStick; break;
    case 8: s = strings::kPadX; break;
    case 9: case 222: s = strings::kPadY; break;
    case 10: s = strings::kPadA; break;
    case 11: s = strings::kPadB; break;
    case 14: s = strings::kPadView; break;
    case 15: s = strings::kPadMenu; break;
    case 308: case 608: s = strings::kPadOptions; break;
    case 309: case 339: case 609: case 639: s = strings::kPadTouchPad; break;
    case 338: case 638: s = strings::kPadCreate; break;
    case 310: case 610: s = strings::kPadCircle; break;
    case 311: case 611: s = strings::kPadSquare; break;
    case 312: case 612: s = strings::kPadTriangle; break;
    case 313: case 613: s = strings::kPadCross; break;
    case 314: case 614: s = strings::kPadL1; break;
    case 315: case 345: case 615: s = strings::kPadL2; break;
    case 317: case 617: s = strings::kPadR1; break;
    case 318: case 348: case 618: s = strings::kPadR2; break;
    case 398: s = strings::kPadPlus; break;
    case 399: s = strings::kPadMinus; break;
    case 404: s = strings::kPadL; break;
    case 405: s = strings::kPadZL; break;
    case 407: s = strings::kPadR; break;
    case 408: s = strings::kPadZR; break;
    default: break;
  }
  if (s) return s;
  return std::format("{} {}", strings::kKeyCode, v);
}

const char* punct_key_name(unsigned vk) {
  switch (vk) {
    case 0xBA: return strings::kKeySemicolon;     // VK_OEM_1
    case 0xBB: return strings::kKeyEquals;        // VK_OEM_PLUS
    case 0xBC: return strings::kKeyComma;         // VK_OEM_COMMA
    case 0xBD: return strings::kKeyMinus;         // VK_OEM_MINUS
    case 0xBE: return strings::kKeyPeriod;        // VK_OEM_PERIOD
    case 0xBF: return strings::kKeySlash;         // VK_OEM_2
    case 0xC0: return strings::kKeyGrave;         // VK_OEM_3
    case 0xDB: return strings::kKeyLeftBracket;   // VK_OEM_4
    case 0xDC: return strings::kKeyBackslash;     // VK_OEM_5
    case 0xDD: return strings::kKeyRightBracket;  // VK_OEM_6
    case 0xDE: return strings::kKeyApostrophe;    // VK_OEM_7
    default: return nullptr;
  }
}
}  // namespace p3a::core
