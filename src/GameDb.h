#pragma once
// The game's database: lists (categories) and their records, by name.
// Game thread, once the quest manager exists (a save is loaded or the main
// menu is up). See docs/internals.md for the layout.
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace cmf::db {

// The quest manager, or 0 while the game is still starting.
uintptr_t QuestManager();
// The database is reachable (the quest manager knows its Quest/Quests list).
bool Ready();
// A list by its full name, such as "Quest/AutoObjectives". 0 when the game
// has none. Found lists are remembered.
uintptr_t List(const char *name);
// A named record of a list, or 0.
uintptr_t Record(const char *list, const char *name);
// A record's name ("" for an unnamed one or a bad pointer).
std::string RecordName(uintptr_t record);
// Every named record of a list, in the game's order.
std::vector<std::pair<std::string, uintptr_t>> Records(const char *list);

} // namespace cmf::db
