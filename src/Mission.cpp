#include "Mission.h"

#include "Game.h"
#include "GameDb.h"
#include "Records.h"
#include "Strings.h"
#include "World.h"

#include <windows.h>

#include <array>
#include <cmath>
#include <cstring>
#include <vector>

namespace cmf::mission {
namespace {
using namespace cmf::rec;

// Quest manager + 24: entries, +32 count; a 64-byte entry per quest record:
// +0 record, +40 its quest object, +52 eleven bytes the game saves
// (completes, presented, new, available, ..., complete last, failed last).
constexpr uintptr_t kTableOffset = 24, kEntrySize = 64, kEntryQuestOffset = 40, kEntrySavedOffset = 52;
constexpr uintptr_t kQuestStateOffset = 296, kQuestPendingOffset = 300, kQuestRecordOffset = 600;
constexpr uintptr_t kQuestObjectivesOffset = 392; // +8: first objective entry; its +28: progress
constexpr uint32_t kQuestOfRecordRva = 0x4FA558;     // (record) -> its quest object
constexpr uint32_t kStartQuestRva = 0x19F060C;       // ActivateBypassTrigger(quest)
constexpr uint32_t kDisplayObjectiveRva = 0x7D3B84;  // (quest, objective record, visible)
constexpr uint32_t kFailQuestRva = 0x19F2CE8, kCancelQuestRva = 0x19F10C4; // (quest)
constexpr uint32_t kActiveQuestRva = 0x103508;       // () -> the active quest or 0
constexpr uint32_t kQuestVtableRva = 0x1F9DFE0;
constexpr uint32_t kNameProperty = 0x87B8EE23, kTypeProperty = 0x9E810EAA; // property hashes, names not known

constexpr int kInactive = 0, kActive = 17, kCompleted = 20;
constexpr uint64_t kSettleMs = 300, kStartTimeoutMs = 30000, kStuckMs = 30000;
constexpr const char *kDonor = "DEBUGTEST", *kQuestType = "TribeFight";
constexpr const char *kNameKey = "CMF_QUEST_NAME", *kDescKey = "CMF_QUEST_DESC", *kObjectiveKey = "CMF_QUEST_OBJECTIVE";

struct Edit {
  Record *record = nullptr;
  Original original;
};

struct Run {
  enum class Phase { Idle, Settle, Running } phase = Phase::Idle;
  MissionDef def;
  uintptr_t quest = 0, donor = 0, objective = 0;
  std::vector<Edit> edits;
  bool haveSaved = false;
  std::array<uint8_t, 11> saved{};
  int state = -2, outcome = 0, target = 1;
  bool started = false, active = false;
  uint64_t since = 0, stateSince = 0, activeSince = 0;
  bool cancelAsked = false;
  const char *failed = nullptr; // why we asked the game to fail the quest
  world::Position origin{};
  std::vector<bool> waveDone;
  std::vector<uintptr_t> enemies;
} g_run;
std::string g_last = "No mission has run yet.";
int g_made = 0;

const rec::Allocate kAllocate = [](size_t bytes) { return Keep(bytes); };

bool Supported() {
  for (const uint32_t address : {kQuestOfRecordRva, kStartQuestRva, kDisplayObjectiveRva, kFailQuestRva, kCancelQuestRva,
                                 kActiveQuestRva, kQuestVtableRva})
    if (!Rva(address)) return false;
  return true;
}

int QuestState(uintptr_t quest) {
  int32_t pending = -1, current = 0;
  if (!quest || !Read(quest + kQuestPendingOffset, pending) || !Read(quest + kQuestStateOffset, current)) return -1;
  return pending != -1 ? pending : current;
}

bool IsQuestObject(uintptr_t object) {
  uintptr_t vtable = 0;
  return object && Read(object, vtable) && vtable == At(kQuestVtableRva);
}

uintptr_t QuestOf(uintptr_t record) {
  __try {
    return Call<uintptr_t>(kQuestOfRecordRva, record);
  } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}

uintptr_t ActiveQuest() {
  __try {
    return Call<uintptr_t>(kActiveQuestRva);
  } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}

bool QuestCall(uint32_t address, uintptr_t quest) {
  __try {
    Call<uintptr_t>(address, quest);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

bool ShowObjective(uintptr_t quest, uintptr_t objective) {
  __try {
    Call<uintptr_t>(kDisplayObjectiveRva, quest, objective, char{1});
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

uintptr_t EntryOf(uintptr_t questRecord) {
  const uintptr_t manager = db::QuestManager();
  uintptr_t entries = 0;
  uint32_t count = 0;
  if (!manager || !Read(manager + kTableOffset, entries) || !Read(manager + kTableOffset + 8, count)) return 0;
  for (uint32_t i = 0; i < count; ++i) {
    uintptr_t record = 0;
    if (Read(entries + kEntrySize * i, record) && record == questRecord) return entries + kEntrySize * i;
  }
  return 0;
}

Record *Own(uintptr_t address) {
  auto *record = reinterpret_cast<Record *>(address);
  if (record == nullptr || record->values == nullptr || (record->flags & kValuesElsewhere)) return nullptr;
  g_run.edits.push_back({record, Privatize(*record, kAllocate)});
  return record;
}

void RestoreEdits() {
  for (auto it = g_run.edits.rbegin(); it != g_run.edits.rend(); ++it) Restore(*it->record, it->original);
  g_run.edits.clear();
}

bool SetText(Record &r, uint32_t property, const char *key) {
  return Set(r, property, reinterpret_cast<uint64_t>(KeepText(key)), kAllocate);
}

// Gives the two records the mission's texts, rule, count and rewards. Empty
// when done, else what is wrong.
std::string Rewrite() {
  const MissionDef &def = g_run.def;
  const uintptr_t type = db::Record("Quest/Types", kQuestType);
  const uintptr_t rule = db::Record("Quest/AutoObjectives", def.rule.c_str());
  if (!type) return "the game has no quest type TribeFight";
  if (!rule) return "the game has no counting rule " + def.rule;
  std::vector<uint64_t> items;
  for (const std::string &name : def.rewardItems) {
    const uintptr_t item = db::Record("Inventory/Items", name.c_str());
    if (!item) return "the game has no item " + name;
    items.push_back(item);
  }
  strings::Set(kNameKey, Widen(def.name));
  strings::Set(kDescKey, Widen(def.desc.empty() ? def.objective : def.desc));
  strings::Set(kObjectiveKey, Widen(def.objective));
  Record *objective = Own(g_run.objective);
  Record *donor = Own(g_run.donor);
  if (objective == nullptr || donor == nullptr) return "the game's test quest records are not as expected";
  bool ok = SetText(*objective, kNameProperty, kObjectiveKey);
  ok = Set(*objective, NameHash("AutoObjective"), rule, kAllocate) && ok;
  ok = Set(*objective, NameHash("CompleteProgress"), static_cast<uint32_t>(g_run.target), kAllocate) && ok;
  ok = SetText(*donor, kNameProperty, kNameKey) && ok;
  for (const char *property : {"Description", "StartPointDescription", "ShortDescription"})
    if (FindDescriptor(*donor, NameHash(property)) != nullptr) ok = SetText(*donor, NameHash(property), kDescKey) && ok;
  ok = Set(*donor, kTypeProperty, type, kAllocate) && ok;
  if (!items.empty())
    ok = SetList(*donor, NameHash("ItemRewards"), items.data(), static_cast<uint16_t>(items.size()), kAllocate) && ok;
  return ok ? std::string() : "a property of the test quest records could not be set";
}

int Progress() {
  uintptr_t first = 0;
  uint8_t progress = 0;
  return g_run.quest && Read(g_run.quest + kQuestObjectivesOffset + 8, first) && first && Read(first + 28, progress)
             ? progress
             : 0;
}

void SpawnWave(size_t index) {
  const MissionWave &wave = g_run.def.waves[index];
  world::Position at{};
  const uintptr_t enemy = world::Enemy(wave.enemy.c_str());
  if (!enemy || !world::PlayerPosition(at)) {
    Log("wave %zu: %s could not be placed", index + 1, wave.enemy.c_str());
    return;
  }
  int placed = 0;
  for (int i = 0; i < wave.count; ++i) {
    // Waves start at different points of the ring so they do not stack.
    const float angle = 6.2831853f * (static_cast<float>(i) + 0.5f) / static_cast<float>(wave.count) +
                        1.0471976f * static_cast<float>(index);
    const world::Position spot{at[0] + std::cos(angle) * static_cast<float>(g_run.def.radius), at[1],
                               at[2] + std::sin(angle) * static_cast<float>(g_run.def.radius)};
    if (const uintptr_t npc = world::Spawn(enemy, spot)) {
      g_run.enemies.push_back(npc);
      ++placed;
    }
  }
  Log("wave %zu: %d of %d %s placed", index + 1, placed, wave.count, wave.enemy.c_str());
}

void Finish(const char *why) {
  // A failed quest goes from PostActive straight to Cleanup, like one the
  // game ends when the player dies; only a completed one shows its state.
  const std::string result = g_run.outcome == kCompleted ? "Mission complete."
                             : g_run.failed            ? std::string("Mission failed: ") + g_run.failed + "."
                                                       : "Mission ended early.";
  Log("mission %s over: %s (%s)", g_run.def.file.c_str(), result.c_str(), why);
  if (g_run.outcome == kCompleted && g_run.def.mirian > 0)
    Log("reward: %d Mirian %s", g_run.def.mirian, world::AddMirian(g_run.def.mirian) ? "paid" : "NOT paid");
  int sent = 0;
  for (const uintptr_t npc : g_run.enemies)
    if (world::Alive(npc)) sent += world::Despawn(npc);
  if (sent) Log("%d enemies left standing leave once out of sight", sent);
  // The record's counters go back to what they were, so later saves hold no
  // trace of the mission.
  if (const uintptr_t entry = g_run.haveSaved ? EntryOf(g_run.donor) : 0) Write(entry + kEntrySavedOffset, g_run.saved);
  // A quest object left bound to an available record would be started again
  // by the game's own quest evaluation.
  if (IsQuestObject(g_run.quest)) {
    if (QuestState(g_run.quest) == kInactive)
      Log("quest object removed: %s", world::RemoveObject(g_run.quest) ? "done" : "FAULT");
    else
      Log("the quest object is still in state %d and stays", QuestState(g_run.quest));
  }
  RestoreEdits();
  g_last = result;
  g_run = {};
}
} // namespace

void Validate(MissionDef &def) {
  for (const MissionWave &wave : def.waves)
    if (!world::Enemy(wave.enemy.c_str())) def.errors.push_back("the game has no enemy called " + wave.enemy);
  if (!db::Record("Quest/AutoObjectives", def.rule.c_str())) def.errors.push_back("the game has no rule called " + def.rule);
  for (const std::string &item : def.rewardItems)
    if (!db::Record("Inventory/Items", item.c_str())) def.errors.push_back("the game has no item called " + item);
  if (!def.region.empty() && !db::Record("Interface/NavMarkerTypes", def.icon.c_str()))
    def.errors.push_back("the game has no marker icon called " + def.icon);
}

std::string Start(const MissionDef &def) {
  if (g_run.phase != Run::Phase::Idle) return "a mission is already running";
  if (!Supported()) return "this build of the game is not supported (an address was not found)";
  if (!def.errors.empty()) return def.errors.front();
  if (!db::Ready() || !world::Player()) return "no save is loaded";
  if (ActiveQuest()) return "another quest is active";
  g_run = {};
  g_run.def = def;
  g_run.target = def.Target() > 0 ? def.Target() : 1;
  g_run.donor = db::Record("Quest/Quests", kDonor);
  if (!g_run.donor) {
    g_run = {};
    return "the game's test quest record is missing";
  }
  if (QuestOf(g_run.donor)) {
    g_run = {};
    return "the game's test quest is in use";
  }
  g_run.objective =
      static_cast<uintptr_t>(Get(*reinterpret_cast<const Record *>(g_run.donor), NameHash("Objectives")).First());
  if (!g_run.objective || !strings::EnsureHook()) {
    g_run = {};
    return "the game's test quest has no objective, or its string table was not found";
  }
  if (std::string wrong = Rewrite(); !wrong.empty()) {
    RestoreEdits();
    g_run = {};
    return wrong;
  }
  if (const uintptr_t entry = EntryOf(g_run.donor)) g_run.haveSaved = Read(entry + kEntrySavedOffset, g_run.saved);
  world::Position at{};
  world::PlayerPosition(at);
  g_run.origin = at;
  const std::string objectName = "CMF_Quest_" + std::to_string(++g_made);
  // The object reads its QuestRecord property and binds itself to that record.
  g_run.quest = world::CreateObject("Quest", "QuestRecord", kDonor, at, objectName.c_str());
  if (!IsQuestObject(g_run.quest)) {
    RestoreEdits();
    g_run = {};
    return "the engine did not create the quest object";
  }
  Log("mission %s: quest object %p, count %d, rule %s", def.file.c_str(), reinterpret_cast<void *>(g_run.quest),
      g_run.target, def.rule.c_str());
  g_run.waveDone.assign(def.waves.size(), false);
  g_run.phase = Run::Phase::Settle;
  g_run.since = GetTickCount64();
  return {};
}

void Tick() {
  if (g_run.phase == Run::Phase::Idle) return;
  const uint64_t now = GetTickCount64();
  if (!IsQuestObject(g_run.quest)) {
    Finish("the quest object is gone");
    return;
  }
  int state = QuestState(g_run.quest);
  if (g_run.phase == Run::Phase::Settle) {
    if (now - g_run.since < kSettleMs) return;
    // The game starts a quest of an available record by itself as soon as
    // its object exists; otherwise we start it.
    if (QuestOf(g_run.donor) != g_run.quest || state < kInactive) {
      Finish("the quest object was not bound to its record");
      return;
    }
    if (state == kInactive && !QuestCall(kStartQuestRva, g_run.quest)) {
      Finish("the start call failed");
      return;
    }
    g_run.phase = Run::Phase::Running;
    g_run.since = g_run.stateSince = now;
    state = QuestState(g_run.quest);
  }
  if (state != g_run.state) {
    g_run.state = state;
    g_run.stateSince = now;
    Log("quest state %d", state);
    if (state > 2) g_run.started = true;
    if (state == kCompleted) g_run.outcome = state;
    if (state == kActive && !g_run.active) {
      g_run.active = true;
      g_run.activeSince = now;
      Log("objective shown: %s", ShowObjective(g_run.quest, g_run.objective) ? "done" : "FAULT");
    }
    if (state == kInactive && g_run.started) {
      Finish("the quest ran and is inactive again");
      return;
    }
  }
  if (!g_run.started && now - g_run.since > kStartTimeoutMs) {
    Finish("the quest did not start");
    return;
  }
  if (state != kActive) {
    // A state that waits for something we did not give it.
    if (g_run.started && state != kInactive && now - g_run.stateSince > kStuckMs && !g_run.cancelAsked) {
      g_run.cancelAsked = true;
      Log("state %d has not moved for %llu s: cancelling: %s", state, kStuckMs / 1000,
          QuestCall(kCancelQuestRva, g_run.quest) ? "asked" : "FAULT");
    }
    return;
  }
  const int progress = Progress();
  for (size_t i = 0; i < g_run.def.waves.size(); ++i)
    if (!g_run.waveDone[i] && progress >= g_run.def.waves[i].after) {
      g_run.waveDone[i] = true;
      SpawnWave(i);
    }
  const MissionDef &def = g_run.def;
  world::Position at{};
  const bool timeUp = def.timeLimit > 0 && now - g_run.activeSince > static_cast<uint64_t>(def.timeLimit) * 1000;
  bool left = false;
  if (def.leaveDistance > 0 && world::PlayerPosition(at)) {
    const float dx = at[0] - g_run.origin[0], dz = at[2] - g_run.origin[2];
    left = dx * dx + dz * dz > static_cast<float>(def.leaveDistance) * static_cast<float>(def.leaveDistance);
  }
  if ((timeUp || left) && !g_run.failed) {
    g_run.failed = timeUp ? "time ran out" : "you left the area";
    Log("%s: failing the quest: %s", g_run.failed, QuestCall(kFailQuestRva, g_run.quest) ? "asked" : "FAULT");
  }
}

bool Running() { return g_run.phase != Run::Phase::Idle; }

void Fail() {
  if (g_run.phase != Run::Phase::Running || g_run.state != kActive || g_run.failed) return;
  g_run.failed = "abandoned";
  Log("abandon asked: %s", QuestCall(kFailQuestRva, g_run.quest) ? "done" : "FAULT");
}

Status Current() {
  Status status;
  status.running = Running();
  status.state = g_run.state;
  status.progress = status.running ? Progress() : 0;
  status.target = g_run.target;
  status.name = g_run.def.file;
  status.last = g_last;
  return status;
}

} // namespace cmf::mission
