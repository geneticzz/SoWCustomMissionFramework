#pragma once
// A .mission file: one mission as plain text, one `key value` per line. The
// author's guide is docs/mission-format.md. Standard library only and no game
// calls, so it runs in unit tests.
#include <algorithm>
#include <array>
#include <charconv>
#include <climits>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

namespace cmf {

struct MissionWave {
  std::string enemy; // an entry of the game's AI/Templates list, or `captain`: one of the region's captains
  int count = 1;     // how many
  int after = 0;     // the wave appears once this many kills are counted (0: at the start)
  bool ally = false; // an `ally` or `reinforce` line: fighters on the player's side, not counted
  bool reinforce = false; // a `reinforce` line: they come when the player calls them
};

struct MissionDef {
  std::string file;                              // the file's name, without folder
  std::string name, desc, objective;             // UTF-8 texts shown by the game
  std::string rule = "PlayerKill_AnyKill_Enemy"; // a record of Quest/AutoObjectives: what counts
  int count = 0;                                 // how many to count; 0 means the sum of all wave counts
  std::vector<MissionWave> waves;
  int timeLimit = 0;                    // seconds, 0: none
  int leaveDistance = 0;                // centimetres from the start point, 0: none
  int radius = 600;                     // centimetres: the ring around the player enemies appear on
  int mirian = 0;                       // paid on completion
  std::vector<std::string> rewardItems; // Inventory/Items record names handed out by the quest itself
  std::string region;                   // the region the mission's marker stands in (its record name); empty: no marker
  std::array<float, 3> place{};         // the marker's x, y (up), z in centimetres
  std::string icon = "QuestSide_Blade"; // the marker's look: a record of Interface/NavMarkerTypes
  std::string placeQuest;               // instead of region and place: a quest of the game (Quest/Quests) whose start point is the marker's
  std::string hostQuest;                // a quest of the game the mission runs on: its place, its intro, its own enemies
  bool ownRule = false;                 // the file has a `rule` line
  std::vector<std::string> errors;      // "line 4: ..." messages; empty means the mission is usable

  // count, or the sum of the enemy wave counts when count is 0
  int Target() const {
    if (count > 0) return count;
    int sum = 0;
    for (const MissionWave &wave : waves)
      if (!wave.ally) sum += wave.count;
    return sum;
  }
};

namespace mission_file {

inline constexpr int kMaxCount = 255; // the most a mission counts: the game keeps an objective's progress in one byte
inline constexpr int kMaxCoordinate = 10000000; // centimetres from the region's origin
inline constexpr size_t kMaxWaves = 40; // wave, ally and reinforce lines together
inline constexpr int kMaxWaveCount = 50; // enemies in one wave
inline constexpr size_t kMaxRewardItems = 10;

constexpr bool IsBlank(char c) { return c == ' ' || c == '\t' || c == '\r'; }

constexpr std::string_view Trim(std::string_view text) {
  while (!text.empty() && IsBlank(text.front())) text.remove_prefix(1);
  while (!text.empty() && IsBlank(text.back())) text.remove_suffix(1);
  return text;
}

// Cuts the first word off `rest` and returns it.
constexpr std::string_view TakeWord(std::string_view &rest) {
  rest = Trim(rest);
  size_t end = 0;
  while (end < rest.size() && !IsBlank(rest[end])) ++end;
  const std::string_view word = rest.substr(0, end);
  rest = Trim(rest.substr(end));
  return word;
}

// ASCII only, so the bytes of UTF-8 letters stay as they are.
inline std::string Lower(std::string_view text) {
  std::string out(text);
  for (char &c : out)
    if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
  return out;
}

template <class... Parts> std::string Join(const Parts &...parts) {
  std::string out;
  (out.append(parts), ...);
  return out;
}

// A whole number, or nothing when the text is not one. A number too long to
// hold comes back as the largest or smallest value, so a range check turns it
// down.
inline std::optional<long long> ParseNumber(std::string_view text) {
  long long value = 0;
  const char *const end = text.data() + text.size();
  const auto [stop, ec] = std::from_chars(text.data(), end, value);
  if (ec == std::errc::invalid_argument || stop != end) return std::nullopt;
  if (ec == std::errc::result_out_of_range) return text.front() == '-' ? LLONG_MIN : LLONG_MAX;
  return value;
}

// The number in a wave's count word: `x3`, or a bare `3`.
inline std::optional<long long> WaveCount(std::string_view word) {
  if (word.size() > 1 && (word[0] == 'x' || word[0] == 'X')) word.remove_prefix(1);
  return ParseNumber(word);
}

struct Parser {
  struct Error {
    int line;
    std::string text;
  };
  MissionDef def;
  std::vector<Error> errors;
  std::vector<std::pair<std::string_view, int>> set; // single-value keys, each with the line that set it
  std::vector<int> waveLines;                         // the line of each wave in def.waves
  int line = 0;
  bool anyLine = false, waveBad = false, countBad = false;

  void Fail(std::string text) { errors.push_back({line, std::move(text)}); }

  bool IsSet(std::string_view key) const {
    return std::any_of(set.begin(), set.end(), [&](const auto &entry) { return entry.first == key; });
  }

  // False, with an error, when an earlier line set this key already. `key`
  // must be a literal: it is kept.
  bool Once(std::string_view key) {
    for (const auto &[name, at] : set)
      if (name == key) {
        Fail(Join("'", key, "' is already set on line ", std::to_string(at), ". Remove one of the two lines"));
        return false;
      }
    set.emplace_back(key, line);
    return true;
  }

  // Reads `text` as a whole number from lo to hi. False, with an error,
  // otherwise.
  bool Number(std::string_view what, std::string_view unit, std::string_view text, int lo, int hi, int &out) {
    const std::optional<long long> number = ParseNumber(text);
    if (text.empty()) {
      Fail(Join(what, " has no number after it"));
    } else if (!number) {
      Fail(Join(what, " needs a whole number, not '", text, "'"));
    } else if (*number < lo || *number > hi) {
      Fail(Join(what, " must be from ", std::to_string(lo), " to ", std::to_string(hi), unit, ", not ", text));
    } else {
      out = static_cast<int>(*number);
      return true;
    }
    return false;
  }

  bool NumberKey(std::string_view key, std::string_view unit, std::string_view text, int lo, int hi, int &out) {
    return Once(key) && Number(Join("'", key, "'"), unit, text, lo, hi, out);
  }

  void TextKey(std::string_view key, std::string_view text, std::string &out) {
    if (!Once(key)) return;
    if (text.empty()) {
      Fail(Join("'", key, "' has nothing after it"));
    } else {
      out = text;
    }
  }

  // <name> [x<n>] [after=<k>], for a `wave` and an `ally` line; a
  // `reinforce` line has no after=
  void Wave(std::string_view rest, std::string_view key) {
    const bool ally = key != "wave", call = key == "reinforce";
    const std::string example = Join(". Write it like: ", key, call   ? " Gondorian_Soldier x3"
                                                               : ally ? " Gondorian_Soldier x3 after=2"
                                                                      : " Orc_Infantry x3 after=2");
    const std::string what = ally ? Join("this ", key, " line") : "this wave";
    if (rest.empty()) return Fail(Join("'", key, "' has nothing after it", example));
    if (def.waves.size() >= kMaxWaves)
      return Fail(Join("a mission has at most ", std::to_string(kMaxWaves), " wave, ally and reinforce lines"));
    MissionWave wave;
    wave.ally = ally;
    wave.reinforce = call;
    wave.enemy = TakeWord(rest);
    if (WaveCount(wave.enemy) || Lower(wave.enemy).starts_with("after="))
      return Fail(Join(what, ally ? " has no name" : " has no enemy name", example));
    bool hasCount = false, hasAfter = false;
    while (!rest.empty()) {
      const std::string_view word = TakeWord(rest);
      if (Lower(word).starts_with("after=")) {
        if (call) return Fail("a reinforce line has no 'after=': these fighters come when you call them");
        if (hasAfter) return Fail(Join(what, " has 'after=' twice"));
        hasAfter = true;
        if (!Number("'after='", "", word.substr(6), 0, kMaxCount, wave.after)) return;
      } else if (const std::optional<long long> count = WaveCount(word)) {
        if (hasCount) return Fail(Join(what, " has two counts"));
        hasCount = true;
        if (*count < 1 || *count > kMaxWaveCount)
          return Fail(Join(call ? "a reinforce line" : ally ? "an ally line" : "a wave", " has from 1 to ", std::to_string(kMaxWaveCount),
                           ally ? " fighters, not '" : " enemies, not '", word, "'"));
        wave.count = static_cast<int>(*count);
      } else {
        return Fail(Join("did not understand '", word, "' in ", what, example));
      }
    }
    def.waves.push_back(std::move(wave));
    waveLines.push_back(line);
  }

  // <region> <x> <y> <z>
  void Marker(std::string_view rest) {
    static constexpr std::string_view kWrong =
        "'marker' needs a region and three whole numbers. Write it like: marker desert 12345 -250 67890";
    if (!Once("marker")) return;
    const std::string_view region = TakeWord(rest);
    if (region.empty() || ParseNumber(region)) return Fail(std::string(kWrong));
    std::array<float, 3> place{};
    for (float &axis : place) {
      const std::string_view word = TakeWord(rest);
      int number = 0;
      if (word.empty()) return Fail(std::string(kWrong));
      if (!Number("'marker'", " centimetres", word, -kMaxCoordinate, kMaxCoordinate, number)) return;
      axis = static_cast<float>(number);
    }
    if (!rest.empty()) return Fail(Join("did not understand '", rest, "' after the three numbers of 'marker'"));
    def.region = region;
    def.place = place;
  }

  // One word: the name of a quest of the game.
  void QuestKey(std::string_view key, std::string_view value, std::string &out) {
    if (!Once(key)) return;
    if (value.empty()) return Fail(Join("'", key, "' has nothing after it. Write it like: ", key, " DE_Execution_00"));
    std::string_view rest = value;
    const std::string_view word = TakeWord(rest);
    if (!rest.empty()) return Fail(Join("'", key, "' takes one word, the name of one of the game's quests, not '", value, "'"));
    out = word;
  }

  // mirian <n> | item <name>
  void Reward(std::string_view rest) {
    const std::string_view all = rest;
    const std::string kind = Lower(TakeWord(rest));
    if (kind == "mirian") {
      NumberKey("reward mirian", "", rest, 0, 1000000, def.mirian);
    } else if (kind != "item") {
      Fail(all.empty() ? "'reward' has nothing after it. Write 'reward mirian 500' or 'reward item <name>'"
                       : Join("a reward is 'mirian <amount>' or 'item <name>', not '", all, "'"));
    } else if (rest.empty()) {
      Fail("'reward item' has nothing after it");
    } else if (def.rewardItems.size() >= kMaxRewardItems) {
      Fail(Join("a mission hands out at most ", std::to_string(kMaxRewardItems), " items"));
    } else {
      def.rewardItems.emplace_back(rest);
    }
  }

  void Line(std::string_view row) {
    ++line;
    // '#' opens a comment at the start of the line or after a blank.
    for (size_t i = 0; i < row.size(); ++i)
      if (row[i] == '#' && (i == 0 || IsBlank(row[i - 1]))) {
        row = row.substr(0, i);
        break;
      }
    std::string_view value = row;
    const std::string key = Lower(TakeWord(value));
    if (key.empty()) return;
    anyLine = true;
    if (key == "name") {
      TextKey("name", value, def.name);
    } else if (key == "desc") {
      TextKey("desc", value, def.desc);
    } else if (key == "objective") {
      TextKey("objective", value, def.objective);
    } else if (key == "rule") {
      TextKey("rule", value, def.rule);
      def.ownRule = true;
    } else if (key == "count") {
      countBad = !NumberKey("count", "", value, 0, kMaxCount, def.count) || countBad;
    } else if (key == "time") {
      NumberKey("time", " seconds", value, 0, 3600, def.timeLimit);
    } else if (key == "radius") {
      NumberKey("radius", " centimetres", value, 100, 5000, def.radius);
    } else if (key == "leave") {
      // Under five metres is an author who thought in metres.
      int distance = 0;
      if (!NumberKey("leave", " centimetres", value, 0, 100000, distance)) return;
      if (distance > 0 && distance < 500)
        return Fail(Join("'leave' must be 0 (no limit) or from 500 to 100000 centimetres, not ", value));
      def.leaveDistance = distance;
    } else if (key == "wave" || key == "ally" || key == "reinforce") {
      const size_t before = errors.size();
      Wave(value, key);
      waveBad = waveBad || errors.size() != before;
    } else if (key == "marker") {
      Marker(value);
    } else if (key == "icon") {
      TextKey("icon", value, def.icon);
    } else if (key == "place") {
      QuestKey("place", value, def.placeQuest);
    } else if (key == "host") {
      QuestKey("host", value, def.hostQuest);
    } else if (key == "reward") {
      Reward(value);
    } else {
      Fail(Join("unknown key '", key,
                "'. The keys are name, desc, objective, count, rule, wave, ally, reinforce, time, leave, radius, reward, marker, place, icon, host"));
    }
  }

  // The checks that need the whole file, then the errors in file order.
  void Finish() {
    // A wave line that failed is not in def.waves, so the sums would be wrong.
    if (!waveBad) {
      int above = 0;
      for (size_t i = 0; i < def.waves.size(); ++i) {
        const MissionWave &wave = def.waves[i];
        const std::string after = "after=" + std::to_string(wave.after);
        line = waveLines[i];
        if (wave.after > above && def.hostQuest.empty()) {
          Fail(Join(after, " is too high: the waves above this line only add up to ", std::to_string(above)));
        } else if (def.count > 0 && wave.after >= def.count) {
          Fail(Join(after, " is too high: 'count' ends the mission at ", std::to_string(def.count)));
        }
        if (wave.ally) continue;
        above += wave.count;
        if (def.count == 0 && !countBad && above > kMaxCount && above - wave.count <= kMaxCount)
          Fail(Join("with this wave the mission has ", std::to_string(above), " enemies to defeat, and ",
                    std::to_string(kMaxCount), " is the most it can count. Use fewer, or set 'count'"));
      }
    }
    // One spot a mission: every `marker`, `place` or `host` after the first is one too many.
    std::string_view firstSpot;
    int firstSpotLine = 0;
    for (const auto &[key, at] : set)
      if ((key == "marker" || key == "place" || key == "host") && (!firstSpotLine || at < firstSpotLine)) {
        firstSpot = key;
        firstSpotLine = at;
      }
    for (const auto &[key, at] : set)
      if ((key == "marker" || key == "place" || key == "host") && at != firstSpotLine) {
        line = at;
        Fail(Join("a mission has one spot: there is a '", firstSpot, "' on line ", std::to_string(firstSpotLine),
                  " already. Remove one of the two lines"));
      }
    std::stable_sort(errors.begin(), errors.end(), [](const Error &a, const Error &b) { return a.line < b.line; });
    for (const Error &error : errors) def.errors.push_back(Join("line ", std::to_string(error.line), ": ", error.text));
    if (!anyLine) {
      def.errors.emplace_back("the file is empty. A mission needs at least a 'name', an 'objective' and a 'wave' line");
      return;
    }
    for (const char *key : {"name", "objective"})
      if (!IsSet(key)) def.errors.push_back(Join("there is no '", key, "' line"));
    // A hosted mission may leave the counting to the game's quest.
    if (def.Target() == 0 && def.hostQuest.empty() && !waveBad && !countBad)
      def.errors.emplace_back("nothing to count: add a 'wave' line, or a 'count' line above 0");
  }
};

} // namespace mission_file

// Never throws and never stops at the first mistake: every one is in `errors`.
// Whether an enemy, rule or item exists in the game is not checked here.
inline MissionDef ParseMission(std::string_view text, std::string_view fileName) {
  mission_file::Parser parser;
  parser.def.file = fileName.substr(fileName.find_last_of("/\\") + 1);
  if (text.starts_with("\xEF\xBB\xBF")) text.remove_prefix(3);
  while (!text.empty()) {
    const size_t end = text.find('\n');
    parser.Line(text.substr(0, end));
    text.remove_prefix(end == std::string_view::npos ? text.size() : end + 1);
  }
  parser.Finish();
  return std::move(parser.def);
}

} // namespace cmf
