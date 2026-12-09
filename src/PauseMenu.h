#pragma once
// An entry of our own in the game's pause menu that opens a screen with one
// button per item, built from copies of the game's own menu records (the way
// the Options screen is built). Game thread only.
#include <string>
#include <vector>

namespace cmf::menu {

struct Item {
  std::wstring label; // the button's text
  std::wstring help;  // the text of the help pane while the button is highlighted
};

// Builds (or rebuilds) the screen and makes sure the pause menu has the
// entry. Call only while no menu is up (Depth() == 0). False when a game
// record the screen is copied from is missing; the log says which.
bool Publish(const std::wstring &entryLabel, const std::wstring &screenTitle, const std::vector<Item> &items);
// The index of the item whose button was pressed since the last call, or -1.
int ConsumeClicked();
// How many menu layers are up (0: the player is in the world).
int Depth();
// Closes the top layer; the last one closes the menu. One a pass: the menu
// animates between them.
bool PopLayer();

} // namespace cmf::menu
