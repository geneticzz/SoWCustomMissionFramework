#pragma once
// Runs one mission as a quest of the game. Game thread only. See
// docs/internals.md.
#include "MissionFile.h"

#include <string>

namespace cmf::mission {

struct Status {
  bool running = false;
  int state = 0;             // the quest object's state, 17 = Active
  int progress = 0, target = 0;
  std::string name;          // the running mission's file
  std::string last;          // how the last mission ended, in words
};

// Adds an error to `def` for every enemy, rule or reward item the game does
// not have. Needs the game database (db::Ready()).
void Validate(MissionDef &def);
// Starts the mission where the player stands. Empty when it started, else
// why it did not.
std::string Start(const MissionDef &def);
// Every game-thread pass.
void Tick();
bool Running();
// Ends the running mission as failed.
void Fail();
Status Current();

} // namespace cmf::mission
