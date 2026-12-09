#pragma once
// The player and the enemies a mission puts into the world. Game thread only.
#include <array>
#include <cstdint>
#include <string>

namespace cmf::world {

using Position = std::array<float, 3>; // x, y (up), z in centimetres

// The player's body, or 0 while no save is loaded.
uintptr_t Player();
bool PlayerPosition(Position &position);

// An enemy entry by name (a record of AI/Templates), or 0.
uintptr_t Enemy(const char *name);
// One enemy at a place; the NPC, or 0 when the game refused.
uintptr_t Spawn(uintptr_t enemy, const Position &at);
// False for a dead or removed NPC, and for a bad pointer.
bool Alive(uintptr_t npc);
// Asks the game to take the NPC away once the player does not see it.
bool Despawn(uintptr_t npc);
// Pays the player; false when the player's purse cannot be reached.
bool AddMirian(uint32_t amount);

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
