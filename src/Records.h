#pragma once
// Live game database records, as the game reads them (0x25180C, 0x251BD0,
// 0x1CB3B0). Pure memory helpers, no game calls, so they run in unit tests.
#include <cstdint>
#include <cstring>
#include <functional>
#include <string_view>
#include <vector>

namespace cmf::rec {

// byte_1DB50D0: the case folding table of the game's name hash (0x423E70).
// Property names and localized string ids use the same hash.
inline constexpr uint8_t kCaseMap[256] = {
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  37, 58, 51, 60, 61, 62, 64, 50, 66, 67, 65, 40,
    54, 39, 55, 52, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 49, 48, 56, 41, 57, 53, 59, 1,
    2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,
    24, 25, 26, 44, 42, 45, 63, 38, 68, 1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13,
    14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 46, 43, 47, 69};

constexpr uint32_t NameHash(std::string_view text, uint32_t hash = 0) {
  for (const char c : text)
    hash = hash * 919u + kCaseMap[static_cast<uint8_t>(c)];
  return hash;
}

// +0 property count, +1 flags, +8 descriptors (16 bytes each), +16 8-byte
// values, +24 category, +32 name (named records only, flag 2).
// Flag 1: descriptors are sorted by the hash at +0. Without it a sorted view
// is keyed by the hash at +4 and its byte +9 names the descriptor. Either way
// a descriptor holds its value count at +12 and its first value at +14.
struct Record {
  uint8_t propertyCount;
  uint8_t flags;
  uint8_t pad[6];
  uint8_t *descriptors;
  uint64_t *values;
  void *category;
  const char *name;
};
static_assert(sizeof(Record) == 40);

constexpr uint8_t kSortedByFirstHash = 1;
constexpr uint8_t kNamed = 2;
// The game asks another table for this record's values (0x1159200).
constexpr uint8_t kValuesElsewhere = 0x10;

inline uint32_t Load32(const uint8_t *p) {
  uint32_t v;
  std::memcpy(&v, p, 4);
  return v;
}
inline uint16_t Load16(const uint8_t *p) {
  uint16_t v;
  std::memcpy(&v, p, 2);
  return v;
}

// The descriptor of a property, or null when the record has none.
inline uint8_t *FindDescriptor(const Record &r, uint32_t hash) {
  for (int i = 0; i < r.propertyCount; ++i) {
    uint8_t *entry = r.descriptors + 16 * i;
    if (r.flags & kSortedByFirstHash) {
      if (Load32(entry) == hash)
        return entry;
    } else if (Load32(entry + 4) == hash) {
      return entry[9] < r.propertyCount ? r.descriptors + 16 * entry[9] : nullptr;
    }
  }
  return nullptr;
}

struct Values {
  uint64_t *data = nullptr;
  uint16_t count = 0;
  uint64_t operator[](int i) const { return data[i]; }
  uint64_t First() const { return count ? data[0] : 0; }
};

inline Values Get(const Record &r, uint32_t hash) {
  const uint8_t *d = FindDescriptor(r, hash);
  if (d == nullptr || r.values == nullptr)
    return {};
  return {r.values + Load16(d + 14), Load16(d + 12)};
}

// The texts of a string property (kind 4): char pointers, as 0x1159200
// returns them. A value that is a small number is no pointer and is skipped.
inline std::vector<const char *> Texts(const Record &r, uint32_t hash) {
  std::vector<const char *> out;
  const uint8_t *d = FindDescriptor(r, hash);
  if (d == nullptr || r.values == nullptr || (r.flags & kValuesElsewhere) || (d[10] & 0x3F) != 4)
    return out;
  const Values values = Get(r, hash);
  for (int i = 0; i < values.count; ++i)
    if (values[i] > 0xFFFF)
      out.push_back(reinterpret_cast<const char *>(values[i]));
  return out;
}

// An enum property (kind 5) holds NameHash of its value's name, not text
// (read live: ConditionType CharacterName is 0xC2C8D55C).
inline bool EnumIs(const Record &r, uint32_t hash, std::string_view value) {
  const uint8_t *d = FindDescriptor(r, hash);
  return d != nullptr && r.values != nullptr && !(r.flags & kValuesElsewhere) && (d[10] & 0x3F) == 5 &&
         static_cast<uint32_t>(Get(r, hash).First()) == NameHash(value);
}

// Values the record's descriptors reach into.
inline size_t ValueTotal(const Record &r) {
  size_t total = 0;
  for (int i = 0; i < r.propertyCount; ++i) {
    const uint8_t *d = r.descriptors + 16 * i;
    const size_t end = size_t{Load16(d + 14)} + Load16(d + 12);
    total = end > total ? end : total;
  }
  return total;
}

// Zeroed memory that lives as long as the game: the game keeps pointers into
// what we build.
using Allocate = std::function<void *(size_t bytes)>;

// A record of our own with private descriptors and values, same category.
inline Record *Clone(const Record &source, const Allocate &allocate) {
  auto *copy = static_cast<Record *>(allocate(sizeof(Record)));
  std::memcpy(copy, &source, (source.flags & kNamed) ? sizeof(Record) : 32);
  const size_t total = ValueTotal(source);
  copy->descriptors = static_cast<uint8_t *>(allocate(16 * size_t{source.propertyCount} + 16));
  std::memcpy(copy->descriptors, source.descriptors, 16 * size_t{source.propertyCount});
  copy->values = static_cast<uint64_t *>(allocate(8 * (total + 1)));
  if (total)
    std::memcpy(copy->values, source.values, 8 * total);
  return copy;
}

// Replaces a property's values. The record must own its descriptors (a
// clone, or after Privatize). The new values go after the old ones in a new
// array, so a reader holding the old layout still finds valid values; the
// descriptor's count and first are then written in one 32-bit store.
inline bool SetList(Record &r, uint32_t hash, const uint64_t *values, uint16_t count,
                    const Allocate &allocate) {
  uint8_t *d = FindDescriptor(r, hash);
  if (d == nullptr)
    return false;
  const size_t total = ValueTotal(r);
  if (total + count > 0xFFFF)
    return false;
  auto *grown = static_cast<uint64_t *>(allocate(8 * (total + count + 1)));
  if (total)
    std::memcpy(grown, r.values, 8 * total);
  if (count)
    std::memcpy(grown + total, values, 8 * size_t{count});
  r.values = grown;
  const uint32_t packed = uint32_t{count} | (static_cast<uint32_t>(total) << 16);
  std::memcpy(d + 12, &packed, 4);
  return true;
}

inline bool Set(Record &r, uint32_t hash, uint64_t value, const Allocate &allocate) {
  return SetList(r, hash, &value, 1, allocate);
}

inline bool Clear(Record &r, uint32_t hash, const Allocate &allocate) {
  return SetList(r, hash, nullptr, 0, allocate);
}

// A bool (kind 1 at +10) is bit (first & 31) of the value slot first >> 5
// (0x1157114, 0x274AE8). The record must own its values.
inline bool SetBool(Record &r, uint32_t hash, bool on) {
  const uint8_t *d = FindDescriptor(r, hash);
  if (d == nullptr || (d[10] & 0x3F) != 1 || Load16(d + 12) == 0)
    return false;
  const uint16_t bit = Load16(d + 14);
  const uint64_t mask = uint64_t{1} << (bit & 31);
  uint64_t &slot = r.values[bit >> 5];
  slot = on ? slot | mask : slot & ~mask;
  return true;
}

// Gives a game record its own copies of descriptors and values (records of
// one type may share a descriptor table). Values first: the old descriptors
// stay valid against the copied values.
struct Original {
  uint8_t *descriptors = nullptr;
  uint64_t *values = nullptr;
  uint8_t propertyCount = 0, flags = 0;
};
inline Original Privatize(Record &r, const Allocate &allocate) {
  const Original original{r.descriptors, r.values, r.propertyCount, r.flags};
  const size_t total = ValueTotal(r);
  auto *values = static_cast<uint64_t *>(allocate(8 * (total + 1)));
  if (total)
    std::memcpy(values, r.values, 8 * total);
  auto *descriptors = static_cast<uint8_t *>(allocate(16 * size_t{r.propertyCount} + 16));
  std::memcpy(descriptors, r.descriptors, 16 * size_t{r.propertyCount});
  r.values = values;
  r.descriptors = descriptors;
  return original;
}

// A game record reads another record's properties (same category) but keeps
// its address, so its record index stays valid (0x1898E8), and its name.
inline Original Adopt(Record &r, const Record &content) {
  const Original original{r.descriptors, r.values, r.propertyCount, r.flags};
  r.descriptors = content.descriptors;
  r.values = content.values;
  r.flags = static_cast<uint8_t>((content.flags & ~kNamed) | (r.flags & kNamed));
  r.propertyCount = content.propertyCount;
  return original;
}

// Undoes Privatize or Adopt. Descriptors first: after Privatize they index
// the old layout, which the private values still hold as their prefix.
inline void Restore(Record &r, const Original &original) {
  r.descriptors = original.descriptors;
  r.values = original.values;
  r.flags = original.flags;
  r.propertyCount = original.propertyCount;
}

inline uint64_t PackRange(float min, float max) {
  uint32_t lo, hi;
  std::memcpy(&lo, &min, 4);
  std::memcpy(&hi, &max, 4);
  return uint64_t{lo} | (uint64_t{hi} << 32);
}

} // namespace cmf::rec
