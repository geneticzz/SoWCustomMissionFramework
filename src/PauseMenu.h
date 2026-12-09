#pragma once
// An entry of our own in the game's pause menu that opens a screen of tabs
// with one button per item, built from copies of the game's own menu records
// (the way the Options screen is built). Game thread only.
#include <string>
#include <vector>

namespace cmf::menu {

struct Item {
  std::wstring label; // the button's text
  std::wstring help;  // the text of the help pane while the button is highlighted
};

struct Tab {
  std::wstring title;
  std::vector<Item> items; // a tab without items is left out
};

// Builds (or rebuilds) the screen and makes sure the pause menu has the
// entry. False when a game record the screen is copied from is missing; the
// log says which. While a menu is up (Depth() > 0) pass `textsOnly`: the
// screen is then only given new texts, and nothing happens (false) when the
// tabs or their numbers of items are not the ones it was built with.
bool Publish(const std::wstring &entryLabel, const std::wstring &screenTitle, const std::vector<Tab> &tabs,
             bool textsOnly = false);
// The item whose button was pressed since the last call, counted through
// all tabs in order, or -1.
int ConsumeClicked();
// How many menu layers are up (0: the player is in the world).
int Depth();
// Closes the top layer; the last one closes the menu. One a pass: the menu
// animates between them.
bool PopLayer();

} // namespace cmf::menu
