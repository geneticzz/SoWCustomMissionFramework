// MissionCheck.exe: reads .mission files the way the framework does and says
// what is wrong with them, without the game. Names of the game (enemies,
// rules, items, quests) are not checked: the game does that when it loads
// the file, and writes into SoWCustomMissionFramework.log.
//   MissionCheck.exe my.mission [more.mission ...]
#include "MissionFile.h"

#include <cstdio>
#include <fstream>
#include <sstream>

int main(int argc, char **argv) {
  if (argc < 2) {
    std::printf("usage: MissionCheck.exe <file.mission> [more files]\n");
    return 2;
  }
  int bad = 0;
  for (int i = 1; i < argc; ++i) {
    std::ifstream in(argv[i], std::ios::binary);
    if (!in) {
      std::printf("%s: cannot be read\n", argv[i]);
      ++bad;
      continue;
    }
    std::ostringstream text;
    text << in.rdbuf();
    const cmf::MissionDef def = cmf::ParseMission(text.str(), argv[i]);
    if (def.errors.empty()) {
      std::printf("%s: fine. \"%s\", %zu stage(s)", def.file.c_str(), def.name.c_str(), def.Stages());
      for (size_t stage = 0; stage < def.Stages(); ++stage)
        std::printf("%s%d", stage ? ", " : ", counting to ", def.Stage(stage).Target());
      std::printf("\n");
    } else {
      std::printf("%s: %zu mistake(s)\n", def.file.c_str(), def.errors.size());
      for (const std::string &error : def.errors) std::printf("  %s\n", error.c_str());
      ++bad;
    }
  }
  return bad ? 1 : 0;
}
