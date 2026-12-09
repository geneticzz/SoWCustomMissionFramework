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
  bool ally = false; // an `ally`, `reinforce` or `protect` line: fighters on the player's side, not counted
  bool reinforce = false; // a `reinforce` line: they come when the player calls them
  bool protect = false;   // a `protect` line: the mission fails when one of them dies
  bool hasAt = false;     // `at=x,y,z`: they appear there, not around the player
  std::array<float, 3> at{};
  std::string who;                // `name=`: the captain whose name holds this text
  int minLevel = 0, maxLevel = 0; // `level=`: the captain's level as the game shows it, 0: any
  int line = 0;                   // the line of the file it stands on
};

// One goal of a mission with what belongs to it. A mission without `stage`
// lines has one.
struct MissionStage {
  std::string objective;                         // UTF-8, shown by the game
  std::string rule = "PlayerKill_AnyKill_Enemy"; // a record of Quest/AutoObjectives: what counts
  bool ownRule = false;                          // the file has a `rule` line for this stage
  int count = 0;                                 // how many to count; 0 means the sum of all wave counts
  int survive = 0;                               // seconds to live through instead of a count, 0: none
  std::vector<MissionWave> waves;

  // What the stage's goal counts to: 1 for a time to live through, else
  // count, or the sum of the enemy wave counts when count is 0.
  int Target() const {
    if (survive > 0) return 1;
    if (count > 0) return count;
    int sum = 0;
    for (const MissionWave &wave : waves)
      if (!wave.ally) sum += wave.count;
    return sum;
  }
};

// The mission, which is also its first stage.
struct MissionDef : MissionStage {
  std::string file;                     // the file's name, without folder
  std::string pack;                     // the folder under Missions it lies in, empty: none
  std::string name, desc, author;       // UTF-8 texts shown by the game
  std::vector<MissionStage> more;       // the stages after the first
  int timeLimit = 0;                    // seconds, 0: none
  int leaveDistance = 0;                // centimetres from the start point, 0: none
  int radius = 600;                     // centimetres: the ring around the player enemies appear on
  int mirian = 0;                       // paid on completion
  std::vector<std::string> rewardItems; // Inventory/Items record names handed out by the quest itself
  int bonusTime = 0, bonusMirian = 0;   // finished within that many seconds: that much on top
  std::string needs;                    // `requires`: the file of the mission to finish first
  bool once = false;                    // rewards are given the first time only
  std::string region;                   // the region the mission's marker stands in (its record name); empty: no marker
  std::array<float, 3> place{};         // the marker's x, y (up), z in centimetres
  std::string icon = "QuestSide_Blade"; // the marker's look: a record of Interface/NavMarkerTypes
  std::string placeQuest;               // instead of region and place: a quest of the game (Quest/Quests) whose start point is the marker's
  std::string hostQuest;                // a quest of the game the mission runs on: its place, its intro, its own enemies
  std::vector<std::string> errors;      // "line 4: ..." messages; empty means the mission is usable

  size_t Stages() const { return 1 + more.size(); }
  const MissionStage &Stage(size_t index) const { return index == 0 ? *this : more[index - 1]; }
  // What the mission is remembered by: its file, with its pack's folder.
  std::string Key() const { return pack.empty() ? file : pack + "/" + file; }
};

namespace mission_file {

inline constexpr int kMaxCount = 255; // the most a mission counts: the game keeps an objective's progress in one byte
inline constexpr int kMaxCoordinate = 10000000; // centimetres from the region's origin
inline constexpr size_t kMaxWaves = 40; // wave, ally, reinforce and protect lines together
inline constexpr int kMaxWaveCount = 50; // enemies in one wave
inline constexpr size_t kMaxRewardItems = 10;
inline constexpr size_t kMaxStages = 5; // the game has five unused goal records to build them on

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

inline bool IsCaptain(std::string_view name) { return Lower(name) == "captain"; }

struct Parser {
  struct Error {
    int line;
    std::string text;
  };
  MissionDef def;
  std::vector<Error> errors;
  std::vector<std::pair<std::string_view, int>> set; // single-value keys, each with the line that set it
  std::vector<int> stageLines{0};                     // the line of each stage's `stage` (0: the first has none)
  std::vector<bool> stageHasObjective{false};
  int line = 0;
  bool anyLine = false, waveBad = false, countBad = false;

  void Fail(std::string text) { errors.push_back({line, std::move(text)}); }

  MissionStage &Stage() { return def.more.empty() ? static_cast<MissionStage &>(def) : def.more.back(); }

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

  // A key that is only itself: `stage`, `once`.
  bool Alone(std::string_view key, std::string_view value) {
    if (!value.empty()) Fail(Join("'", key, "' stands alone on its line, without '", value, "'"));
    return value.empty();
  }

  // at=<x>,<y>,<z>
  bool Spot(std::string_view text, MissionWave &wave) {
    for (size_t axis = 0; axis < 3; ++axis) {
      const size_t comma = text.find(',');
      const std::string_view part = text.substr(0, comma);
      const std::optional<long long> number = ParseNumber(part);
      if (!number || part.empty() || (comma == std::string_view::npos) != (axis == 2)) {
        Fail("'at=' needs three whole numbers with commas between them, like at=18097,3863,36219");
        return false;
      }
      int value = 0;
      if (!Number("'at='", " centimetres", part, -kMaxCoordinate, kMaxCoordinate, value)) return false;
      wave.at[axis] = static_cast<float>(value);
      text.remove_prefix(comma == std::string_view::npos ? text.size() : comma + 1);
    }
    wave.hasAt = true;
    return true;
  }

  // level=<n> (that level or higher) or level=<n>-<m>
  bool Level(std::string_view text, MissionWave &wave) {
    static constexpr std::string_view kWrong = "write a captain's level like level=20 or level=20-35";
    const size_t dash = text.find('-');
    const std::string_view low = text.substr(0, dash), high = dash == std::string_view::npos ? low : text.substr(dash + 1);
    if (!ParseNumber(low) || !ParseNumber(high)) {
      Fail(std::string(kWrong));
      return false;
    }
    int lo = 0, hi = 0;
    if (!Number("'level='", "", low, 1, 999, lo) || !Number("'level='", "", high, 1, 999, hi)) return false;
    if (hi < lo) {
      Fail(Join("'level=", text, "' has the smaller first: ", kWrong));
      return false;
    }
    wave.minLevel = lo;
    wave.maxLevel = dash == std::string_view::npos ? 0 : hi;
    return true;
  }

  // <name> [x<n>] [after=<k>] [at=<x>,<y>,<z>] [name=<text>] [level=<n>[-<m>]],
  // for a `wave`, `ally`, `reinforce` or `protect` line. The last two have no
  // after=, the last two options are for `captain`.
  void Wave(std::string_view rest, std::string_view key) {
    const bool ally = key != "wave", noAfter = key == "reinforce" || key == "protect";
    const std::string example = Join(". Write it like: ", key, noAfter ? " Gondorian_Soldier x3"
                                                               : ally    ? " Gondorian_Soldier x3 after=2"
                                                                         : " Orc_Infantry x3 after=2");
    const std::string what = ally ? Join("this ", key, " line") : "this wave";
    if (rest.empty()) return Fail(Join("'", key, "' has nothing after it", example));
    size_t lines = def.waves.size();
    for (const MissionStage &stage : def.more) lines += stage.waves.size();
    if (lines >= kMaxWaves)
      return Fail(Join("a mission has at most ", std::to_string(kMaxWaves), " wave, ally, reinforce and protect lines"));
    MissionWave wave;
    wave.ally = ally;
    wave.reinforce = key == "reinforce";
    wave.protect = key == "protect";
    wave.line = line;
    wave.enemy = TakeWord(rest);
    if (WaveCount(wave.enemy) || wave.enemy.find('=') != std::string::npos)
      return Fail(Join(what, ally ? " has no name" : " has no enemy name", example));
    bool hasCount = false, hasAfter = false;
    while (!rest.empty()) {
      const std::string_view word = TakeWord(rest);
      const std::string lower = Lower(word);
      if (lower.starts_with("after=")) {
        if (noAfter)
          return Fail(Join("a ", key, " line has no 'after=': ",
                           wave.reinforce ? "these fighters come when you call them" : "they are with you from the start"));
        if (hasAfter) return Fail(Join(what, " has 'after=' twice"));
        hasAfter = true;
        if (!Number("'after='", "", word.substr(6), 0, kMaxCount, wave.after)) return;
      } else if (lower.starts_with("at=")) {
        if (wave.hasAt) return Fail(Join(what, " has 'at=' twice"));
        if (!Spot(word.substr(3), wave)) return;
      } else if (lower.starts_with("name=") || lower.starts_with("level=")) {
        const size_t value = word.find('=') + 1;
        if (!IsCaptain(wave.enemy)) return Fail(Join("'", word.substr(0, value), "' is only for 'captain', not for ", wave.enemy));
        if (lower.starts_with("level=")) {
          if (!Level(word.substr(value), wave)) return;
        } else if (word.size() == value) {
          return Fail("'name=' has nothing after it. Write it like: name=Ar-Benu");
        } else {
          wave.who = word.substr(value);
        }
      } else if (const std::optional<long long> count = WaveCount(word)) {
        if (hasCount) return Fail(Join(what, " has two counts"));
        hasCount = true;
        if (*count < 1 || *count > kMaxWaveCount)
          return Fail(Join(ally ? Join(key == "ally" ? "an " : "a ", key, " line") : "a wave", " has from 1 to ",
                           std::to_string(kMaxWaveCount), ally ? " fighters, not '" : " enemies, not '", word, "'"));
        wave.count = static_cast<int>(*count);
      } else {
        return Fail(Join("did not understand '", word, "' in ", what, example));
      }
    }
    Stage().waves.push_back(std::move(wave));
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

  // time <seconds> mirian <amount>
  void Bonus(std::string_view rest) {
    if (!Once("bonus")) return;
    const std::string first = Lower(TakeWord(rest));
    const std::string_view seconds = TakeWord(rest);
    const std::string second = Lower(TakeWord(rest));
    const std::string_view amount = TakeWord(rest);
    if (first != "time" || second != "mirian" || amount.empty() || !rest.empty())
      return Fail("a bonus is extra Mirian for a fast finish. Write it like: bonus time 120 mirian 500");
    int time = 0, mirian = 0;
    if (!Number("the bonus time", " seconds", seconds, 1, 3600, time) ||
        !Number("the bonus", " Mirian", amount, 1, 1000000, mirian))
      return;
    def.bonusTime = time;
    def.bonusMirian = mirian;
  }

  void NextStage(std::string_view value) {
    if (!Alone("stage", value)) return;
    if (def.Stages() >= kMaxStages) return Fail(Join("a mission has at most ", std::to_string(kMaxStages), " stages"));
    def.more.emplace_back();
    stageLines.push_back(line);
    stageHasObjective.push_back(false);
    // What belongs to a stage can be set again in the next one.
    std::erase_if(set, [](const auto &entry) {
      return entry.first == "objective" || entry.first == "rule" || entry.first == "count" || entry.first == "survive";
    });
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
    } else if (key == "author") {
      TextKey("author", value, def.author);
    } else if (key == "objective") {
      stageHasObjective.back() = true;
      TextKey("objective", value, Stage().objective);
    } else if (key == "rule") {
      TextKey("rule", value, Stage().rule);
      Stage().ownRule = true;
    } else if (key == "count") {
      countBad = !NumberKey("count", "", value, 0, kMaxCount, Stage().count) || countBad;
    } else if (key == "survive") {
      NumberKey("survive", " seconds", value, 1, 3600, Stage().survive);
    } else if (key == "stage") {
      NextStage(value);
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
    } else if (key == "wave" || key == "ally" || key == "reinforce" || key == "protect") {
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
    } else if (key == "bonus") {
      Bonus(value);
    } else if (key == "requires") {
      TextKey("requires", value, def.needs);
    } else if (key == "once") {
      if (Once("once") && Alone("once", value)) def.once = true;
    } else {
      Fail(Join("unknown key '", key,
                "'. The keys are name, desc, author, objective, count, rule, survive, stage, wave, ally, reinforce, protect, "
                "bonus, requires, once, time, leave, radius, reward, marker, place, icon, host"));
    }
  }

  // The checks of one stage that need all of it.
  void FinishStage(size_t index) {
    const MissionStage &stage = def.Stage(index);
    const std::string number = std::to_string(index + 1);
    line = stageLines[index];
    if (index > 0 && !stageHasObjective[index]) Fail(Join("stage ", number, " has no 'objective' line"));
    if (stage.survive > 0 && stage.count > 0) {
      for (const auto &[key, at] : set)
        if (index + 1 == def.Stages() && (key == "count" || key == "survive")) line = std::max(line, at);
      Fail("a stage counts kills ('count') or seconds ('survive'), not both. Remove one of the two lines");
    }
    // A wave line that failed is not in the list, so the sums would be wrong.
    if (!waveBad) {
      int above = 0;
      for (const MissionWave &wave : stage.waves) {
        const std::string after = "after=" + std::to_string(wave.after);
        line = wave.line;
        if (stage.survive > 0 && wave.after > 0) {
          Fail(Join(after, " does not work in a 'survive' stage: nothing is counted there"));
        } else if (wave.after > above && def.hostQuest.empty()) {
          Fail(Join(after, " is too high: the waves above this line only add up to ", std::to_string(above)));
        } else if (stage.count > 0 && wave.after >= stage.count) {
          Fail(Join(after, " is too high: 'count' ends the ", index ? "stage" : "mission", " at ", std::to_string(stage.count)));
        }
        if (wave.ally) continue;
        above += wave.count;
        if (stage.count == 0 && stage.survive == 0 && !countBad && above > kMaxCount && above - wave.count <= kMaxCount)
          Fail(Join("with this wave the mission has ", std::to_string(above), " enemies to defeat, and ",
                    std::to_string(kMaxCount), " is the most it can count. Use fewer, or set 'count'"));
      }
    }
    line = stageLines[index];
    if (index > 0 && stage.Target() == 0 && !waveBad && !countBad)
      Fail(Join("stage ", number, " has nothing to count: add a 'wave', a 'count' or a 'survive' line"));
  }

  // The checks that need the whole file, then the errors in file order.
  void Finish() {
    for (size_t i = 0; i < def.Stages(); ++i) FinishStage(i);
    if (!def.hostQuest.empty() && !def.more.empty()) {
      line = stageLines[1];
      Fail("a hosted mission has no stages: the game's mission brings its own goals. Remove 'host' or the 'stage' lines");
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
    if (!IsSet("name")) def.errors.emplace_back("there is no 'name' line");
    if (!stageHasObjective[0]) def.errors.emplace_back("there is no 'objective' line");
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
