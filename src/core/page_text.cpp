#include "core/page_text.h"
#include "core/lang.h"
#include "core/strings.h"
#include "core/text_clean.h"
#include <cctype>
#include <iterator>

namespace p3a::core {
static const strings::IconKey* find_icon_key(int id) {
  for (auto& k : strings::kIconKeys) if (k.id == id) return &k;
  return nullptr;
}

static constexpr int kFirstEmoji = 132;
static bool is_emoji(int id) {
  return id >= kFirstEmoji && id < kFirstEmoji + (int)std::size(strings::kEmojiNames);
}

bool append_icon(std::string& page, int id) {
  if (is_emoji(id)) {
    page += kIconEmoji;
    page += (char)id;
    return true;
  }
  if (id > 2 && id < 256 && find_icon_key(id)) {
    page += kIconByPlace;
    page += (char)id;
    return true;
  }
  page += kIconGlyph;
  return false;
}

const char* icon_key(int id, bool pad, bool battle, std::string_view around) {
  const auto* key = find_icon_key(id);
  if (!key) return nullptr;
  if (pad) return key->pad;
  std::string a(around);
  for (auto& ch : a) ch = (char)tolower((unsigned char)ch);
  // the word in English or in the game's language (core/lang, words.tsv)
  auto says = [&](const char* w) { return lang::says_word(a, w); };
  auto nearby = [&](const char* w) { return !battle && says(w); };   // a field key: not while the battle is up
  // A battle's keys where the battle screen is up or the sentence is about battle: the game names them so on its
  // battle tutorials wherever they are read (the Tutorial list too, 2026-11-15: "Pressing H during battle will let you
  // Rush" where the game draws Tab).
  bool fight = battle || says("battle") || says("tactics") || says("survey");
  switch (id) {
    case 104: return fight ? strings::kIconUpBattle : key->keyboard;     // battle Tactics; field zoom in
    case 105: return fight ? strings::kIconDownBattle : key->keyboard;   // battle Survey; field camera reset
    case 108: return fight || says("rush") ? strings::kIconRushBattle : key->keyboard;   // battle Rush; the field's save
    case 111: return battle && !says("sword") ? strings::kIconItemsBattle : key->keyboard;   // battle Items; the field's strike
    case 112: return nearby("menu") ? strings::kIconMenuField : key->keyboard;   // battle skills (Persona); the field menu
    case 114: return nearby("map") ? strings::kIconMapField : key->keyboard;     // previous page; the field map
    case 117:   // next page (and the next Persona); Assist in battle; Auto-Recover in Tartarus
      if (says("assist")) return strings::kIconAssistBattle;
      return nearby("exploration") || nearby("recover") ? strings::kIconRecoverField : key->keyboard;
    case 118: return battle || says("theurgy") ? strings::kIconTheurgyBattle : key->keyboard;   // battle Theurgy; the field's dash
    default: return key->keyboard;
  }
}

std::string finish_icons(std::string out, bool pad, bool battle) {
  // The sentence around a button decides its key: from the last full stop before it to the next one after.
  for (size_t p; (p = out.find(kIconByPlace)) != std::string::npos && p + 1 < out.size();) {
    int id = (unsigned char)out[p + 1];
    size_t from = out.rfind('.', p), to = out.find('.', p);
    if (from == std::string::npos) from = 0;
    std::string around = out.substr(from, (to == std::string::npos ? out.size() : to) - from);
    const char* name = icon_key(id, pad, battle, around);
    out.replace(p, 2, name ? name : "");
  }
  // An unknown glyph is "a key" only between words ("pressing [x] will"). Leave out item prefixes and runs of glyphs.
  if (out.find(kIconGlyph) == std::string::npos) return out;
  std::string r;
  r.reserve(out.size());
  for (size_t i = 0; i < out.size(); ++i) {
    if (out[i] != kIconGlyph) { r += out[i]; continue; }
    size_t l = i, k = i + 1;
    while (l > 0 && out[l - 1] == ' ') --l;
    while (k < out.size() && out[k] == ' ') ++k;
    bool word_before = l > 0 && isalnum((unsigned char)out[l - 1]);
    bool word_after = k > i + 1 && k < out.size() && isalnum((unsigned char)out[k]);
    if (word_before && word_after) r += strings::kAKey;
  }
  // A picture left out leaves its spaces: one between words, none at either end.
  std::string t;
  t.reserve(r.size());
  for (char c : r) if (c != ' ' || (!t.empty() && t.back() != ' ')) t += c;
  while (!t.empty() && t.back() == ' ') t.pop_back();
  return t;
}

std::string clean_message(std::string_view page, bool read_emoji) {
  size_t at = page.find(kIconEmoji);
  if (at == std::string_view::npos) return clean_text(page);
  std::string out;
  while (at != std::string_view::npos) {
    out += page.substr(0, at);
    page.remove_prefix(at + 1);
    if (!page.empty() && is_emoji((unsigned char)page.front())) {
      int id = (unsigned char)page.front();
      page.remove_prefix(1);
      if (read_emoji) {
        // Consecutive emoji have no spaces in the game. Give each its own word, even in an emoji-only title.
        out += ' ';
        out += strings::kEmojiNames[id - kFirstEmoji].c_str();
        out += ' ';
      }
    }
    at = page.find(kIconEmoji);
  }
  out += page;
  return clean_text(out);
}

std::string rows_as_list(const std::vector<std::string>& rows, std::string_view joined) {
  std::vector<std::string> kept;
  for (auto& r : rows) if (std::string c = clean_text(r); !c.empty()) kept.push_back(c);
  if (kept.size() < 2) return {};
  std::string spaced, listed;
  for (size_t i = 0; i < kept.size(); ++i) {
    const std::string& r = kept[i];
    if (r.find_first_of(".,!?:;") != std::string::npos) return {};
    if (i && !isupper((unsigned char)r[0]) && !isdigit((unsigned char)r[0])) return {};
    spaced += (i ? " " : "") + r;
    listed += (i ? ", " : "") + r;
  }
  return spaced == joined ? listed : std::string{};
}

int declared_cue(const uint8_t* d, size_t size, bool any) {
  if (!d) return 0;
  for (size_t i = 0; i < 96 && i + 2 < size && d[i] == 0xFE;) {
    uint8_t f = d[i + 1];
    int argc = (f & 0x0F) - 1;
    if ((f & 0xF0) != 0xF0 || argc < 0) return 0;
    if (d[i + 2] == 0x61 && argc >= 4) {
      if (i + 10 >= size) return 0;
      if (any || (d[i + 3] == 0x02 && d[i + 4] == 0x01)) return (d[i + 9] - 1) + (d[i + 10] - 1) * 256;   // low byte, then high byte, each stored plus one
    }
    i += 3 + (size_t)argc * 2;
  }
  return 0;
}
bool declares_voice(const uint8_t* d, size_t size, bool any) { return declared_cue(d, size, any) != 0; }
int declared_voice_type(const uint8_t* d, size_t size) {
  if (declared_cue(d, size, true) == 0) return -1;
  for (size_t i = 0; i + 4 < size && d[i] == 0xFE;) {   // the same walk: find the function declared_cue found
    int argc = (d[i + 1] & 0x0F) - 1;
    if (d[i + 2] == 0x61 && argc >= 4) return (d[i + 3] - 1) + (d[i + 4] - 1) * 256;
    i += 3 + (size_t)argc * 2;
  }
  return -1;
}
bool voice_says_text(int ms, std::string_view text) {
  int units = 0;
  for (size_t i = 0; i < text.size();) {
    unsigned char c = (unsigned char)text[i];
    uint32_t cp = c;
    size_t n = c < 0x80 ? 1 : c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4;
    if (n > 1 && i + n <= text.size()) {
      cp = c & (0xFF >> (n + 1));
      for (size_t k = 1; k < n; ++k) cp = cp << 6 | ((unsigned char)text[i + k] & 0x3F);
    }
    i += n;
    if (cp == ' ' || cp == '\n' || cp == '\t' || cp == 0x3000) continue;
    units += cp >= 0x2E80 && cp < 0xFF00 ? 3 : 1;
  }
  return ms >= units * 40;
}
}  // namespace p3a::core
