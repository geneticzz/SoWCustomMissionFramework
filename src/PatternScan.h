#pragma once
// Finds the game's addresses by byte pattern, all rows in one pass over the
// game's code, and by chain where no pattern can tell an address apart. Pure,
// so the unit tests run it on their own buffers. The rows come from
// AddressPatterns.inc (docs/internals.md, "Addresses").
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace SOWPatterns {

// A pattern row: sig is "48 8B 05 ? ? ? ?". A chain row: sig is "@" and
// steps separated by ';', run from left to right on a current address:
//   S:text  the one place the string text sits whole in read-only data
//   P:0x..  the address the pattern row of that Steam address found
//   X       the one 4-byte field in code that, read as a rel32 from its own
//           end, points at the current address; the field's address
//   R       follow the rel32 at the current address (inside the code)
//   +n -n   add an offset (decimal or 0x hex)
// Every step must find exactly one thing, else the row finds nothing.
// Several rows may have the same Steam address: alternatives (another build's
// code), of which the first that finds a place counts.
struct Row {
  uint32_t steam;  // the address in the Steam build: what the sources use
  const char *sig; // the pattern, or the chain
  int32_t at;      // offset in the match of the spot, or of the referencing instruction
  int32_t disp;    // -1: the address is match + at; else where in that instruction its rel32 sits
  int32_t next;    // that instruction's length (rel32 counts from its end)
  int32_t delta;   // added to where the rel32 points (a field of a global)
};

// A section of the image as mapped.
struct Section {
  uint32_t rva, size;
  bool code; // executable; the first one is where patterns and X look
  bool text; // read-only data: where S looks
};

namespace detail {
struct Parsed {
  std::vector<uint8_t> bytes, fixed;
  size_t anchor = 0; // start of the first four fixed bytes in a row
  bool usable = false;
};

inline Parsed Parse(const char *sig) {
  Parsed p;
  if (sig[0] == '@') return p; // a chain
  for (const char *c = sig; *c;) {
    if (*c == ' ') {
      ++c;
    } else if (*c == '?') {
      p.bytes.push_back(0);
      p.fixed.push_back(0);
      while (*c == '?') ++c;
    } else {
      auto nibble = [](char h) { return static_cast<uint8_t>(h <= '9' ? h - '0' : (h | 0x20) - 'a' + 10); };
      if (!c[1]) return p;
      p.bytes.push_back(static_cast<uint8_t>(nibble(c[0]) << 4 | nibble(c[1])));
      p.fixed.push_back(1);
      c += 2;
    }
  }
  for (size_t i = 0; i + 4 <= p.fixed.size(); ++i) {
    if (p.fixed[i] && p.fixed[i + 1] && p.fixed[i + 2] && p.fixed[i + 3]) {
      p.anchor = i;
      p.usable = true;
      break;
    }
  }
  return p;
}

inline uint32_t Load32(const uint8_t *p) {
  uint32_t v;
  std::memcpy(&v, p, 4);
  return v;
}
} // namespace detail

// The address each row finds in code (size bytes that start at codeRva), or 0
// when its pattern matches anywhere but exactly once (overlapping matches count).
inline std::vector<uint32_t> Resolve(const uint8_t *code, size_t size, uint32_t codeRva, const Row *rows,
                                     size_t count) {
  std::vector<detail::Parsed> parsed(count);
  std::vector<std::pair<uint32_t, uint32_t>> keys; // first four fixed bytes -> row
  std::vector<uint64_t> seen(1024);                // low 16 bits of the keys, to skip most positions
  for (size_t i = 0; i < count; ++i) {
    parsed[i] = detail::Parse(rows[i].sig);
    if (!parsed[i].usable) continue;
    const uint32_t key = detail::Load32(parsed[i].bytes.data() + parsed[i].anchor);
    keys.emplace_back(key, static_cast<uint32_t>(i));
    seen[(key & 0xFFFF) >> 6] |= 1ull << (key & 63);
  }
  std::sort(keys.begin(), keys.end());

  std::vector<uint32_t> hits(count, 0);
  std::vector<size_t> first(count, 0);
  for (size_t pos = 0; pos + 4 <= size; ++pos) {
    const uint32_t key = detail::Load32(code + pos);
    if (!(seen[(key & 0xFFFF) >> 6] >> (key & 63) & 1)) continue;
    auto it = std::lower_bound(keys.begin(), keys.end(), std::make_pair(key, 0u));
    for (; it != keys.end() && it->first == key; ++it) {
      const detail::Parsed &p = parsed[it->second];
      if (pos < p.anchor || pos - p.anchor + p.bytes.size() > size) continue;
      const uint8_t *start = code + pos - p.anchor;
      bool match = true;
      for (size_t k = 0; k < p.bytes.size() && match; ++k) match = !p.fixed[k] || start[k] == p.bytes[k];
      if (match && hits[it->second]++ == 0) first[it->second] = pos - p.anchor;
    }
  }

  std::vector<uint32_t> out(count, 0);
  for (size_t i = 0; i < count; ++i) {
    if (hits[i] != 1) continue;
    const Row &r = rows[i];
    const int64_t at = static_cast<int64_t>(first[i]) + r.at;
    if (r.disp < 0) {
      if (at >= 0) out[i] = static_cast<uint32_t>(codeRva + at);
      continue;
    }
    if (at < 0 || at + r.next > static_cast<int64_t>(size) || r.disp + 4 > r.next) continue;
    int32_t rel;
    std::memcpy(&rel, code + at + r.disp, 4);
    const int64_t target = static_cast<int64_t>(codeRva) + at + r.next + rel + r.delta;
    if (target > 0 && target <= UINT32_MAX) out[i] = static_cast<uint32_t>(target);
  }
  return out;
}

namespace detail {
struct Chain {
  size_t row = 0;
  std::vector<std::string> steps;
  size_t next = 0;
  int64_t cur = 0;
  bool done = false;
};

inline std::vector<std::string> Steps(const char *sig) {
  std::vector<std::string> steps;
  std::string step;
  for (const char *c = sig + 1;; ++c) {
    if (*c == ';' || *c == 0) {
      steps.push_back(step);
      step.clear();
      if (*c == 0) break;
    } else {
      step.push_back(*c);
    }
  }
  return steps;
}

// The one place text sits as a whole string (a zero byte on each side) in
// read-only data, or 0.
inline int64_t FindText(const uint8_t *base, const Section *sections, size_t count, const std::string &text) {
  std::string needle(1, '\0');
  needle += text;
  needle.push_back('\0');
  const std::boyer_moore_horspool_searcher search(needle.begin(), needle.end());
  int64_t found = 0;
  for (size_t i = 0; i < count; ++i) {
    if (!sections[i].text) continue;
    const char *begin = reinterpret_cast<const char *>(base + sections[i].rva), *end = begin + sections[i].size;
    for (const char *at = std::search(begin, end, search); at != end; at = std::search(at + 1, end, search)) {
      if (found) return 0;
      found = sections[i].rva + (at - begin) + 1;
    }
  }
  return found;
}

// Runs a chain's steps up to its next X, or to its end. False when a step fails.
inline bool Advance(Chain &c, const uint8_t *base, const Section *sections, size_t sectionCount, const Section &code,
                    const Row *rows, size_t count, const std::vector<uint32_t> &found) {
  for (; c.next < c.steps.size(); ++c.next) {
    const std::string &s = c.steps[c.next];
    if (s == "X") return true;
    if (s.rfind("S:", 0) == 0) {
      c.cur = FindText(base, sections, sectionCount, s.substr(2));
    } else if (s.rfind("P:", 0) == 0) {
      const auto want = std::strtoul(s.c_str() + 2, nullptr, 16);
      c.cur = 0;
      for (size_t i = 0; i < count && c.cur == 0; ++i)
        if (rows[i].steam == want && rows[i].sig[0] != '@') c.cur = found[i];
    } else if (s == "R") {
      if (c.cur < code.rva || c.cur + 4 > static_cast<int64_t>(code.rva) + code.size) return false;
      int32_t rel;
      std::memcpy(&rel, base + c.cur, 4);
      c.cur += 4 + rel;
    } else if (s[0] == '+' || s[0] == '-') {
      c.cur += std::strtoll(s.c_str(), nullptr, 0);
    } else {
      return false;
    }
    if (c.cur <= 0 || c.cur > UINT32_MAX) return false;
  }
  return true;
}

// Every chain row; the X steps of all chains share one pass over the code.
inline void RunChains(const uint8_t *base, const Section *sections, size_t sectionCount, const Section &code,
                      const Row *rows, size_t count, std::vector<uint32_t> &found) {
  std::vector<Chain> chains;
  for (size_t i = 0; i < count; ++i) {
    if (rows[i].sig[0] != '@') continue;
    chains.emplace_back();
    chains.back().row = i;
    chains.back().steps = Steps(rows[i].sig);
  }
  uint32_t imageEnd = 0;
  for (size_t i = 0; i < sectionCount; ++i) imageEnd = (std::max)(imageEnd, sections[i].rva + sections[i].size);
  for (;;) {
    std::vector<std::pair<uint32_t, size_t>> waiting; // X target -> chain
    for (size_t k = 0; k < chains.size(); ++k) {
      Chain &c = chains[k];
      if (c.done) continue;
      if (!Advance(c, base, sections, sectionCount, code, rows, count, found)) {
        c.done = true;
      } else if (c.next == c.steps.size()) {
        found[c.row] = static_cast<uint32_t>(c.cur);
        c.done = true;
      } else {
        waiting.emplace_back(static_cast<uint32_t>(c.cur), k);
      }
    }
    if (waiting.empty()) return;
    std::sort(waiting.begin(), waiting.end());
    std::vector<uint64_t> wanted((static_cast<size_t>(imageEnd) >> 8) / 64 + 1);
    for (const auto &w : waiting)
      if (w.first < imageEnd) wanted[(w.first >> 8) / 64] |= 1ull << ((w.first >> 8) % 64);
    std::vector<uint32_t> hits(waiting.size(), 0), field(waiting.size(), 0);
    const uint8_t *bytes = base + code.rva;
    for (uint32_t p = 0; p + 4 <= code.size; ++p) {
      uint32_t rel;
      std::memcpy(&rel, bytes + p, 4);
      const uint32_t target = code.rva + p + 4 + rel; // wraps like the CPU's rel32
      if (target >= imageEnd || !(wanted[(target >> 8) / 64] >> ((target >> 8) % 64) & 1)) continue;
      auto it = std::lower_bound(waiting.begin(), waiting.end(), std::make_pair(target, size_t{0}));
      for (; it != waiting.end() && it->first == target; ++it) {
        const size_t w = static_cast<size_t>(it - waiting.begin());
        if (hits[w]++ == 0) field[w] = code.rva + p;
      }
    }
    for (size_t w = 0; w < waiting.size(); ++w) {
      Chain &c = chains[waiting[w].second];
      if (hits[w] != 1) {
        c.done = true;
      } else {
        c.cur = field[w];
        ++c.next;
      }
    }
  }
}
} // namespace detail

// Every row in an image as mapped (the game's module, or a test buffer laid
// out the same way): patterns in the first executable section, then chains.
// 0 for a row that finds nothing or more than one place.
inline std::vector<uint32_t> ResolveImage(const uint8_t *base, const Section *sections, size_t sectionCount,
                                          const Row *rows, size_t count) {
  const Section *code = nullptr;
  for (size_t i = 0; i < sectionCount && code == nullptr; ++i)
    if (sections[i].code) code = &sections[i];
  if (code == nullptr) return std::vector<uint32_t>(count, 0);
  std::vector<uint32_t> found = Resolve(base + code->rva, code->size, code->rva, rows, count);
  detail::RunChains(base, sections, sectionCount, *code, rows, count, found);
  return found;
}

} // namespace SOWPatterns
