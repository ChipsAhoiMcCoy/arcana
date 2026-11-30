#include "core/walk_check.h"
#include <format>
#include <map>
#include <set>
#include <utility>

namespace p3a::core {
namespace {
bool is_upper_or_digit(char c) { return (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'); }
bool is_alnum(char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'); }
bool is_hex(char c) { return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'); }
bool word_char(char c) { return is_alnum(c) || c == '_'; }

void add(std::vector<std::string>& out, std::string f) {
  for (auto& e : out) if (e == f) return;
  out.push_back(std::move(f));
}

// Whole words of the text (letters, digits, underscores), ASCII only.
std::vector<std::string_view> words(std::string_view t) {
  std::vector<std::string_view> out;
  size_t i = 0;
  while (i < t.size()) {
    while (i < t.size() && !word_char(t[i])) ++i;
    size_t s = i;
    while (i < t.size() && word_char(t[i])) ++i;
    if (i > s) out.push_back(t.substr(s, i - s));
  }
  return out;
}
}  // namespace

std::vector<std::string> text_flags(std::string_view t) {
  std::vector<std::string> out;
  size_t b = t.find_first_not_of(" \t\r\n");
  if (b == std::string_view::npos) { out.push_back("empty"); return out; }
  for (size_t i = 0; i < t.size(); ++i) {
    char c = t[i];
    if (c == '{') {
      size_t e = t.find('}', i);
      if (e != std::string_view::npos && e > i + 1 && e - i < 32) {
        std::string_view in = t.substr(i + 1, e - i - 1);
        bool ok = true;
        for (char k : in) if (!word_char(k) && k != ':') ok = false;
        if (ok) add(out, std::format("placeholder {}", t.substr(i, e - i + 1)));
      }
    } else if (c == '%' && i + 1 < t.size()) {
      char n = t[i + 1];
      if (n == 's' || n == 'd' || n == 'i' || n == 'u' || n == 'f' || n == 'x' || (n == 'l' && i + 2 < t.size() && t[i + 2] == 's'))
        add(out, std::format("placeholder %{}", n));
    } else if (c == '<' && i + 1 < t.size() && (t[i + 1] == '/' || (t[i + 1] >= 'A' && t[i + 1] <= 'z' && is_alnum(t[i + 1])))) {
      size_t e = t.find('>', i);
      if (e != std::string_view::npos && e - i < 64) add(out, std::format("markup {}", t.substr(i, e - i + 1)));
    }
  }
  if (t.find("???") != std::string_view::npos) add(out, "unknown ???");
  // A label the game cut to fit its box ("Headphones (..."): three dots right after a word, ending it. A run of more
  // dots ("......", a pause in dialogue) is the game's own.
  for (size_t p = t.find("..."); p != std::string_view::npos; p = t.find("...", p + 3)) {
    size_t e = p + 3;
    bool run = (p > 0 && t[p - 1] == '.') || (e < t.size() && t[e] == '.');
    bool after_word = p > 0 && t[p - 1] != ' ';
    bool ends = e == t.size() || t[e] == ',' || t[e] == ' ' || t[e] == ')';
    if (!run && after_word && ends) { add(out, "cut short ..."); break; }
  }
  if (t.find("\xEF\xBF\xBD") != std::string_view::npos) add(out, "bad character");
  if (t.find("/Game/") != std::string_view::npos || t.find("Default__") != std::string_view::npos || t.find(".uasset") != std::string_view::npos)
    add(out, "asset path");
  for (std::string_view w : words(t)) {
    // An identifier the game never meant to show: SOME_NAME_01 (capitals and digits with an underscore), or 0x1F2.
    bool upper = w.size() >= 4 && w.find('_') != std::string_view::npos, letters = false;
    for (char k : w) { if (!is_upper_or_digit(k) && k != '_') upper = false; if (k >= 'A' && k <= 'Z') letters = true; }
    if (upper && letters && w.front() != '_' && w.back() != '_') add(out, std::format("raw id {}", w));
    if (w.size() >= 4 && w[0] == '0' && (w[1] == 'x' || w[1] == 'X')) {
      bool hex = true;
      for (char k : w.substr(2)) if (!is_hex(k)) hex = false;
      if (hex) add(out, std::format("raw id {}", w));
    }
    for (std::string_view nw : {"None", "null", "NULL", "nullptr", "undefined", "NaN", "nan", "TODO", "FIXME", "INVALID"})
      if (w == nw) add(out, std::format("null word {}", w));
  }
  return out;
}

std::string loose(std::string_view s) {
  std::string out;
  bool space = false;
  for (char c : s) {
    unsigned char u = (unsigned char)c;
    if (u >= 0x80 || is_alnum(c)) {
      if (space && !out.empty()) out += ' ';
      space = false;
      out += (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c;
    } else {
      space = true;
    }
  }
  return out;
}

void check_walk(std::vector<WalkItem>& items) {
  std::map<std::pair<std::string, std::string>, std::map<std::string, size_t>> seen;   // (stop, region) -> label -> first
  for (size_t i = 0; i < items.size(); ++i) {
    WalkItem& it = items[i];
    it.flags.clear();
    for (auto& f : text_flags(it.line)) add(it.flags, f);
    if (it.label != it.line)
      for (auto& f : text_flags(it.label)) if (f != "empty") add(it.flags, f);
    if (it.has_value && it.value_empty) add(it.flags, "value row says no value");
    std::string key = loose(it.label);
    if (key.empty()) continue;
    auto& group = seen[{it.stop, it.region}];
    auto [pos, fresh] = group.emplace(key, i);
    if (!fresh) add(it.flags, std::format("duplicate of #{}", pos->second + 1));
  }
}

std::vector<std::string> unspoken(const std::vector<std::string>& visible, const std::vector<std::string>& spoken) {
  std::vector<std::string> said;
  said.reserve(spoken.size());
  for (auto& s : spoken) said.push_back(loose(s));
  std::vector<std::string> out;
  std::set<std::string> done;
  for (auto& v : visible) {
    std::string k = loose(v);
    if (k.empty() || !done.insert(k).second) continue;
    bool covered = false;
    for (auto& s : said) if (s.find(k) != std::string::npos) { covered = true; break; }
    if (!covered) out.push_back(v);
  }
  return out;
}

std::string format_walk(const std::vector<WalkItem>& items) {
  std::string out, stop = "\x01";
  size_t flagged = 0;
  for (size_t i = 0; i < items.size(); ++i) {
    const WalkItem& it = items[i];
    if (it.stop != stop) { out += std::format("-- stop {}\n", it.stop.empty() ? "(default)" : it.stop); stop = it.stop; }
    const char* kind = it.has_value || it.adjusts ? "value" : it.activates ? "action" : "item";
    out += std::format("{}{}{}. {}  [{}{}]", it.focused ? ">" : " ", it.flags.empty() ? " " : "!", i + 1,
                       it.line.empty() ? std::string("(silent)") : it.line, kind, it.has_details ? ", details" : "");
    if (!it.flags.empty()) {
      ++flagged;
      out += "  FLAGS:";
      for (auto& f : it.flags) out += " " + f + ";";
      out.pop_back();
    }
    out += "\n";
  }
  out += std::format("== {} items, {} flagged\n", items.size(), flagged);
  return out;
}
}  // namespace p3a::core
