#pragma once
// Our own texts in the game's string table. The game asks for a text by the
// name hash of its key; a hook on the table's GetString answers for our keys
// and passes every other id on (to the game, or to another mod's hook that
// was there first).
#include <cstdint>
#include <string>
#include <string_view>

namespace cmf::strings {

// Game thread. Puts the hook in, or back when another mod removed it.
// False when the string table was not found.
bool EnsureHook();
// The text the game shows for `key` from now on. Thread safe for readers:
// the old text stays valid.
void Set(const char *key, std::wstring_view text);
// Takes our text for a key away again: the game's own shows.
void Unset(const char *key);
// Game thread. The game's own text for a text id (the name hash of a key,
// or an id the game keeps, such as a captain's name): what the table
// answers without us. Empty before the game first asked the table.
std::wstring Stock(uint32_t id);

} // namespace cmf::strings
