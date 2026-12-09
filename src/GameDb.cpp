#include "GameDb.h"

#include "Game.h"

#include <mutex>
#include <unordered_map>

namespace cmf::db {
namespace {
constexpr uint32_t kRootRva = 0x26FFAA8;       // -> the game's systems root
constexpr uintptr_t kQuestManagerOffset = 0x6C60;
constexpr uintptr_t kQuestListOffset = 40;     // quest manager: its table's Quest/Quests list
// A list: +0 name, +0x28 record count, +0x38 records, +80 name hash. The
// lists sit in one array, sorted by that hash.
constexpr uintptr_t kListSize = 88, kListCount = 0x28, kListRecords = 0x38, kListHash = 80;
constexpr uintptr_t kRecordSize = 40, kRecordFlags = 1, kRecordName = 32;
constexpr uint8_t kNamedRecord = 2;
constexpr int kMaxLists = 6000, kMaxRecords = 200000;

std::mutex g_mutex;
std::unordered_map<std::string, uintptr_t> g_lists;
std::unordered_map<uintptr_t, std::unordered_map<std::string, uintptr_t>> g_records;

bool ListName(uintptr_t list, std::string &name, uint32_t &hash) {
  uintptr_t text = 0;
  int32_t count = -1;
  if (!Read(list, text) || !text || !Read(list + kListCount, count) || count < 0 || count > kMaxRecords ||
      !Read(list + kListHash, hash))
    return false;
  name = ReadText(text, 160);
  if (name.empty()) return false;
  for (const char c : name)
    if (c < 0x20 || c > 0x7E) return false;
  return true;
}

// Walks the list array both ways from the Quest/Quests list for as long as
// the entries look like lists and their hashes keep their order.
void LoadLists() {
  uintptr_t start = 0;
  const uintptr_t manager = QuestManager();
  if (!manager || !Read(manager + kQuestListOffset, start) || !start) return;
  std::string name;
  uint32_t hash = 0, edge = 0;
  if (!ListName(start, name, hash)) return;
  g_lists[name] = start;
  edge = hash;
  for (int i = 1; i < kMaxLists; ++i) {
    const uintptr_t list = start - kListSize * static_cast<uintptr_t>(i);
    if (!ListName(list, name, hash) || hash >= edge) break;
    g_lists[name] = list;
    edge = hash;
  }
  ListName(start, name, edge);
  for (int i = 1; i < kMaxLists; ++i) {
    const uintptr_t list = start + kListSize * static_cast<uintptr_t>(i);
    if (!ListName(list, name, hash) || hash <= edge) break;
    g_lists[name] = list;
    edge = hash;
  }
  Log("game database: %zu lists", g_lists.size());
}

const std::unordered_map<std::string, uintptr_t> &RecordsOf(uintptr_t list) {
  auto &records = g_records[list];
  if (!records.empty()) return records;
  uintptr_t first = 0;
  int32_t count = 0;
  if (!Read(list + kListRecords, first) || !first || !Read(list + kListCount, count) || count <= 0 ||
      count > kMaxRecords)
    return records;
  for (int32_t i = 0; i < count; ++i) {
    const uintptr_t record = first + kRecordSize * static_cast<uintptr_t>(i);
    const std::string name = RecordName(record);
    if (!name.empty()) records.emplace(name, record);
  }
  return records;
}
} // namespace

uintptr_t QuestManager() {
  uintptr_t root = 0, manager = 0;
  const uintptr_t global = At(kRootRva);
  return global && Read(global, root) && root && Read(root + kQuestManagerOffset, manager) ? manager : 0;
}

bool Ready() {
  uintptr_t list = 0;
  const uintptr_t manager = QuestManager();
  return manager && Read(manager + kQuestListOffset, list) && list != 0;
}

uintptr_t List(const char *name) {
  std::lock_guard<std::mutex> lock(g_mutex);
  if (g_lists.empty()) LoadLists();
  const auto it = g_lists.find(name);
  return it == g_lists.end() ? 0 : it->second;
}

uintptr_t Record(const char *list, const char *name) {
  const uintptr_t found = List(list);
  if (!found) return 0;
  std::lock_guard<std::mutex> lock(g_mutex);
  const auto &records = RecordsOf(found);
  const auto it = records.find(name);
  return it == records.end() ? 0 : it->second;
}

std::string RecordName(uintptr_t record) {
  uint8_t flags = 0;
  uintptr_t text = 0;
  if (!record || !Read(record + kRecordFlags, flags) || !(flags & kNamedRecord) || !Read(record + kRecordName, text))
    return {};
  return ReadText(text, 200);
}

std::vector<std::pair<std::string, uintptr_t>> Records(const char *list) {
  std::vector<std::pair<std::string, uintptr_t>> out;
  const uintptr_t found = List(list);
  if (!found) return out;
  uintptr_t first = 0;
  int32_t count = 0;
  if (!Read(found + kListRecords, first) || !first || !Read(found + kListCount, count) || count <= 0 ||
      count > kMaxRecords)
    return out;
  for (int32_t i = 0; i < count; ++i) {
    const uintptr_t record = first + kRecordSize * static_cast<uintptr_t>(i);
    std::string name = RecordName(record);
    if (!name.empty()) out.emplace_back(std::move(name), record);
  }
  return out;
}

} // namespace cmf::db
