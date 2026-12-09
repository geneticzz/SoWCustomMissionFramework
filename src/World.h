#pragma once
// The player and the enemies a mission puts into the world. Game thread only.
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace cmf::world {

using Position = std::array<float, 3>; // x, y (up), z in centimetres

// The player's body, or 0 while no save is loaded.
uintptr_t Player();
bool PlayerPosition(Position &position);
// Puts the player somewhere else in the region at once.
bool Teleport(const Position &to);

// An enemy entry by name (a record of AI/Templates), or 0.
uintptr_t Enemy(const char *name);
// Whether the game has what the entry looks like in memory. When not, it is
// asked to load it: ask again a little later. Common orcs always are; beasts
// and special characters often are not.
bool EnemyLoaded(uintptr_t enemy);
// One enemy at a place; the NPC, or 0 when the game refused.
uintptr_t Spawn(uintptr_t enemy, const Position &at);
// The living captains of the region's army who have no body in the world
// now, strongest first: the player's own (followers) or the enemy's. Spies
// and bodyguards are left out.
std::vector<uintptr_t> Captains(bool followers);
// Brings one of them to a place, with his own name, looks and level. 1: he
// stands there (`npc`), 0: the game refused, -1: his looks are still
// loading, ask again.
int SpawnCaptain(uintptr_t captain, const Position &at, uintptr_t &npc);
// The text id of a captain's name, for the game's string table.
uint32_t CaptainNameId(uintptr_t captain);
// A captain's level as the game shows it.
int CaptainLevel(uintptr_t captain);
// False for a dead or removed NPC, and for a bad pointer.
bool Alive(uintptr_t npc);
// Asks the game to take the NPC away once the player does not see it.
bool Despawn(uintptr_t npc);
// Pays the player; false when the player's purse cannot be reached.
bool AddMirian(uint32_t amount);

// The game lets 24 ambient characters live at a time by default. Its limit
// can be 255 at most, and it has 200 slots for them. Sets the limit to 255
// and switches every slot on when the limit is under 200 (so another mod's
// 200 is left alone; the game puts its own value back with every region).
// Returns the limit it found when it changed it, else 0.
int RaiseAiLimit();

// The region the player is in: its record (0 while none is loaded) and that
// record's name.
uintptr_t RegionRecord();
std::string Region();
// A world object made by the engine, of a class by name, with one text
// property the class reads when it is created. 0 when the engine refused.
uintptr_t CreateObject(const char *className, const char *property, const char *value, const Position &at,
                       const char *objectName);
// Takes an object out of the world (its own RemoveFromWorld).
bool RemoveObject(uintptr_t object);

} // namespace cmf::world
