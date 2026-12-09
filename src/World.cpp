#include "World.h"

#include "Game.h"
#include "GameDb.h"
#include "Records.h"

#include <windows.h>

#include <cstring>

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

uintptr_t Enemy(const char *name) { return db::Record("AI/Templates", name); }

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

} // namespace cmf::world
