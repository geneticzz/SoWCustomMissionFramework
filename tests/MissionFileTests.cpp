// The .mission file format: what parses, and what every mistake reports.
// Builds on its own:
//   cl /std:c++20 /EHsc /W4 /I src tests\MissionFileTests.cpp
#include "MissionFile.h"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <string>
#include <string_view>

using namespace cmf;

namespace {
MissionDef Parse(std::string_view text) { return ParseMission(text, "test.mission"); }

// An error that starts with `start` ("line 4:") and names `word`.
bool Has(const MissionDef &def, std::string_view start, std::string_view word) {
  for (const std::string &error : def.errors)
    if (error.starts_with(start) && error.find(word) != std::string::npos) return true;
  return false;
}

// A good mission with `line` as its line 3.
MissionDef WithLine(std::string_view line) {
  return Parse("name A\nobjective B\n" + std::string(line) + "\nwave Orc_Infantry x3\n");
}

// `line` is the file's only mistake, and the error names `word`.
bool OneError(std::string_view line, std::string_view word) {
  const MissionDef def = WithLine(line);
  return def.errors.size() == 1 && Has(def, "line 3:", word);
}

bool Good(std::string_view line) { return WithLine(line).errors.empty(); }

std::string Waves(int count, std::string_view wave) {
  std::string text = "name A\nobjective B\n";
  for (int i = 0; i < count; ++i) text += std::string(wave) + "\n";
  return text;
}

void TestGoodFile() {
  const MissionDef def = ParseMission("name       Ambush at the Gate\n"
                                      "desc       Five Uruks are waiting for you. Leave none standing.\n"
                                      "objective  Defeat the ambushers\n"
                                      "count      5\n"
                                      "rule       PlayerKill_AllMeleeKills\n"
                                      "wave       Orc_Infantry x3\n"
                                      "wave       Orc_Berserker x2 after=3\n"
                                      "time       180\n"
                                      "leave      8000\n"
                                      "radius     700\n"
                                      "reward     mirian 1500\n"
                                      "reward     item PC_Mirian_Comb_TribeBattle\n"
                                      "marker     desert 12345 -250 67890\n"
                                      "icon       QuestVendetta\n",
                                      "ambush.mission");
  assert(def.errors.empty());
  assert(def.file == "ambush.mission");
  assert(def.name == "Ambush at the Gate");
  assert(def.desc == "Five Uruks are waiting for you. Leave none standing.");
  assert(def.objective == "Defeat the ambushers");
  assert(def.count == 5 && def.Target() == 5);
  assert(def.rule == "PlayerKill_AllMeleeKills");
  assert(def.waves.size() == 2);
  assert(def.waves[0].enemy == "Orc_Infantry" && def.waves[0].count == 3 && def.waves[0].after == 0);
  assert(def.waves[1].enemy == "Orc_Berserker" && def.waves[1].count == 2 && def.waves[1].after == 3);
  assert(def.timeLimit == 180 && def.leaveDistance == 8000 && def.radius == 700);
  assert(def.mirian == 1500);
  assert(def.rewardItems.size() == 1 && def.rewardItems[0] == "PC_Mirian_Comb_TribeBattle");
  assert(def.region == "desert" && def.icon == "QuestVendetta");
  assert(def.place[0] == 12345.0f && def.place[1] == -250.0f && def.place[2] == 67890.0f);
}

void TestDefaults() {
  const MissionDef def = Parse("name A\nobjective B\nwave Orc_Infantry\n");
  assert(def.errors.empty());
  assert(def.desc.empty());
  assert(def.rule == "PlayerKill_AnyKill_Enemy");
  assert(def.count == 0);
  assert(def.waves.size() == 1 && def.waves[0].count == 1 && def.waves[0].after == 0);
  assert(def.timeLimit == 0 && def.leaveDistance == 0 && def.radius == 600 && def.mirian == 0);
  assert(def.rewardItems.empty());
  // No marker: the mission starts from the pause menu only.
  assert(def.region.empty() && def.place[0] == 0 && def.place[1] == 0 && def.place[2] == 0);
  assert(def.icon == "QuestSide_Blade");
  // The folder is not part of the name.
  assert(ParseMission("", "Missions\\a.mission").file == "a.mission");
  assert(ParseMission("", "x64/plugins/Missions/b.mission").file == "b.mission");
}

void TestTarget() {
  assert(Parse("name A\nobjective B\nwave Orc_Infantry x3\nwave Orc_Archer x2 after=1\n").Target() == 5);
  assert(Parse("name A\nobjective B\ncount 4\nwave Orc_Infantry x30\n").Target() == 4);
  // Enemies of the world can be counted too: no wave needed.
  const MissionDef hunt = Parse("name A\nobjective B\ncount 7\n");
  assert(hunt.errors.empty() && hunt.waves.empty() && hunt.Target() == 7);
  assert(MissionDef().Target() == 0);
}

void TestWaveForms() {
  const MissionDef def = Parse("name A\nobjective B\n"
                               "wave Orc_Infantry 4\n"
                               "wave Orc_Archer X2 AFTER=4\n"
                               "wave Orc_Defender after=6 x50\n"
                               "wave 20Werewyrm\n");
  assert(def.errors.empty());
  assert(def.waves.size() == 4);
  assert(def.waves[0].count == 4);
  assert(def.waves[1].count == 2 && def.waves[1].after == 4);
  assert(def.waves[2].count == 50 && def.waves[2].after == 6);
  assert(def.waves[3].enemy == "20Werewyrm" && def.waves[3].count == 1);
}

void TestCommentsAndBlankLines() {
  const MissionDef def = Parse("# a mission\n"
                               "\n"
                               "   \t  \n"
                               "  NAME \t The Gate   # the title\n"
                               "\t# indented comment\n"
                               "Objective Hold wave#2 #not shown\n"
                               "wave\tOrc_Infantry\tx3\t# three\n"
                               "#wave Orc_Archer x900\n");
  assert(def.errors.empty());
  assert(def.name == "The Gate");
  assert(def.objective == "Hold wave#2");
  assert(def.waves.size() == 1 && def.waves[0].count == 3);
  // A text that is all comment is a missing text.
  const MissionDef none = Parse("name A\nobjective B\ndesc #1 of three\nwave Orc_Infantry\n");
  assert(none.errors.size() == 1 && Has(none, "line 3:", "desc"));
}

void TestLineEndingsAndBom() {
  const MissionDef def = Parse("\xEF\xBB\xBFname A\r\n\r\nobjective B  \r\n"
                               "wave Orc_Infantry x2\r\ncount many\r\ntime 60");
  assert(def.name == "A" && def.objective == "B");
  assert(def.waves.size() == 1 && def.waves[0].enemy == "Orc_Infantry" && def.waves[0].count == 2);
  assert(def.timeLimit == 60);
  assert(def.errors.size() == 1 && Has(def, "line 5:", "'many'"));
  // The mark counts only at the very start.
  assert(Has(Parse("name A\n\xEF\xBB\xBFobjective B\nwave Orc_Infantry\n"), "line 2:", "unknown key"));
}

void TestUtf8() {
  const std::string name = "D\xC3\xBC" "sternis \xE2\x80\x93 \xE6\x88\xA6\xE3\x81\x84";
  const std::string objective = "\xD0\xA3\xD0\xB1\xD0\xB5\xD0\xB9 \xD0\xB2\xD1\x81\xD0\xB5\xD1\x85 \xC3\xA0";
  const MissionDef def = Parse("name " + name + "\r\nobjective \t" + objective + " \r\nwave Orc_Infantry\r\n");
  assert(def.errors.empty());
  assert(def.name == name);
  assert(def.objective == objective);
}

void TestKeyMistakes() {
  assert(OneError("nmae Typo", "unknown key 'nmae'"));
  assert(OneError("name: A", "unknown key 'name:'"));
  assert(OneError("bogus", "unknown key 'bogus'"));
  assert(OneError("bogus", "radius, reward, marker, icon"));
  // Missing values.
  assert(OneError("desc", "'desc'"));
  assert(OneError("rule", "'rule'"));
  assert(OneError("count", "'count' has no number"));
  assert(OneError("time # later", "'time' has no number"));
  // Two lines for a key that takes one value: the first stays.
  for (const char *line : {"name C", "objective C", "name"}) {
    const MissionDef twice = WithLine(line);
    assert(twice.errors.size() == 1 && Has(twice, "line 3:", "already set on line"));
    assert(twice.name == "A" && twice.objective == "B");
  }
  for (const char *key : {"desc D", "count 3", "rule R", "time 9", "leave 900", "radius 900", "reward mirian 9",
                          "icon QuestVendetta", "marker desert 1 2 3"}) {
    const std::string line(key);
    const MissionDef twice = Parse("name A\nobjective B\nwave Orc_Infantry x5\n" + line + "\n\n" + line + "\n");
    assert(twice.errors.size() == 1 && Has(twice, "line 6:", "already set on line 4"));
  }
  // A missing name or objective has no line to point at.
  const MissionDef nameless = Parse("objective B\nwave Orc_Infantry\n");
  assert(nameless.errors.size() == 1 && nameless.errors[0].find("no 'name' line") != std::string::npos);
  const MissionDef aimless = Parse("name A\nwave Orc_Infantry\n");
  assert(aimless.errors.size() == 1 && aimless.errors[0].find("no 'objective' line") != std::string::npos);
  // An empty name is one mistake, not two.
  const MissionDef blank = Parse("name\nobjective B\nwave Orc_Infantry\n");
  assert(blank.errors.size() == 1 && Has(blank, "line 1:", "'name'"));
  // Nothing to count.
  for (const char *text : {"name A\nobjective B\n", "name A\nobjective B\ncount 0\n"}) {
    const MissionDef idle = Parse(text);
    assert(idle.errors.size() == 1 && idle.errors[0].find("nothing to count") != std::string::npos);
  }
}

void TestNumberMistakes() {
  assert(OneError("count five", "whole number, not 'five'"));
  assert(OneError("count 5 6", "whole number"));
  assert(OneError("count 2.5", "whole number"));
  assert(OneError("count +5", "whole number"));
  assert(OneError("count 0x10", "whole number"));
  assert(OneError("time 3m", "whole number"));
  assert(OneError("leave far", "whole number"));
  assert(OneError("radius wide", "whole number"));
  assert(OneError("reward mirian lots", "whole number"));

  // The game keeps an objective's progress in one byte.
  assert(OneError("count -1", "0 to 255"));
  assert(OneError("count 256", "0 to 255"));
  assert(Good("count 255") && Good("count 0") && Good("count 1"));
  // Too long for any number type: an error, not a crash or a wrapped value.
  assert(OneError("count 99999999999999999999999999", "0 to 255"));
  assert(OneError("count -99999999999999999999999999", "0 to 255"));
  assert(WithLine("count 99999999999999999999999999").count == 0);

  assert(OneError("time -5", "0 to 3600 seconds"));
  assert(OneError("time 3601", "0 to 3600 seconds"));
  assert(Good("time 3600") && Good("time 0"));

  assert(OneError("radius 99", "100 to 5000 centimetres"));
  assert(OneError("radius 5001", "100 to 5000 centimetres"));
  assert(OneError("radius 0", "100 to 5000 centimetres"));
  assert(OneError("radius -600", "100 to 5000 centimetres"));
  assert(Good("radius 100") && Good("radius 5000"));
  assert(WithLine("radius 7").radius == 600);

  // 80 is what an author thinking in metres writes.
  assert(OneError("leave 80", "centimetres"));
  assert(OneError("leave 499", "centimetres"));
  assert(OneError("leave -1", "centimetres"));
  assert(OneError("leave 100001", "centimetres"));
  assert(Good("leave 500") && Good("leave 100000") && Good("leave 0"));
  assert(WithLine("leave 80").leaveDistance == 0);
}

void TestWaveMistakes() {
  assert(OneError("wave", "'wave' has nothing after it"));
  assert(OneError("wave x3", "no enemy name"));
  assert(OneError("wave 3", "no enemy name"));
  assert(OneError("wave after=2", "no enemy name"));
  assert(OneError("wave Orc_Archer x0", "1 to 50"));
  assert(OneError("wave Orc_Archer x51", "1 to 50"));
  assert(OneError("wave Orc_Archer x-3", "1 to 50"));
  assert(OneError("wave Orc_Archer 0", "1 to 50"));
  assert(OneError("wave Orc_Archer -2", "1 to 50"));
  assert(OneError("wave Orc_Archer x99999999999999999999", "1 to 50"));
  assert(Good("wave Orc_Archer x1") && Good("wave Orc_Archer x50"));
  assert(OneError("wave Orc_Archer xmany", "did not understand 'xmany'"));
  assert(OneError("wave Orc_Archer x 3", "did not understand 'x'"));
  assert(OneError("wave Orc_Archer three", "did not understand 'three'"));
  assert(OneError("wave Orc_Archer after 2", "did not understand 'after'"));
  assert(OneError("wave Orc_Archer x2 x3", "two counts"));
  assert(OneError("wave Orc_Archer x2 3", "two counts"));
  assert(OneError("wave Orc_Archer after=0 after=0", "twice"));
  assert(OneError("wave Orc_Archer after=", "'after=' has no number"));
  assert(OneError("wave Orc_Archer after=soon", "whole number, not 'soon'"));
  assert(OneError("wave Orc_Archer after=-1", "'after='"));
  assert(OneError("wave Orc_Archer after=256", "0 to 255"));
  // A wave with a mistake is not half kept.
  assert(WithLine("wave Orc_Archer x0").waves.size() == 1);

  // Twenty waves at most: every line past that is reported.
  assert(Parse(Waves(20, "wave Orc_Infantry")).errors.empty());
  const MissionDef many = Parse(Waves(22, "wave Orc_Infantry"));
  assert(many.errors.size() == 2 && many.waves.size() == 20);
  assert(Has(many, "line 23:", "at most 20 waves") && Has(many, "line 24:", "at most 20 waves"));
}

void TestAfterMistakes() {
  // `after` counts on the waves above it.
  assert(Parse("name A\nobjective B\nwave Orc_Infantry x3\nwave Orc_Archer x2 after=3\n").errors.empty());
  const MissionDef late = Parse("name A\nobjective B\nwave Orc_Infantry x3\nwave Orc_Archer x2 after=4\n");
  assert(late.errors.size() == 1 && Has(late, "line 4:", "after=4") && Has(late, "line 4:", "add up to 3"));
  const MissionDef first = Parse("name A\nobjective B\n\nwave Orc_Infantry x3 after=1\n");
  assert(first.errors.size() == 1 && Has(first, "line 4:", "after=1"));
  // Not the waves below it.
  const MissionDef order = Parse("name A\nobjective B\nwave Orc_Archer x2 after=3\nwave Orc_Infantry x3\n");
  assert(order.errors.size() == 1 && Has(order, "line 3:", "after=3"));
  // The mission is over once `count` is reached.
  assert(Parse("name A\nobjective B\ncount 3\nwave Orc_Infantry x5\nwave Orc_Archer after=2\n").errors.empty());
  for (const char *wave : {"wave Orc_Archer after=3", "wave Orc_Archer after=5"}) {
    const MissionDef over = Parse("name A\nobjective B\nwave Orc_Infantry x5\n" + std::string(wave) + "\ncount 3\n");
    assert(over.errors.size() == 1 && Has(over, "line 4:", "'count'"));
  }
  // A broken wave line above would make every sum wrong: one error, its own.
  const MissionDef broken = Parse("name A\nobjective B\nwave Orc_Infantry xx\nwave Orc_Archer x2 after=1\n");
  assert(broken.errors.size() == 1 && Has(broken, "line 3:", "'xx'"));

  // Without `count` the waves are the count, and that stops at 255.
  const MissionDef most = Parse(Waves(5, "wave Orc_Infantry x50") + "wave Orc_Archer x5\n");
  assert(most.errors.empty() && most.Target() == 255);
  const MissionDef over = Parse(Waves(5, "wave Orc_Infantry x50") + "wave Orc_Archer x6\n");
  assert(over.errors.size() == 1 && Has(over, "line 8:", "256") && Has(over, "line 8:", "255 is the most"));
  // Reported once, on the wave that crosses the line.
  const MissionDef army = Parse(Waves(7, "wave Orc_Infantry x50"));
  assert(army.errors.size() == 1 && Has(army, "line 8:", "300"));
  assert(Parse(Waves(7, "wave Orc_Infantry x50") + "count 200\n").errors.empty());
}

void TestMarker() {
  const MissionDef def = WithLine("MARKER  desert\t12345 -250 67890   # by the gate");
  assert(def.errors.empty() && def.region == "desert" && def.icon == "QuestSide_Blade");
  assert(def.place[0] == 12345.0f && def.place[1] == -250.0f && def.place[2] == 67890.0f);
  const MissionDef far = WithLine("marker snowMtn -10000000 0 10000000");
  assert(far.errors.empty() && far.region == "snowMtn");
  assert(far.place[0] == -10000000.0f && far.place[1] == 0 && far.place[2] == 10000000.0f);

  // A region or a number is missing.
  for (const char *line : {"marker", "marker desert", "marker desert 1", "marker desert 1 2", "marker 1 2 3",
                           "marker 5 1 2 3", "marker -250 1 2 3"})
    assert(OneError(line, "needs a region and three whole numbers"));
  assert(OneError("marker desert 1 two 3", "whole number, not 'two'"));
  assert(OneError("marker desert 1.5 2 3", "whole number, not '1.5'"));
  // A region is one word.
  assert(OneError("marker Minas Ithil 1 2 3", "whole number, not 'Ithil'"));
  assert(OneError("marker desert 10000001 0 0", "-10000000 to 10000000"));
  assert(OneError("marker desert 0 -10000001 0", "-10000000 to 10000000"));
  assert(OneError("marker desert 0 0 99999999999999999999", "-10000000 to 10000000"));
  assert(OneError("marker desert 1 2 3 4", "did not understand '4'"));
  assert(OneError("marker desert 1 2 3 up high", "did not understand 'up high'"));
  // A marker with a mistake is not half kept.
  for (const char *line : {"marker desert 1 2", "marker desert 1 2 x", "marker desert 1 2 3 4"}) {
    const MissionDef bad = WithLine(line);
    assert(bad.region.empty() && bad.place[0] == 0 && bad.place[1] == 0 && bad.place[2] == 0);
  }

  // The icon is any name here: the game is asked later, and only for a mission with a marker.
  const MissionDef icon = Parse("name A\nobjective B\nicon QuestVendetta\nmarker desert 1 2 3\nwave Orc_Infantry\n");
  assert(icon.errors.empty() && icon.icon == "QuestVendetta" && icon.region == "desert");
  const MissionDef lone = WithLine("Icon QuestConquest   # no marker");
  assert(lone.errors.empty() && lone.icon == "QuestConquest" && lone.region.empty());
  assert(OneError("icon", "'icon' has nothing after it"));
  assert(WithLine("icon").icon == "QuestSide_Blade");
}

void TestRewardMistakes() {
  assert(OneError("reward", "'reward' has nothing after it"));
  assert(OneError("reward gold 5", "not 'gold 5'"));
  assert(OneError("reward 1500", "not '1500'"));
  assert(OneError("reward mirian", "'reward mirian' has no number"));
  assert(OneError("reward mirian -5", "0 to 1000000"));
  assert(OneError("reward mirian 1000001", "0 to 1000000"));
  assert(OneError("reward item", "'reward item' has nothing after it"));
  assert(Good("reward MIRIAN 1000000") && Good("reward Item Some_Item"));

  std::string items = "name A\nobjective B\nwave Orc_Infantry\n";
  for (int i = 0; i < 10; ++i) items += "reward item Item_" + std::to_string(i) + "\n";
  const MissionDef ten = Parse(items);
  assert(ten.errors.empty() && ten.rewardItems.size() == 10 && ten.rewardItems[9] == "Item_9");
  const MissionDef eleven = Parse(items + "reward item Item_10\n");
  assert(eleven.errors.size() == 1 && Has(eleven, "line 14:", "at most 10 items"));
  assert(eleven.rewardItems.size() == 10);
}

void TestSeveralMistakes() {
  const MissionDef def = Parse("nmae Broken\n"
                               "objective\n"
                               "count many\n"
                               "wave Orc_Infantry x0\n"
                               "wave\n"
                               "time -1\n"
                               "radius 50\n"
                               "reward gold 5\n"
                               "desc Still read\n"
                               "leave 9000\n");
  assert(def.errors.size() == 9);
  assert(def.errors[0].starts_with("line 1:") && Has(def, "line 1:", "'nmae'"));
  assert(def.errors[1].starts_with("line 2:") && Has(def, "line 2:", "'objective'"));
  assert(def.errors[2].starts_with("line 3:") && Has(def, "line 3:", "'many'"));
  assert(def.errors[3].starts_with("line 4:") && Has(def, "line 4:", "1 to 50"));
  assert(def.errors[4].starts_with("line 5:") && Has(def, "line 5:", "'wave'"));
  assert(def.errors[5].starts_with("line 6:") && Has(def, "line 6:", "'time'"));
  assert(def.errors[6].starts_with("line 7:") && Has(def, "line 7:", "'radius'"));
  assert(def.errors[7].starts_with("line 8:") && Has(def, "line 8:", "'gold 5'"));
  assert(def.errors[8].find("no 'name' line") != std::string::npos);
  // The good lines are kept.
  assert(def.desc == "Still read" && def.leaveDistance == 9000);
  assert(def.waves.empty() && def.count == 0 && def.timeLimit == 0 && def.radius == 600);

  // Errors come in the order of the file, whatever found them.
  const MissionDef order = Parse("name A\nobjective B\nwave Orc_Infantry x2\nwave Orc_Archer after=5\nradius 1\n");
  assert(order.errors.size() == 2);
  assert(order.errors[0].starts_with("line 4:") && order.errors[1].starts_with("line 5:"));
}

void TestEmptyFile() {
  for (const char *text : {"", "\n", "\xEF\xBB\xBF", "\r\n\r\n", "   \n\t\n", "# only a comment\n\n  # another"}) {
    const MissionDef def = Parse(text);
    assert(def.errors.size() == 1 && def.errors[0].find("empty") != std::string::npos);
    assert(def.file == "test.mission" && def.name.empty() && def.Target() == 0);
  }
}
} // namespace

int main() {
  TestGoodFile();
  TestDefaults();
  TestTarget();
  TestWaveForms();
  TestCommentsAndBlankLines();
  TestLineEndingsAndBom();
  TestUtf8();
  TestKeyMistakes();
  TestNumberMistakes();
  TestWaveMistakes();
  TestAfterMistakes();
  TestMarker();
  TestRewardMistakes();
  TestSeveralMistakes();
  TestEmptyFile();
  return 0;
}
