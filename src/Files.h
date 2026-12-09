#pragma once
// The framework's two small files next to the DLL: the player's settings and
// which missions were finished. Standard library only, so it runs in unit
// tests.
#include "MissionFile.h"

#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace cmf {

// SoWCustomMissionFramework.ini: `key value` lines, `#` comments.
struct Settings {
  int reinforceKey = 0x7A;         // the virtual key that calls reinforcements (F11), 0: none
  bool allHosts = false;           // the Hosts tab lists every kind of the game's missions
  std::vector<std::string> errors; // "line 2: ..."
};

inline Settings ParseSettings(std::string_view text) {
  using namespace mission_file;
  Settings settings;
  int line = 0;
  while (!text.empty()) {
    const size_t end = text.find('\n');
    std::string_view row = text.substr(0, end);
    text.remove_prefix(end == std::string_view::npos ? text.size() : end + 1);
    ++line;
    row = row.substr(0, row.find('#'));
    const std::string key = Lower(TakeWord(row)), value = Lower(Trim(row));
    const std::string where = "line " + std::to_string(line) + ": ";
    if (key.empty()) continue;
    if (key == "reinforce_key") {
      const std::optional<long long> number =
          value.size() > 1 && value[0] == 'f' ? ParseNumber(std::string_view(value).substr(1)) : std::nullopt;
      if (value == "none")
        settings.reinforceKey = 0;
      else if (number && *number >= 1 && *number <= 12)
        settings.reinforceKey = 0x70 + static_cast<int>(*number) - 1;
      else if (value.size() == 1 && ((value[0] >= 'a' && value[0] <= 'z') || (value[0] >= '0' && value[0] <= '9')))
        settings.reinforceKey = value[0] >= 'a' ? value[0] - 'a' + 'A' : value[0];
      else
        settings.errors.push_back(where + "reinforce_key is F1 to F12, a letter, a digit or none, not '" + value + "'");
    } else if (key == "hosts") {
      if (value == "all" || value == "outposts")
        settings.allHosts = value == "all";
      else
        settings.errors.push_back(where + "hosts is outposts or all, not '" + value + "'");
    } else {
      settings.errors.push_back(where + "unknown setting '" + key + "'. The settings are reinforce_key and hosts");
    }
  }
  return settings;
}

// SoWCustomMissionFramework.progress.txt: how often each mission was
// finished, a line `<times> <mission key>` each.
using Progress = std::map<std::string, int>;

inline Progress ParseProgress(std::string_view text) {
  using namespace mission_file;
  Progress progress;
  while (!text.empty()) {
    const size_t end = text.find('\n');
    std::string_view row = text.substr(0, end);
    text.remove_prefix(end == std::string_view::npos ? text.size() : end + 1);
    const std::optional<long long> times = ParseNumber(TakeWord(row));
    if (times && *times > 0 && *times < INT_MAX && !row.empty()) progress[std::string(row)] = static_cast<int>(*times);
  }
  return progress;
}

inline std::string FormatProgress(const Progress &progress) {
  std::string text;
  for (const auto &[key, times] : progress) text += std::to_string(times) + " " + key + "\n";
  return text;
}

} // namespace cmf
