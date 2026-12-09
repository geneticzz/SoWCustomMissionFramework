#pragma once
// Runs one mission as a quest of the game. Game thread only. See
// docs/internals.md.
#include "MissionFile.h"
#include "World.h"

#include <string>
#include <utility>
#include <vector>

namespace cmf::mission {

struct Status {
  bool running = false;
  int state = 0;             // the quest object's state, 17 = Active
  int progress = 0, target = 0;
  std::string name;          // the running mission's file
  std::string last;          // how the last mission ended, in words
  int reinforcements = 0;    // groups the player can still call
  bool lastWon = false;      // the last mission that ended was completed
  std::string lastKey;       // and which it was (MissionDef::Key)
};

// Adds an error to `def` for every enemy, rule or reward item the game does
// not have. Needs the game database (db::Ready()).
void Validate(MissionDef &def);
// Starts the mission: where the player stands, or with `travel` (and always
// for a hosted mission) at the mission's own spot, to which the player is
// taken first. Empty when it is under way, else why it is not.
std::string Start(const MissionDef &def, bool travel);
// Every game-thread pass.
void Tick();
bool Running();
// Ends the running mission as failed.
void Fail();
// Calls the running mission's next `reinforce` group to the player's side.
// Says what came of it.
std::string Reinforce();
Status Current();
// Where one of the game's own quests starts in the loaded region: its
// trigger, else its quest object. False when it has no object here (it
// belongs to another region, or its name is unknown). For a `host` the
// game's quest of the same kind that stands in for it in this region counts.
bool Place(const std::string &quest, bool host, world::Position &at);
// The game's quests a mission can run on where the player is: those with a
// place in the loaded region. Outpost and fort
// missions, or with `all` every kind. Sorted by name.
std::vector<std::string> Hosts(bool all);
// Every quest of the game that has a place in the loaded region.
std::vector<std::pair<std::string, world::Position>> Places();

} // namespace cmf::mission
