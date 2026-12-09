#pragma once
// A call on the game's own thread, many times a second, for everything that
// touches game state.

namespace cmf::thread {

using Callback = void (*)();

// Any thread. False when the game's event runner was not found (yet).
bool Install(Callback callback);
// Any thread, about once a second: puts the redirect back when another mod
// removed it together with its own hook.
void Watch();

} // namespace cmf::thread
