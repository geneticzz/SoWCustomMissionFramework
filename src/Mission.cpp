#include "Mission.h"

#include "Game.h"
#include "GameDb.h"
#include "Records.h"
#include "Strings.h"
#include "World.h"

#include <windows.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <cwctype>
#include <deque>
#include <regex>
#include <string>
#include <vector>

namespace cmf::mission {
namespace {
using namespace cmf::rec;

// Quest manager + 24: entries, +32 count; a 64-byte entry per quest record:
// +0 record, +40 its quest object, +52 eleven bytes the game saves
// (completes, presented, new, available, ..., complete last, failed last).
constexpr uintptr_t kTableOffset = 24, kEntrySize = 64, kEntryQuestOffset = 40, kEntrySavedOffset = 52;
constexpr uintptr_t kQuestStateOffset = 296, kQuestPendingOffset = 300, kQuestRecordOffset = 600;
// A quest's goals: +392 a vector (+8 begin, +16 end) of 64-byte entries: +0
// the objective record, +28 progress, +30 what it counts to, +31 shown. The
// game only counts on a goal that is shown, and the quest is complete when
// every goal is.
constexpr uintptr_t kQuestObjectivesOffset = 392, kGoalSize = 64, kGoalProgressOffset = 28, kGoalMaxOffset = 30;
constexpr uint32_t kIncrementObjectiveRva = 0x4AEF04; // (quest, objective record): one more on a shown goal
// Goal records the game does not use: the stages after the first are built on them.
constexpr const char *kStageGoals[] = {"TestWorld_Obj", "TrapTest_Obj", "PS_TestBud1_Obj1", "PS_TestBud1_Obj2"};
constexpr float kSpotReach = 30000.0f; // centimetres: a wave's own spot further off was written for another place
constexpr float kSpotRing = 200.0f;    // centimetres: how far around its spot a wave of several stands
constexpr uintptr_t kQuestTriggerOffset = 384, kObjectPositionOffset = 0xAC; // the quest's start trigger; where a world object stands
// A quest's captains: +0x1C8 its job list (made when it has none), filled by
// the game from the Nemesis event that offers the quest. A quest started on
// demand has no such event, so the list is filled here, and the byte at
// +1171 off keeps the game from filling it again.
constexpr uintptr_t kQuestJobsOffset = 0x1C8, kQuestRefillJobsOffset = 1171;
constexpr uint32_t kAllocateRva = 0x3DE238, kJobListInitRva = 0x6204FC;
constexpr uint32_t kAssignJobRva = 0x4FC51C; // (job list, member, job record, henchman, flag): appends
constexpr uint32_t kQuestOfRecordRva = 0x4FA558;     // (record) -> its quest object
constexpr uint32_t kStartQuestRva = 0x19F060C;       // ActivateBypassTrigger(quest)
constexpr uint32_t kDisplayObjectiveRva = 0x7D3B84;  // (quest, objective record, visible)
constexpr uint32_t kFailQuestRva = 0x19F2CE8, kCancelQuestRva = 0x19F10C4; // (quest)
constexpr uint32_t kActiveQuestRva = 0x103508;       // () -> the active quest or 0
constexpr uint32_t kQuestVtableRva = 0x1F9DFE0;
constexpr uint32_t kNameProperty = 0x87B8EE23, kTypeProperty = 0x9E810EAA; // property hashes, names not known

constexpr int kInactive = 0, kActive = 17, kCompleted = 20;
constexpr uint64_t kSettleMs = 300, kStartTimeoutMs = 30000, kStuckMs = 30000;
constexpr uint64_t kLoadWaitMs = 12000; // how long a fighter may wait for its looks to load
constexpr uint64_t kTravelMs = 1500;    // after taking the player to the mission's spot
constexpr float kTravelFrom = 1500.0f;  // centimetres: closer than this, the player is there already
constexpr int kPreActivate = 2;         // up to this state a quest has not started
constexpr int kPlacedPerPass = 2;       // fighters put into the world in one pass
constexpr const char *kDonor = "DEBUGTEST", *kQuestType = "TribeFight";
constexpr const char *kNameKey = "CMF_QUEST_NAME", *kDescKey = "CMF_QUEST_DESC", *kObjectiveKey = "CMF_QUEST_OBJECTIVE";

struct Edit {
  Record *record = nullptr;
  Original original;
};

struct Run {
  enum class Phase { Idle, Travel, Settle, Running } phase = Phase::Idle;
  bool hosted = false; // runs on a quest of the game, not on one of our own
  MissionDef def;
  uintptr_t quest = 0, donor = 0, objective = 0; // objective: the goal of the stage that runs
  std::vector<uintptr_t> objectives;             // every stage's goal record
  std::vector<int> targets;                      // and what it counts to
  size_t stage = 0;
  uint64_t stageSince = 0, endedAt = 0;
  bool survived = false; // the stage's time to live through is over
  std::vector<Edit> edits;
  bool haveSaved = false;
  std::array<uint8_t, 11> saved{};
  int state = -2, outcome = 0, target = 1;
  bool started = false, active = false;
  uint64_t since = 0, stateSince = 0, activeSince = 0;
  bool cancelAsked = false;
  std::string failed; // why we asked the game to fail the quest
  world::Position origin{};
  std::vector<bool> waveDone;
  // One fighter still to place: an enemy entry or a captain, where, and
  // since when it waits.
  struct Job {
    size_t wave;
    uintptr_t enemy, captain;
    world::Position at;
    uint64_t since;
    int tries;
  };
  std::deque<Job> jobs;
  std::vector<int> wanted, placed;  // per wave: fighters queued and standing
  std::vector<uintptr_t> captains;  // captains this mission called, so none is asked twice
  std::vector<uintptr_t> fighters;  // everyone placed, for the clean-up
  uintptr_t chief = 0;              // the captain given to a hosted quest
  std::vector<std::pair<uintptr_t, std::string>> guarded; // who has to live, with their name
} g_run;
std::string g_last = "No mission has run yet.", g_lastKey;
bool g_lastWon = false;

const MissionStage &Stage() { return g_run.def.Stage(g_run.stage); }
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

bool ShowObjective(uintptr_t quest, uintptr_t objective, bool visible) {
  __try {
    Call<uintptr_t>(kDisplayObjectiveRva, quest, objective, static_cast<char>(visible));
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

bool CountOne(uintptr_t quest, uintptr_t objective) {
  __try {
    Call<void>(kIncrementObjectiveRva, quest, objective);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// The running quest's entry for a goal record, or 0.
uintptr_t Goal(uintptr_t objective) {
  uintptr_t begin = 0, end = 0;
  if (!g_run.quest || !Read(g_run.quest + kQuestObjectivesOffset + 8, begin) ||
      !Read(g_run.quest + kQuestObjectivesOffset + 16, end) || end < begin || end - begin > kGoalSize * 64)
    return 0;
  for (uintptr_t entry = begin; entry < end; entry += kGoalSize) {
    uintptr_t record = 0;
    if (Read(entry, record) && record == objective) return entry;
  }
  return 0;
}

std::string GoalKey(size_t stage);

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

std::vector<std::string> g_named; // text keys of the game that carry a chief's name for now

void RestoreEdits() {
  for (auto it = g_run.edits.rbegin(); it != g_run.edits.rend(); ++it) Restore(*it->record, it->original);
  g_run.edits.clear();
  for (const std::string &key : g_named) strings::Unset(key.c_str());
  g_named.clear();
}

// A line of the game with a name put where it leaves room for one (a
// printf, brace, bracket or angle token), else behind it.
std::wstring WithName(std::wstring text, const std::wstring &name) {
  static const std::wregex token(LR"(%[0-9$]*[sS]|\{[^}]*\}|\[[^\]]*\]|<[^>]*>)");
  std::wsmatch found;
  if (std::regex_search(text, found, token)) return text.replace(static_cast<size_t>(found.position(0)), static_cast<size_t>(found.length(0)), name);
  return text + (text.empty() || text.back() == L' ' ? L"" : L" ") + name;
}

// The goals of a hosted quest that come after the first name its captain
// ("Defeat ..."). The game takes that name from the Nemesis event the quest
// does not have here, so those lines get the chief's name from us.
void NameChief() {
  const std::wstring name = strings::Stock(world::CaptainNameId(g_run.chief));
  const Values objectives = Get(*reinterpret_cast<const Record *>(g_run.donor), NameHash("Objectives"));
  for (int i = 1; i < objectives.count; ++i) {
    // The goals of the mission's own later stages are in that list too.
    if (std::find(g_run.objectives.begin(), g_run.objectives.end(), objectives[i]) != g_run.objectives.end()) continue;
    const std::vector<const char *> keys = Texts(*reinterpret_cast<const Record *>(objectives[i]), kNameProperty);
    if (keys.empty()) continue;
    const std::wstring line = strings::Stock(NameHash(keys[0]));
    Log("goal %d of the quest reads \"%s\"; its captain is %s", i + 1, Narrow(line).c_str(),
        name.empty() ? "unknown" : Narrow(name).c_str());
    if (name.empty() || line.empty()) continue;
    strings::Set(keys[0], WithName(line, name));
    g_named.emplace_back(keys[0]);
  }
}

bool SetText(Record &r, uint32_t property, const char *key) {
  return Set(r, property, reinterpret_cast<uint64_t>(KeepText(key)), kAllocate);
}

// Gives the two records the mission's texts, rule, count and rewards. Empty
// when done, else what is wrong. A hosted mission keeps what its file does
// not set: the game's quest stays what it is.
std::string Rewrite() {
  const MissionDef &def = g_run.def;
  const bool own = !g_run.hosted;
  const uintptr_t type = db::Record("Quest/Types", kQuestType);
  if (own && !type) return "the game has no quest type TribeFight";
  std::vector<uint64_t> items;
  for (const std::string &name : def.rewardItems) {
    const uintptr_t item = db::Record("Inventory/Items", name.c_str());
    if (!item) return "the game has no item " + name;
    items.push_back(item);
  }
  strings::Set(kNameKey, Widen(def.name));
  strings::Set(kDescKey, Widen(def.desc.empty() ? def.objective : def.desc));
  Record *donor = Own(g_run.donor);
  if (donor == nullptr) return "the quest's records are not as expected";
  bool ok = true;
  for (size_t i = 0; i < def.Stages(); ++i) {
    const MissionStage &stage = def.Stage(i);
    // On a host the first stage is the game's own goal and keeps what the
    // file does not set. A later stage's goal is ours there too.
    const bool ours = own || i > 0;
    // A time to live through is counted by us, not by a rule of the game.
    const bool setRule = ours || stage.ownRule || stage.survive > 0;
    const uintptr_t rule = stage.survive > 0 ? 0 : db::Record("Quest/AutoObjectives", stage.rule.c_str());
    if (setRule && stage.survive == 0 && !rule) return "the game has no counting rule " + stage.rule;
    Record *objective = Own(g_run.objectives[i]);
    if (objective == nullptr) return "the quest's records are not as expected";
    const std::string key = GoalKey(i);
    strings::Set(key.c_str(), Widen(stage.objective));
    ok = SetText(*objective, kNameProperty, key.c_str()) && ok;
    // The game's goals pick their line from a list by who is to be killed
    // ("Kill 30 hunters"), which would win over the name: ours is the one text.
    if (FindDescriptor(*objective, NameHash("NamePicker")) != nullptr) Clear(*objective, NameHash("NamePicker"), kAllocate);
    if (setRule)
      ok = (rule ? Set(*objective, NameHash("AutoObjective"), rule, kAllocate)
                 : Clear(*objective, NameHash("AutoObjective"), kAllocate)) && ok;
    // A borrowed record may reset or fail by rules of its own.
    for (const char *other : {"AutoObjectiveReset", "AutoObjectiveFail"})
      if (i > 0 && FindDescriptor(*objective, NameHash(other)) != nullptr) Clear(*objective, NameHash(other), kAllocate);
    if (ours || stage.count > 0 || stage.survive > 0)
      ok = Set(*objective, NameHash("CompleteProgress"), static_cast<uint32_t>(g_run.targets[i]), kAllocate) && ok;
    // The game shows every goal from the start and counts on all of them: a
    // later stage starts hidden and does not count until it is shown.
    if (i > 0 && !(SetBool(*objective, NameHash("Visible"), false) &&
                   SetBool(*objective, NameHash("CanChangeProgressWhenNotVisible"), false)))
      Log("stage %zu: its goal may count before its turn", i + 1);
  }
  // The ending screen shows the icon of the quest's marker type; the test
  // quest has none (a pink square). The mission's own icon goes there.
  if (const uintptr_t icon = own ? db::Record("Interface/NavMarkerTypes", def.icon.c_str()) : 0)
    if (FindDescriptor(*donor, NameHash("NavMarkerTypeQuest")) != nullptr)
      ok = Set(*donor, NameHash("NavMarkerTypeQuest"), icon, kAllocate) && ok;
  if (def.Stages() > 1) {
    // Our own quest has the stages' goals and no others. The game's quest
    // keeps its own (the chief's among them) and gets the later stages' on top.
    std::vector<uint64_t> goals;
    if (const Values stock = Get(*donor, NameHash("Objectives")); !own) goals.assign(stock.data, stock.data + stock.count);
    goals.insert(goals.end(), g_run.objectives.begin() + (own ? 0 : 1), g_run.objectives.end());
    ok = SetList(*donor, NameHash("Objectives"), goals.data(), static_cast<uint16_t>(goals.size()), kAllocate) && ok;
  }
  ok = SetText(*donor, kNameProperty, kNameKey) && ok;
  if (own || !def.desc.empty()) {
    for (const char *property : {"Description", "StartPointDescription", "ShortDescription"})
      if (FindDescriptor(*donor, NameHash(property)) != nullptr) ok = SetText(*donor, NameHash(property), kDescKey) && ok;
    // The game's quests pick their description from a list; ours is the one text.
    for (const char *picker : {"DescriptionPicker", "StartPointDescriptionPicker", "ShortDescriptionPicker"})
      if (FindDescriptor(*donor, NameHash(picker)) != nullptr) Clear(*donor, NameHash(picker), kAllocate);
  }
  if (own) ok = Set(*donor, kTypeProperty, type, kAllocate) && ok;
  // The game's tribe fights, whose type our own quest has, end with this screen.
  if (const uintptr_t screen = own ? db::Record("Presentation/Events", "QuestScreen_Complete_EVT") : 0)
    if (FindDescriptor(*donor, NameHash("PresentationOnComplete")) != nullptr)
      ok = Set(*donor, NameHash("PresentationOnComplete"), screen, kAllocate) && ok;
  if (!items.empty())
    ok = SetList(*donor, NameHash("ItemRewards"), items.data(), static_cast<uint16_t>(items.size()), kAllocate) && ok;
  return ok ? std::string() : "a property of the quest's records could not be set";
}

bool PlaceOf(uintptr_t quest, world::Position &at) {
  uintptr_t trigger = 0;
  if (!IsQuestObject(quest)) return false;
  Read(quest + kQuestTriggerOffset, trigger);
  if (!(trigger && Read(trigger + kObjectPositionOffset, at)) && !Read(quest + kObjectPositionOffset, at)) return false;
  return at[0] != 0.0f || at[1] != 0.0f || at[2] != 0.0f;
}

// The quest a `host` line means in the loaded region: the named one when it
// has a place here, else one of the same kind (quest type) that has, picked
// at random and kept until the region changes. 0 when there is none.
uintptr_t HostRecord(const std::string &name) {
  static uintptr_t pickedIn = 0, pickedFor = 0, picked = 0;
  const uintptr_t named = db::Record("Quest/Quests", name.c_str());
  world::Position at{};
  if (!named) return 0;
  if (PlaceOf(QuestOf(named), at)) return named;
  const uintptr_t region = world::RegionRecord();
  if (picked && pickedIn == region && pickedFor == named && PlaceOf(QuestOf(picked), at) &&
      QuestState(QuestOf(picked)) <= kPreActivate)
    return picked;
  const uint64_t kind = Get(*reinterpret_cast<const Record *>(named), kTypeProperty).First();
  const uintptr_t manager = db::QuestManager();
  uintptr_t entries = 0;
  uint32_t count = 0;
  std::vector<uintptr_t> same;
  if (!manager || !Read(manager + kTableOffset, entries) || !Read(manager + kTableOffset + 8, count) || count > 100000)
    return 0;
  for (uint32_t i = 0; i < count; ++i) {
    uintptr_t record = 0, quest = 0;
    if (Read(entries + kEntrySize * i, record) && record && Read(entries + kEntrySize * i + kEntryQuestOffset, quest) &&
        PlaceOf(quest, at) && QuestState(quest) <= kPreActivate &&
        Get(*reinterpret_cast<const Record *>(record), kTypeProperty).First() == kind)
      same.push_back(record);
  }
  if (same.empty()) return 0;
  picked = same[GetTickCount64() % same.size()];
  pickedIn = region;
  pickedFor = named;
  Log("%s is not in this region: %s stands in for it", name.c_str(), db::RecordName(picked).c_str());
  return picked;
}

// The jobs a quest of the game has for captains: the list of its simple job
// setup, else the job that is named like its job setup (the outposts' chief).
std::vector<uintptr_t> JobsOf(const Record &quest) {
  std::vector<uintptr_t> jobs;
  if (const uint64_t simple = Get(quest, NameHash("JobSetupSimple")).First()) {
    const Values list = Get(*reinterpret_cast<const Record *>(simple), NameHash("JobsToFill"));
    jobs.assign(list.data, list.data + list.count);
  } else if (const uint64_t setup = Get(quest, NameHash("JobSetup")).First()) {
    if (const uintptr_t job = db::Record("Quest/Jobs/Definition", db::RecordName(setup).c_str())) jobs.push_back(job);
  }
  return jobs;
}

bool AssignJobs(uintptr_t quest, const uintptr_t *jobs, const uintptr_t *members, size_t count) {
  uintptr_t list = 0, first = 0, second = 0;
  if (!Rva(kAllocateRva) || !Rva(kJobListInitRva) || !Rva(kAssignJobRva) || !Read(quest + kQuestJobsOffset, list)) return false;
  __try {
    if (!list) {
      list = Call<uintptr_t>(kAllocateRva, size_t{96});
      if (!list) return false;
      Call<uintptr_t>(kJobListInitRva, list);
      if (!Write(quest + kQuestJobsOffset, list)) return false;
    } else if (!Read(list, first) || !Write(list + 8, first) || !Read(list + 24, second) || !Write(list + 32, second)) {
      return false; // an old list is emptied: both of its vectors end where they begin
    }
    for (size_t i = 0; i < count; ++i) Call<char>(kAssignJobRva, list, members[i], jobs[i], char{0}, char{0});
    return Write(quest + kQuestRefillJobsOffset, uint8_t{0});
  } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

std::string GoalKey(size_t stage) {
  return stage == 0 ? std::string(kObjectiveKey) : kObjectiveKey + ("_" + std::to_string(stage + 1));
}

// How far the stage's goal has counted. A quest whose goal is not the record
// we know (the game gave it another version of itself) answers with its first.
int Progress() {
  uintptr_t goal = Goal(g_run.objective);
  uint8_t progress = 0;
  if (!goal && g_run.quest) Read(g_run.quest + kQuestObjectivesOffset + 8, goal);
  return goal && Read(goal + kGoalProgressOffset, progress) ? progress : 0;
}

// The quest read what its goals count to when it was made, which for a
// hosted mission was before the file's count went into the record.
void FixGoals() {
  for (size_t i = 0; i < g_run.objectives.size(); ++i) {
    const uintptr_t goal = Goal(g_run.objectives[i]);
    uint8_t max = 0;
    if (!goal || !Read(goal + kGoalMaxOffset, max)) {
      Log("goal %zu of the mission is not among the quest's goals%s", i + 1,
          g_run.hosted && i > 0 ? ": the game's mission did not take the stages, only the first one runs" : "");
    } else if (max != g_run.targets[i]) {
      Log("goal %zu counted to %d, set to %d: %s", i + 1, max, g_run.targets[i],
          Write(goal + kGoalMaxOffset, static_cast<uint8_t>(g_run.targets[i])) ? "done" : "FAULT");
    }
  }
}

// Every goal of the quest as the game holds it, for the log.
void LogGoals(const char *when) {
  std::string line;
  for (size_t i = 0; i < g_run.objectives.size(); ++i) {
    std::array<uint8_t, 6> state{}; // from +28: progress, ?, counts to, shown, failed, required
    const uintptr_t goal = Goal(g_run.objectives[i]);
    if (!goal || !Read(goal + kGoalProgressOffset, state)) continue;
    line += " [" + std::to_string(i + 1) + ": " + std::to_string(state[0]) + "/" + std::to_string(state[2]) +
            (state[3] ? " shown" : " hidden") + (state[4] ? " failed" : "") + (state[5] ? "" : " optional") + "]";
  }
  Log("goals %s:%s", when, line.c_str());
}

using mission_file::IsCaptain;

// Whether a captain is one a wave asks for by name or level.
bool Wanted(const MissionWave &wave, uintptr_t captain) {
  const int level = world::CaptainLevel(captain);
  if (wave.minLevel && (level < wave.minLevel || (wave.maxLevel && level > wave.maxLevel))) return false;
  if (wave.who.empty()) return true;
  std::wstring name = strings::Stock(world::CaptainNameId(captain)), who = Widen(wave.who);
  for (wchar_t &c : name) c = static_cast<wchar_t>(std::towlower(c));
  for (wchar_t &c : who) c = c == L'_' ? L' ' : static_cast<wchar_t>(std::towlower(c));
  return name.find(who) != std::wstring::npos;
}

// Puts a wave's fighters into the queue: enemies on the ring around the
// player, allies close to him, a wave with a spot of its own there.
void QueueWave(size_t index) {
  const MissionWave &wave = Stage().waves[index];
  world::Position at{};
  if (!world::PlayerPosition(at)) return;
  const bool captain = IsCaptain(wave.enemy);
  const uintptr_t enemy = captain ? 0 : world::Enemy(wave.enemy.c_str());
  std::vector<uintptr_t> free;
  if (captain)
    for (const uintptr_t member : world::Captains(wave.ally))
      if (std::find(g_run.captains.begin(), g_run.captains.end(), member) == g_run.captains.end() && Wanted(wave, member))
        free.push_back(member);
  float radius = static_cast<float>(g_run.def.radius) * (wave.ally ? 0.4f : 1.0f);
  if (wave.hasAt) {
    const float dx = wave.at[0] - at[0], dz = wave.at[2] - at[2];
    if (dx * dx + dz * dz <= kSpotReach * kSpotReach) {
      at = wave.at;
      radius = wave.count > 1 ? kSpotRing : 0.0f;
    } else {
      Log("wave %zu: its spot is %.0f m away, so it comes to where you are", index + 1, std::sqrt(dx * dx + dz * dz) / 100.0f);
    }
  }
  int queued = 0;
  for (int i = 0; i < wave.count && (captain ? static_cast<size_t>(i) < free.size() : enemy != 0); ++i) {
    // Waves start at different points of the ring so they do not stack.
    const float angle = 6.2831853f * (static_cast<float>(i) + 0.5f) / static_cast<float>(wave.count) +
                        1.0471976f * static_cast<float>(index);
    const world::Position spot{at[0] + std::cos(angle) * radius, at[1], at[2] + std::sin(angle) * radius};
    g_run.jobs.push_back({index, enemy, captain ? free[static_cast<size_t>(i)] : 0, spot, 0, 0});
    if (captain) {
      g_run.captains.push_back(free[static_cast<size_t>(i)]);
      Log("wave %zu: calling %s, level %d", index + 1,
          Narrow(strings::Stock(world::CaptainNameId(free[static_cast<size_t>(i)]))).c_str(),
          world::CaptainLevel(free[static_cast<size_t>(i)]));
    }
    ++queued;
  }
  g_run.wanted[index] = queued;
  if (queued < wave.count)
    Log("wave %zu: %d of %d %s%s to call", index + 1, queued, wave.count, wave.ally ? "allied " : "",
        captain ? "captains are free in this region" : wave.enemy.c_str());
}

// Places queued fighters, a few a pass. One whose looks are not loaded yet
// waits; the others go ahead.
void PlaceQueued(uint64_t now) {
  int budget = kPlacedPerPass;
  for (auto job = g_run.jobs.begin(); job != g_run.jobs.end() && budget > 0;) {
    if (!job->since) job->since = now;
    const bool waited = now - job->since >= kLoadWaitMs;
    uintptr_t npc = 0;
    bool done = true;
    if (job->captain)
      done = world::SpawnCaptain(job->captain, job->at, npc) >= 0 || waited;
    else if (world::EnemyLoaded(job->enemy) || waited) {
      npc = world::Spawn(job->enemy, job->at);
      // The game turns a spot down that is inside a wall or over a drop:
      // twice more, each time closer to the player.
      world::Position player{};
      if (!npc && job->tries < 2 && world::PlayerPosition(player)) {
        ++job->tries;
        job->at = {player[0] + (job->at[0] - player[0]) * 0.6f, player[1], player[2] + (job->at[2] - player[2]) * 0.6f};
        done = false;
      }
    } else
      done = false;
    if (!done) {
      ++job;
      continue;
    }
    --budget;
    const size_t wave = job->wave;
    if (npc) {
      g_run.fighters.push_back(npc);
      ++g_run.placed[wave];
      if (Stage().waves[wave].protect) {
        std::string name = Stage().waves[wave].enemy;
        std::replace(name.begin(), name.end(), '_', ' ');
        g_run.guarded.emplace_back(npc, name);
      }
    }
    job = g_run.jobs.erase(job);
    if (std::none_of(g_run.jobs.begin(), g_run.jobs.end(), [&](const Run::Job &other) { return other.wave == wave; }))
      Log("wave %zu: %d of %d %s%s placed", wave + 1, g_run.placed[wave], g_run.wanted[wave],
          Stage().waves[wave].ally ? "allied " : "", Stage().waves[wave].enemy.c_str());
  }
}

void Finish(const char *why) {
  // A failed quest goes from PostActive straight to Cleanup, like one the
  // game ends when the player dies; only a completed one shows its state.
  const std::string result = g_run.outcome == kCompleted ? "Mission complete."
                             : !g_run.failed.empty()   ? "Mission failed: " + g_run.failed + "."
                                                       : "Mission ended early.";
  Log("mission %s over: %s (%s)", g_run.def.file.c_str(), result.c_str(), why);
  g_lastWon = g_run.outcome == kCompleted;
  g_lastKey = g_run.def.Key();
  if (g_lastWon && g_run.def.mirian > 0)
    Log("reward: %d Mirian %s", g_run.def.mirian, world::AddMirian(g_run.def.mirian) ? "paid" : "NOT paid");
  if (const uint64_t took = (g_run.endedAt - g_run.activeSince) / 1000; g_lastWon && g_run.def.bonusTime > 0) {
    if (took <= static_cast<uint64_t>(g_run.def.bonusTime))
      Log("bonus: done in %llu s, %d Mirian %s", took, g_run.def.bonusMirian,
          world::AddMirian(g_run.def.bonusMirian) ? "paid" : "NOT paid");
    else
      Log("no bonus: it took %llu s, the bonus was for %d s", took, g_run.def.bonusTime);
  }
  int sent = 0;
  for (const uintptr_t npc : g_run.fighters)
    if (world::Alive(npc)) sent += world::Despawn(npc);
  if (sent) Log("%d fighters left standing leave once out of sight", sent);
  // The record's counters go back to what they were, so later saves hold no
  // trace of the mission.
  if (const uintptr_t entry = g_run.haveSaved ? EntryOf(g_run.donor) : 0) Write(entry + kEntrySavedOffset, g_run.saved);
  // A quest object left bound to an available record would be started again
  // by the game's own quest evaluation.
  if (!g_run.hosted && IsQuestObject(g_run.quest)) {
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
  for (size_t i = 0; i < def.Stages(); ++i) {
    const MissionStage &stage = def.Stage(i);
    for (const MissionWave &wave : stage.waves)
      if (!IsCaptain(wave.enemy) && !world::Enemy(wave.enemy.c_str()))
        def.errors.push_back("the game has no enemy called " + wave.enemy);
    if (!db::Record("Quest/AutoObjectives", stage.rule.c_str()))
      def.errors.push_back("the game has no rule called " + stage.rule);
    if (i > 0 && !db::Record("Quest/Objectives", kStageGoals[i - 1]))
      def.errors.push_back("this build of the game has no goal record for stage " + std::to_string(i + 1));
  }
  for (const std::string &item : def.rewardItems)
    if (!db::Record("Inventory/Items", item.c_str())) def.errors.push_back("the game has no item called " + item);
  if (!(def.region.empty() && def.placeQuest.empty() && def.hostQuest.empty()) &&
      !db::Record("Interface/NavMarkerTypes", def.icon.c_str()))
    def.errors.push_back("the game has no marker icon called " + def.icon);
  for (const std::string *quest : {&def.placeQuest, &def.hostQuest})
    if (!quest->empty() && !db::Record("Quest/Quests", quest->c_str()))
      def.errors.push_back("the game has no quest called " + *quest);
}

namespace {
// The mission's own spot in this region, when it has one.
bool SpotOf(const MissionDef &def, world::Position &at) {
  if (!def.hostQuest.empty()) return PlaceOf(QuestOf(HostRecord(def.hostQuest)), at);
  if (!def.placeQuest.empty()) return Place(def.placeQuest, false, at);
  at = def.place;
  return !def.region.empty() && _stricmp(def.region.c_str(), world::Region().c_str()) == 0;
}

// Everything from the quest's records to its start, with the player in
// place. Empty when the mission is under way, else why it is not.
std::string Begin() {
  const MissionDef &def = g_run.def;
  g_run.donor = g_run.hosted ? HostRecord(def.hostQuest) : db::Record("Quest/Quests", kDonor);
  if (!g_run.donor)
    return g_run.hosted ? "this region has no mission like " + def.hostQuest + " to run on" : "the game's test quest record is missing";
  if (g_run.hosted) {
    g_run.quest = QuestOf(g_run.donor);
    if (!IsQuestObject(g_run.quest)) return def.hostQuest + " has no place in this region";
    if (QuestState(g_run.quest) > kPreActivate) return db::RecordName(g_run.donor) + " is running already";
    // The quest's own captains (an outpost's chief): the region's strongest who are free.
    const std::vector<uintptr_t> jobs = JobsOf(*reinterpret_cast<const Record *>(g_run.donor));
    std::vector<uintptr_t> chiefs = world::Captains(false);
    if (chiefs.size() > jobs.size()) chiefs.resize(jobs.size());
    if (!jobs.empty()) {
      const bool assigned = !chiefs.empty() && AssignJobs(g_run.quest, jobs.data(), chiefs.data(), chiefs.size());
      Log("%s has %zu place(s) for captains: %zu of the region's given to it%s", db::RecordName(g_run.donor).c_str(),
          jobs.size(), assigned ? chiefs.size() : size_t{0}, assigned ? "" : " (it may not be possible to finish)");
      if (assigned) {
        g_run.captains = chiefs;
        g_run.chief = chiefs.front();
      }
    }
  } else if (QuestOf(g_run.donor)) {
    return "the game's test quest is in use";
  }
  g_run.objective =
      static_cast<uintptr_t>(Get(*reinterpret_cast<const Record *>(g_run.donor), NameHash("Objectives")).First());
  if (!g_run.objective || !strings::EnsureHook()) return "the quest has no objective, or the string table was not found";
  g_run.objectives = {g_run.objective};
  for (size_t i = 1; i < def.Stages(); ++i) {
    g_run.objectives.push_back(db::Record("Quest/Objectives", kStageGoals[i - 1]));
    if (!g_run.objectives.back()) return "the game has no goal record for stage " + std::to_string(i + 1);
  }
  for (size_t i = 0; i < def.Stages(); ++i) {
    const MissionStage &stage = def.Stage(i);
    // A hosted mission without a count keeps the game's own.
    const uint64_t stock = Get(*reinterpret_cast<const Record *>(g_run.objectives[i]), NameHash("CompleteProgress")).First();
    const int target =
        g_run.hosted && i == 0 && stage.count == 0 && stage.survive == 0 ? static_cast<int>(stock) : stage.Target();
    g_run.targets.push_back(std::clamp(target, 1, 255));
  }
  g_run.target = g_run.targets[0];
  if (std::string wrong = Rewrite(); !wrong.empty()) return wrong;
  if (g_run.chief) NameChief();
  if (const uintptr_t entry = EntryOf(g_run.donor)) g_run.haveSaved = Read(entry + kEntrySavedOffset, g_run.saved);
  world::Position at{};
  world::PlayerPosition(at);
  g_run.origin = at;
  if (!g_run.hosted) {
    const std::string objectName = "CMF_Quest_" + std::to_string(++g_made);
    // The object reads its QuestRecord property and binds itself to that record.
    g_run.quest = world::CreateObject("Quest", "QuestRecord", kDonor, at, objectName.c_str());
    if (!IsQuestObject(g_run.quest)) return "the engine did not create the quest object";
  }
  Log("mission %s: quest object %p%s%s, count %d, rule %s", def.file.c_str(), reinterpret_cast<void *>(g_run.quest),
      g_run.hosted ? " of the game's " : "", g_run.hosted ? db::RecordName(g_run.donor).c_str() : "", g_run.target,
      g_run.hosted && !def.ownRule ? "the quest's own" : def.rule.c_str());
  g_run.phase = Run::Phase::Settle;
  g_run.since = GetTickCount64();
  return {};
}

// A start that did not get as far as a running quest.
void Abort(const std::string &why) {
  Log("mission %s did not start: %s", g_run.def.file.c_str(), why.c_str());
  RestoreEdits();
  g_last = "The mission did not start: " + why + ".";
  g_run = {};
}
} // namespace

std::string Start(const MissionDef &def, bool travel) {
  if (g_run.phase != Run::Phase::Idle) return "a mission is already running";
  if (!Supported()) return "this build of the game is not supported (an address was not found)";
  if (!def.errors.empty()) return def.errors.front();
  for (size_t i = 0; i < def.Stages(); ++i)
    if (def.Stage(i).survive > 0 && !Rva(kIncrementObjectiveRva))
      return "this build of the game is not supported for 'survive' (an address was not found)";
  if (!db::Ready() || !world::Player()) return "no save is loaded";
  if (ActiveQuest()) return "another quest is active";
  g_run = {};
  g_run.def = def;
  g_run.hosted = !def.hostQuest.empty();
  g_run.waveDone.assign(def.waves.size(), false);
  g_run.wanted.assign(def.waves.size(), 0);
  g_run.placed.assign(def.waves.size(), 0);
  // A mission with a spot happens there: the player is taken to it first.
  world::Position spot{}, at{};
  if ((travel || g_run.hosted) && SpotOf(def, spot) && world::PlayerPosition(at)) {
    const float dx = at[0] - spot[0], dz = at[2] - spot[2];
    if (dx * dx + dz * dz > kTravelFrom * kTravelFrom) {
      Log("mission %s: taking the player to %.0f %.0f %.0f: %s", def.file.c_str(), spot[0], spot[1], spot[2],
          world::Teleport(spot) ? "done" : "the teleport failed");
      g_run.phase = Run::Phase::Travel;
      g_run.since = GetTickCount64();
      return {};
    }
  }
  if (std::string wrong = Begin(); !wrong.empty()) {
    RestoreEdits();
    g_run = {};
    return wrong;
  }
  return {};
}

void Tick() {
  if (g_run.phase == Run::Phase::Idle) return;
  const uint64_t now = GetTickCount64();
  if (g_run.phase == Run::Phase::Travel) {
    // The ground under the player has to be there before anything starts.
    if (now - g_run.since < kTravelMs) return;
    if (std::string wrong = Begin(); !wrong.empty()) Abort(wrong);
    return;
  }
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
    if (state <= kPreActivate && !QuestCall(kStartQuestRva, g_run.quest)) {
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
    if (state != kActive && g_run.active && !g_run.endedAt) g_run.endedAt = now;
    if (state == kActive && !g_run.active) {
      g_run.active = true;
      g_run.activeSince = g_run.stageSince = now;
      FixGoals();
      // Should the quest still have shown a later stage's goal: it goes back into hiding.
      for (size_t i = 1; i < g_run.objectives.size(); ++i) ShowObjective(g_run.quest, g_run.objectives[i], false);
      if (g_run.objectives.size() > 1) LogGoals("at the start");
      // The game's own quest shows its objectives from its script.
      if (!g_run.hosted) Log("objective shown: %s", ShowObjective(g_run.quest, g_run.objective, true) ? "done" : "FAULT");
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
    // Once it was active the rest is the game's own ending, which may wait for
    // the player (the ending screen).
    if (!g_run.hosted && g_run.started && !g_run.active && state != kInactive && now - g_run.stateSince > kStuckMs &&
        !g_run.cancelAsked) {
      g_run.cancelAsked = true;
      Log("state %d has not moved for %llu s: cancelling: %s", state, kStuckMs / 1000,
          QuestCall(kCancelQuestRva, g_run.quest) ? "asked" : "FAULT");
    }
    return;
  }
  // The stage's goal is reached and there is another: that one shows now,
  // with its own waves. The last goal ends the quest by itself.
  uint8_t counted = 0, max = 0;
  if (const uintptr_t goal = Goal(g_run.objective);
      goal && g_run.stage + 1 < g_run.def.Stages() && Read(goal + kGoalProgressOffset, counted) &&
      Read(goal + kGoalMaxOffset, max) && max && counted >= max) {
    const uintptr_t done = g_run.objective;
    ++g_run.stage;
    g_run.objective = g_run.objectives[g_run.stage];
    g_run.target = g_run.targets[g_run.stage];
    g_run.stageSince = now;
    g_run.survived = false;
    g_run.jobs.clear();
    g_run.waveDone.assign(Stage().waves.size(), false);
    g_run.wanted.assign(Stage().waves.size(), 0);
    g_run.placed.assign(Stage().waves.size(), 0);
    const bool shown = ShowObjective(g_run.quest, g_run.objective, true);
    // The game's own goal is left to the game's mission, which shows and hides its goals itself.
    if (!(g_run.hosted && done == g_run.objectives[0])) ShowObjective(g_run.quest, done, false);
    Log("stage %zu of %zu: \"%s\", counts to %d: %s", g_run.stage + 1, g_run.def.Stages(), Stage().objective.c_str(),
        g_run.target, shown ? "shown" : "FAULT");
    LogGoals("now");
  }
  const int progress = Progress();
  const std::vector<MissionWave> &waves = Stage().waves;
  for (size_t i = 0; i < waves.size(); ++i)
    if (!g_run.waveDone[i] && !waves[i].reinforce && progress >= waves[i].after) {
      g_run.waveDone[i] = true;
      QueueWave(i);
    }
  PlaceQueued(now);
  if (Stage().survive > 0 && !g_run.survived && now - g_run.stageSince >= static_cast<uint64_t>(Stage().survive) * 1000) {
    g_run.survived = true;
    Log("%d s lived through: the goal is counted: %s", Stage().survive,
        CountOne(g_run.quest, g_run.objective) ? "done" : "FAULT");
  }
  for (const auto &[npc, name] : g_run.guarded)
    if (g_run.failed.empty() && !world::Alive(npc)) {
      g_run.failed = name + " did not live";
      Log("%s: failing the quest: %s", g_run.failed.c_str(), QuestCall(kFailQuestRva, g_run.quest) ? "asked" : "FAULT");
    }
  const MissionDef &def = g_run.def;
  world::Position at{};
  const bool timeUp = def.timeLimit > 0 && now - g_run.activeSince > static_cast<uint64_t>(def.timeLimit) * 1000;
  bool left = false;
  if (def.leaveDistance > 0 && world::PlayerPosition(at)) {
    const float dx = at[0] - g_run.origin[0], dz = at[2] - g_run.origin[2];
    left = dx * dx + dz * dz > static_cast<float>(def.leaveDistance) * static_cast<float>(def.leaveDistance);
  }
  if ((timeUp || left) && g_run.failed.empty()) {
    g_run.failed = timeUp ? "time ran out" : "you left the area";
    Log("%s: failing the quest: %s", g_run.failed.c_str(), QuestCall(kFailQuestRva, g_run.quest) ? "asked" : "FAULT");
  }
}

bool Running() { return g_run.phase != Run::Phase::Idle; }

void Fail() {
  if (g_run.phase != Run::Phase::Running || g_run.state != kActive || !g_run.failed.empty()) return;
  g_run.failed = "abandoned";
  Log("abandon asked: %s", QuestCall(kFailQuestRva, g_run.quest) ? "done" : "FAULT");
}

namespace {
int ReinforcementsLeft() {
  int left = 0;
  for (size_t i = 0; i < Stage().waves.size() && i < g_run.waveDone.size(); ++i)
    left += Stage().waves[i].reinforce && !g_run.waveDone[i];
  // Before a mission is under way: what its first stage holds.
  if (g_run.waveDone.empty())
    for (const MissionWave &wave : Stage().waves) left += wave.reinforce;
  return left;
}
} // namespace

std::string Reinforce() {
  if (g_run.phase != Run::Phase::Running || g_run.state != kActive) return "no mission is under way";
  const std::vector<MissionWave> &waves = Stage().waves;
  for (size_t i = 0; i < waves.size(); ++i)
    if (waves[i].reinforce && !g_run.waveDone[i]) {
      g_run.waveDone[i] = true;
      QueueWave(i);
      return std::to_string(g_run.wanted[i]) + " " + waves[i].enemy + " on the way (wave " + std::to_string(i + 1) + "), " +
             std::to_string(ReinforcementsLeft()) + " more group(s) to call";
    }
  return "this mission has no reinforcements left";
}

Status Current() {
  Status status;
  status.running = Running();
  status.reinforcements = ReinforcementsLeft();
  status.state = g_run.state;
  status.progress = status.running ? Progress() : 0;
  status.target = g_run.target;
  status.name = g_run.def.file;
  status.last = g_last;
  status.lastWon = g_lastWon;
  status.lastKey = g_lastKey;
  return status;
}

bool Place(const std::string &quest, bool host, world::Position &at) {
  if (!Rva(kQuestOfRecordRva) || !Rva(kQuestVtableRva)) return false;
  const uintptr_t record = host ? HostRecord(quest) : db::Record("Quest/Quests", quest.c_str());
  return record && PlaceOf(QuestOf(record), at);
}

std::vector<std::string> Hosts(bool all) {
  std::vector<std::string> hosts;
  const uintptr_t manager = db::QuestManager();
  const uintptr_t outposts = db::Record("Quest/Types", "SpawnCondition");
  uintptr_t entries = 0;
  uint32_t count = 0;
  if (!manager || !Rva(kQuestVtableRva) || !Read(manager + kTableOffset, entries) || !Read(manager + kTableOffset + 8, count) ||
      count > 100000)
    return hosts;
  for (uint32_t i = 0; i < count; ++i) {
    uintptr_t record = 0, quest = 0;
    world::Position at{};
    if (Read(entries + kEntrySize * i, record) && record && Read(entries + kEntrySize * i + kEntryQuestOffset, quest) &&
        PlaceOf(quest, at) && (all || Get(*reinterpret_cast<const Record *>(record), kTypeProperty).First() == outposts))
      hosts.push_back(db::RecordName(record));
  }
  std::sort(hosts.begin(), hosts.end());
  return hosts;
}

std::vector<std::pair<std::string, world::Position>> Places() {
  std::vector<std::pair<std::string, world::Position>> places;
  const uintptr_t manager = db::QuestManager();
  uintptr_t entries = 0;
  uint32_t count = 0;
  if (!manager || !Rva(kQuestVtableRva) || !Read(manager + kTableOffset, entries) || !Read(manager + kTableOffset + 8, count) ||
      count > 100000)
    return places;
  for (uint32_t i = 0; i < count; ++i) {
    uintptr_t record = 0, quest = 0;
    world::Position at{};
    if (Read(entries + kEntrySize * i, record) && Read(entries + kEntrySize * i + kEntryQuestOffset, quest) && quest &&
        PlaceOf(quest, at))
      places.emplace_back(db::RecordName(record), at);
  }
  return places;
}

} // namespace cmf::mission
