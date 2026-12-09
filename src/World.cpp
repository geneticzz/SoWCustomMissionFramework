#include "World.h"

#include "Game.h"
#include "GameDb.h"
#include "Records.h"

#include <windows.h>

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <unordered_map>
#include <utility>

namespace cmf::world {
namespace {
constexpr uint32_t kCharacterRva = 0x26FFA98;        // -> character manager; +0x888 the player
constexpr uintptr_t kPlayerOffset = 0x888, kPositionOffset = 0xAC;
constexpr uint32_t kWorldRva = 0x26FFAB0;             // -> world manager; +0xF58 the spawn context
constexpr uintptr_t kSpawnContextOffset = 0xF58;
constexpr uint32_t kSpawnRequestRva = 0x1036D0;       // (context, tag, transform, template, 1, 1, 0, owner, 0) -> handle
constexpr uint32_t kHandleNpcRva = 0x2749B0;          // (handle, 0) -> the NPC
constexpr uint32_t kDespawnRva = 0x1A8BC08;           // (npc, 0, 0, 0): leaves once out of sight
constexpr uintptr_t kNpcHealthOffset = 0x26A8, kHealthOwnerOffset = 40, kHealthDeadOffset = 1184;
constexpr uint32_t kServerRva = 0x26FF058;           // engine server: virtual +64 CreateObject, +88 GetClass
constexpr uint32_t kCreateParamsInitRva = 0x43DAA0;  // +4 position, +64 class, +360 name, +408 properties, +416 object set
constexpr uintptr_t kObjectSetOffset = 3928;         // world manager -> the object set of run-time objects
constexpr uintptr_t kRemoveFromWorldSlot = 216;      // an object's virtual
constexpr uint32_t kRootRva = 0x26FFAA8;             // -> game root; +0x6C68 faction manager; its +432 the region record
constexpr uintptr_t kFactionManagerOffset = 0x6C68, kRegionOffset = 432;
// What a character looks like comes in bundles the game loads on demand.
constexpr uintptr_t kBundleTrackerOffset = 2152, kRefreshListOffset = 0x8E8; // in the world manager
constexpr uint32_t kResolveModelRva = 0x16680C;      // (spawn template) -> character model
constexpr uint32_t kResolveBundleRva = 0x166680;     // (character model) -> its bundle record, or 0
constexpr uint32_t kBundleLoadedRva = 0x1665B4;      // (tracker, bundle) -> bool
constexpr uint32_t kBundleRequestRva = 0x4B6204;     // (tracker, bundle)
constexpr uint32_t kRefreshListAddRva = 0x1156BDC;   // (list, &bundle): the game keeps a bundle it was asked for
constexpr uint64_t kBundleRetryMs = 250;
// The armies: faction manager +0x80 a table of 16-byte entries (+8 an army
// object), its count behind it; an army's members are a pointer vector at
// +0x18. +440 is the army record of the region the player is in.
constexpr uintptr_t kArmyTableOffset = 0x80, kArmyMembersOffset = 0x18, kRegionArmyOffset = 440;
constexpr uintptr_t kMemberNpcOffset = 72, kMemberArmyOffset = 0x178, kMemberLevelOffset = 0x4B8,
                    kMemberFlagsOffset = 0x508, kMemberModelOffset = 632;
constexpr uint64_t kMemberDead = 1ull << 2, kMemberFollower = 1ull << 27, kMemberSpy = 1ull << 28,
                   kMemberBodyguard = 1ull << 29;
constexpr uint32_t kMemberTemplateRva = 0x115F788;   // (member) -> his spawn template
constexpr uint32_t kSpawnMemberRva = 0x1A927F8;      // (request) -> NPC; binds name, looks and level itself
// The AI spawn manager: +0x180 how many ambient characters may live, +0x190
// how many do. +0x1D0 a pool of 200 slots (first at +0x98, 0x148 bytes each)
// whose byte +0xE8 switches a slot off. The game's own setter (0x5C133C)
// writes the limit and switches on that many slots.
constexpr uint32_t kSpawnManagerRva = 0x26FFBE8;
constexpr uintptr_t kAiLimitOffset = 0x180, kAiSlotPoolOffset = 0x1D0, kAiSlotFirstOffset = 0x98,
                    kAiSlotStride = 0x148, kAiSlotOffOffset = 0xE8;
constexpr int32_t kAiSlots = 200, kAiLimit = 255; // the pool's size; the most the game's own configuration takes
constexpr uintptr_t kEconomyOffset = 9032;            // player -> economy
constexpr uint32_t kCurrencyStatRva = 0x1BCAF30;      // (economy) -> the Mirian stat
constexpr uint32_t kStatRecordRva = 0x36A17C;         // (economy, stat) -> record; +32 the count
constexpr uintptr_t kStatCountOffset = 32;
constexpr uint32_t kCurrencyUiRva = 0x189353C;        // (): redraws the Mirian counter

struct SpawnTransform {
  float x, y, z;
  uint32_t pad;
  uint64_t unk16;
  uint32_t unk24;
};

uintptr_t SpawnGuarded(uintptr_t context, SpawnTransform *transform, uintptr_t enemy) {
  __try {
    const uintptr_t handle = Call<uintptr_t>(kSpawnRequestRva, context, "SpawnReqGrunt", static_cast<void *>(transform),
                                             enemy, 1, 1, uintptr_t{0}, uintptr_t{0}, uintptr_t{0});
    if (!handle) return 0;
    const uintptr_t npc = Call<uintptr_t>(kHandleNpcRva, handle, uintptr_t{0});
    return npc ? npc : handle;
  } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}

uintptr_t WorldManager() {
  uintptr_t manager = 0;
  const uintptr_t global = At(kWorldRva);
  return global && Read(global, manager) ? manager : 0;
}

uintptr_t ModelOf(uintptr_t spawnTemplate) {
  __try {
    return Call<uintptr_t>(kResolveModelRva, spawnTemplate);
  } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}

// The bundle a model still waits for; 0 when it has none or it is loaded.
uintptr_t MissingBundle(uintptr_t world, uintptr_t model) {
  __try {
    const uintptr_t bundle = model ? Call<uintptr_t>(kResolveBundleRva, model) : 0;
    return bundle && !Call<bool>(kBundleLoadedRva, world + kBundleTrackerOffset, bundle) ? bundle : 0;
  } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}

void RequestBundle(uintptr_t world, uintptr_t bundle) {
  __try {
    Call<void>(kBundleRequestRva, world + kBundleTrackerOffset, bundle);
    Call<void>(kRefreshListAddRva, world + kRefreshListOffset, &bundle);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

bool ModelLoaded(uintptr_t world, uintptr_t model) {
  const uintptr_t bundle = MissingBundle(world, model);
  if (!bundle) return true;
  static std::unordered_map<uintptr_t, uint64_t> asked;
  const uint64_t now = GetTickCount64();
  uint64_t &last = asked[bundle];
  if (!last || now - last >= kBundleRetryMs) {
    last = now;
    RequestBundle(world, bundle);
  }
  return false;
}

bool CanLoad() {
  for (const uint32_t address : {kResolveModelRva, kResolveBundleRva, kBundleLoadedRva, kBundleRequestRva, kRefreshListAddRva})
    if (!Rva(address)) return false;
  return true;
}

// What the game's own summon of an army member takes.
struct alignas(16) MemberSpawnRequest {
  uint8_t reserved[56];
  uintptr_t member;
  uint8_t transform[28];
  char tag[64];
  uint32_t padding;
  uintptr_t callback;
  uint32_t callbackId;
  uint8_t flag;
};
static_assert(offsetof(MemberSpawnRequest, member) == 56 && offsetof(MemberSpawnRequest, transform) == 64 &&
              offsetof(MemberSpawnRequest, tag) == 92 && offsetof(MemberSpawnRequest, callback) == 160 &&
              offsetof(MemberSpawnRequest, flag) == 172 && sizeof(MemberSpawnRequest) == 176);

uintptr_t MemberTemplate(uintptr_t member) {
  __try {
    return Call<uintptr_t>(kMemberTemplateRva, member);
  } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}

uintptr_t SpawnMemberGuarded(MemberSpawnRequest *request) {
  __try {
    return Call<uintptr_t>(kSpawnMemberRva, request);
  } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}
} // namespace

uintptr_t Player() {
  uintptr_t manager = 0, player = 0;
  const uintptr_t global = At(kCharacterRva);
  return global && Read(global, manager) && manager && Read(manager + kPlayerOffset, player) ? player : 0;
}

bool PlayerPosition(Position &position) {
  const uintptr_t player = Player();
  return player && Read(player + kPositionOffset, position);
}

bool Teleport(const Position &to) {
  // CCharacter.TeleportToPoint: virtual +0x370 of the character, (x, y, z).
  uintptr_t vtable = 0, teleport = 0;
  const uintptr_t player = Player();
  if (!player || !Read(player, vtable) || !vtable || !Read(vtable + 0x370, teleport) || !teleport) return false;
  __try {
    reinterpret_cast<void(__fastcall *)(uintptr_t, float, float, float)>(teleport)(player, to[0], to[1], to[2]);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

uintptr_t Enemy(const char *name) { return db::Record("AI/Templates", name); }

bool EnemyLoaded(uintptr_t enemy) {
  const uintptr_t world = WorldManager();
  // Where the game cannot be asked, the spawn goes ahead as it did before.
  return !enemy || !world || !CanLoad() || ModelLoaded(world, ModelOf(enemy));
}

uintptr_t Spawn(uintptr_t enemy, const Position &at) {
  uintptr_t manager = 0, context = 0;
  const uintptr_t global = At(kWorldRva);
  if (!enemy || !At(kSpawnRequestRva) || !At(kHandleNpcRva) || !global || !Read(global, manager) || !manager ||
      !Read(manager + kSpawnContextOffset, context) || !context)
    return 0;
  SpawnTransform transform{at[0], at[1], at[2], 0, 1058642330ULL, 1061997773U};
  return SpawnGuarded(context, &transform, enemy);
}

bool Alive(uintptr_t npc) {
  uintptr_t health = 0, owner = 0;
  uint8_t dead = 1;
  return npc && Read(npc + kNpcHealthOffset, health) && health && Read(health + kHealthOwnerOffset, owner) &&
         owner == npc && Read(health + kHealthDeadOffset, dead) && !dead;
}

bool Despawn(uintptr_t npc) {
  if (!At(kDespawnRva)) return false;
  __try {
    Call<int64_t>(kDespawnRva, npc, 0, uintptr_t{0}, uintptr_t{0});
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

bool AddMirian(uint32_t amount) {
  uintptr_t economy = 0;
  const uintptr_t player = Player();
  if (!player || !Read(player + kEconomyOffset, economy) || !economy || !At(kCurrencyStatRva) || !At(kStatRecordRva))
    return false;
  __try {
    const uintptr_t stat = Call<uintptr_t>(kCurrencyStatRva, economy);
    const uintptr_t record = stat ? Call<uintptr_t>(kStatRecordRva, economy, stat) : 0;
    if (!record) return false;
    auto *count = reinterpret_cast<uint32_t *>(record + kStatCountOffset);
    *count = *count > UINT32_MAX - amount ? UINT32_MAX : *count + amount;
    if (At(kCurrencyUiRva)) Call<char>(kCurrencyUiRva);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

uintptr_t RegionRecord() {
  uintptr_t root = 0, factions = 0, region = 0;
  const uintptr_t global = At(kRootRva);
  return global && Read(global, root) && root && Read(root + kFactionManagerOffset, factions) && factions &&
                 Read(factions + kRegionOffset, region)
             ? region
             : 0;
}

std::string Region() { return db::RecordName(RegionRecord()); }

uintptr_t CreateObject(const char *className, const char *property, const char *value, const Position &at,
                       const char *objectName) {
  uintptr_t server = 0, vtable = 0, getClass = 0, create = 0, world = 0, set = 0;
  const uintptr_t serverGlobal = At(kServerRva), worldGlobal = At(kWorldRva);
  if (!At(kCreateParamsInitRva) || !serverGlobal || !Read(serverGlobal, server) || !server || !Read(server, vtable) ||
      !vtable || !Read(vtable + 88, getClass) || !Read(vtable + 64, create) || !getClass || !create || !worldGlobal ||
      !Read(worldGlobal, world) || !world || !Read(world + kObjectSetOffset, set) || !set)
    return 0;
  // The property block of a world object is a record; the object keeps
  // pointing at it, so it is never freed.
  auto *properties = static_cast<rec::Record *>(Keep(sizeof(rec::Record)));
  auto *descriptor = static_cast<uint8_t *>(Keep(16));
  auto *values = static_cast<uint64_t *>(Keep(16));
  const char *text = KeepText(value);
  if (properties == nullptr || descriptor == nullptr || values == nullptr || text == nullptr) return 0;
  const uint32_t hash = rec::NameHash(property);
  const uint16_t count = 1;
  std::memcpy(descriptor, &hash, 4);
  descriptor[10] = 4; // a string
  std::memcpy(descriptor + 12, &count, 2);
  values[0] = reinterpret_cast<uint64_t>(text);
  properties->propertyCount = 1;
  properties->flags = rec::kSortedByFirstHash;
  properties->descriptors = descriptor;
  properties->values = values;
  alignas(16) static uint8_t params[1024];
  std::memset(params, 0, sizeof(params));
  __try {
    Call<uintptr_t>(kCreateParamsInitRva, static_cast<uint8_t *>(params));
    const uintptr_t cls = reinterpret_cast<uintptr_t(__fastcall *)(uintptr_t, const char *)>(getClass)(server, className);
    if (!cls) return 0;
    const size_t nameLength = std::strlen(objectName);
    std::memcpy(params + 4, at.data(), 12);
    std::memcpy(params + 64, &cls, 8);
    std::memcpy(params + 360, objectName, nameLength < 31 ? nameLength : 31);
    std::memcpy(params + 408, &properties, 8);
    std::memcpy(params + 416, &set, 8);
    return reinterpret_cast<uintptr_t(__fastcall *)(uintptr_t, uint8_t *)>(create)(server, params);
  } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}

bool RemoveObject(uintptr_t object) {
  uintptr_t vtable = 0, remove = 0;
  if (!Read(object, vtable) || !vtable || !Read(vtable + kRemoveFromWorldSlot, remove) || !remove) return false;
  __try {
    reinterpret_cast<void(__fastcall *)(uintptr_t)>(remove)(object);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

std::vector<uintptr_t> Captains(bool followers) {
  std::vector<std::pair<uint32_t, uintptr_t>> found;
  std::vector<uintptr_t> armies;
  uintptr_t root = 0, manager = 0, regionArmy = 0, table = 0;
  uint32_t count = 0;
  const uintptr_t global = At(kRootRva);
  if (!global || !Read(global, root) || !root || !Read(root + kFactionManagerOffset, manager) || !manager ||
      !Read(manager + kRegionArmyOffset, regionArmy) || !regionArmy || !Read(manager + kArmyTableOffset, table) ||
      !table || !Read(manager + kArmyTableOffset + 8, count) || count > 1024)
    return {};
  for (uint32_t i = 0; i < count; ++i) {
    uintptr_t army = 0, begin = 0, end = 0;
    if (!Read(table + 16ull * i + 8, army) || !army || std::find(armies.begin(), armies.end(), army) != armies.end())
      continue;
    armies.push_back(army);
    if (!Read(army + kArmyMembersOffset, begin) || !Read(army + kArmyMembersOffset + 8, end) || end < begin ||
        (end - begin) % sizeof(uintptr_t) != 0 || (end - begin) / sizeof(uintptr_t) > 65536)
      continue;
    for (uintptr_t at = begin; at < end; at += sizeof(uintptr_t)) {
      uintptr_t member = 0, army2 = 0, npc = 0;
      uint64_t flags = 0;
      uint32_t level = 0;
      // Seen in a region the player holds: his own captains all have a row
      // and an assignment, the enemy's mostly neither. So neither is asked for.
      if (!Read(at, member) || !member || !Read(member + kMemberArmyOffset, army2) || army2 != regionArmy ||
          !Read(member + kMemberFlagsOffset, flags) || (flags & (kMemberDead | kMemberSpy | kMemberBodyguard)) ||
          ((flags & kMemberFollower) != 0) != followers || !Read(member + kMemberNpcOffset, npc) || npc ||
          !Read(member + kMemberLevelOffset, level))
        continue;
      found.emplace_back(level, member);
    }
  }
  std::stable_sort(found.begin(), found.end(), [](const auto &a, const auto &b) { return a.first > b.first; });
  std::vector<uintptr_t> captains;
  for (const auto &entry : found) captains.push_back(entry.second);
  return captains;
}

int SpawnCaptain(uintptr_t captain, const Position &at, uintptr_t &npc) {
  npc = 0;
  const uintptr_t world = WorldManager();
  uintptr_t live = 0, model = 0;
  if (!world || !CanLoad() || !At(kMemberTemplateRva) || !At(kSpawnMemberRva) ||
      !Read(captain + kMemberNpcOffset, live) || live || !Read(captain + kMemberModelOffset, model))
    return 0;
  const uintptr_t spawnTemplate = MemberTemplate(captain);
  if (!spawnTemplate) return 0;
  // He is made from the template and then given his own model: both must be there.
  const bool templateReady = ModelLoaded(world, ModelOf(spawnTemplate)), ownReady = ModelLoaded(world, model);
  if (!templateReady || !ownReady) return -1;
  MemberSpawnRequest request{};
  const SpawnTransform transform{at[0], at[1], at[2], 0, 1058642330ULL, 1061997773U};
  request.member = captain;
  std::memcpy(request.transform, &transform, sizeof(request.transform));
  std::memcpy(request.tag, "SummonReqFM", sizeof("SummonReqFM"));
  npc = SpawnMemberGuarded(&request);
  return npc && Read(captain + kMemberNpcOffset, live) && live == npc ? 1 : 0;
}

uint32_t CaptainNameId(uintptr_t captain) {
  uint32_t id = 0;
  return captain && Read(captain + 0x170, id) ? id : 0;
}

int CaptainLevel(uintptr_t captain) {
  uint32_t level = 0; // kept from 0
  return captain && Read(captain + kMemberLevelOffset, level) && level < 1000 ? static_cast<int>(level) + 1 : 0;
}

int RaiseAiLimit() {
  uintptr_t manager = 0, pool = 0;
  int32_t limit = 0;
  uint8_t off = 0;
  const uintptr_t global = At(kSpawnManagerRva);
  if (!global || !Read(global, manager) || !manager || !Read(manager + kAiLimitOffset, limit) || limit <= 0 ||
      limit >= kAiSlots || !Read(manager + kAiSlotPoolOffset, pool) || !pool)
    return 0;
  // Every slot must be readable before anything is changed.
  for (int32_t i = 0; i < kAiSlots; ++i)
    if (!Read(pool + kAiSlotFirstOffset + kAiSlotStride * static_cast<uintptr_t>(i) + kAiSlotOffOffset, off)) return 0;
  if (!Write(manager + kAiLimitOffset, kAiLimit)) return 0;
  for (int32_t i = 0; i < kAiSlots; ++i)
    Write(pool + kAiSlotFirstOffset + kAiSlotStride * static_cast<uintptr_t>(i) + kAiSlotOffOffset, uint8_t{0});
  return limit;
}

} // namespace cmf::world
