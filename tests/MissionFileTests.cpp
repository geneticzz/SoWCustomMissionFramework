// The .mission file format: what parses, and what every mistake reports.
// Builds on its own:
//   cl /std:c++20 /EHsc /W4 /I src tests\MissionFileTests.cpp
#include "Files.h"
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
  assert(OneError("bogus", "radius, reward, marker, place, icon, host"));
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

  // Forty wave and ally lines at most: every line past that is reported.
  assert(Parse(Waves(40, "wave Orc_Infantry")).errors.empty());
  const MissionDef many = Parse(Waves(39, "wave Orc_Infantry") + "ally Gondorian_Soldier\nwave Orc_Archer\nally Warg_Tamed\n");
  assert(many.errors.size() == 2 && many.waves.size() == 40);
  assert(Has(many, "line 43:", "at most 40") && Has(many, "line 44:", "at most 40"));
}

void TestAllies() {
  // An ally line reads like a wave, stands for fighters on the player's side and is not counted.
  const MissionDef def = Parse("name A\nobjective B\nwave Orc_Infantry x6\nALLY Gondorian_Soldier x4\n"
                               "ally Warg_Tamed after=3\nwave captain x2 after=6\nally captain\n");
  assert(def.errors.empty() && def.waves.size() == 5 && def.Target() == 8);
  assert(!def.waves[0].ally && def.waves[1].ally && def.waves[1].enemy == "Gondorian_Soldier" && def.waves[1].count == 4);
  assert(def.waves[2].ally && def.waves[2].count == 1 && def.waves[2].after == 3);
  // `captain` is a name like any other here: the game decides who that is.
  assert(!def.waves[3].ally && def.waves[3].enemy == "captain" && def.waves[4].ally && def.waves[4].enemy == "captain");
  // Allies wait for kills like waves do, but bring none themselves.
  const MissionDef early = Parse("name A\nobjective B\nally Gondorian_Soldier x9\nwave Orc_Infantry x3 after=1\n");
  assert(early.errors.size() == 1 && Has(early, "line 4:", "only add up to 0"));
  const MissionDef late = Parse("name A\nobjective B\nwave Orc_Infantry x3\nally Gondorian_Soldier after=4\n");
  assert(late.errors.size() == 1 && Has(late, "line 4:", "only add up to 3"));
  // Fifty allies do not push the count past its limit.
  assert(Parse(Waves(5, "wave Orc_Infantry x50") + "ally Gondorian_Soldier x50\nwave Orc_Archer x5\n").errors.empty());
  // A mission of allies only has nothing to count.
  const MissionDef friends = Parse("name A\nobjective B\nally Gondorian_Soldier x3\n");
  assert(friends.errors.size() == 1 && Has(friends, "nothing to count", "wave"));
  assert(Parse("name A\nobjective B\ncount 5\nally Gondorian_Soldier x3\n").errors.empty());
  // The same mistakes as in a wave, named as an ally line.
  assert(OneError("ally", "'ally' has nothing after it"));
  assert(OneError("ally x3", "no name"));
  assert(OneError("ally Gondorian_Soldier x51", "from 1 to 50"));
}

void TestReinforce() {
  // A reinforce line is a group on the player's side that waits for the player's call.
  const MissionDef def = Parse("name A\nobjective B\nwave Orc_Infantry x6\nreinforce Gondorian_Soldier x4\nREINFORCE captain\n");
  assert(def.errors.empty() && def.waves.size() == 3 && def.Target() == 6);
  assert(!def.waves[0].reinforce && !def.waves[0].ally);
  assert(def.waves[1].reinforce && def.waves[1].ally && def.waves[1].enemy == "Gondorian_Soldier" && def.waves[1].count == 4);
  assert(def.waves[2].reinforce && def.waves[2].enemy == "captain" && def.waves[2].count == 1);
  assert(!Parse("name A\nobjective B\nwave Orc_Infantry\nally Warg_Tamed\n").waves[1].reinforce);
  // The player decides when they come: no after=.
  assert(OneError("reinforce Gondorian_Soldier x2 after=2", "no 'after='"));
  assert(OneError("reinforce", "'reinforce' has nothing after it"));
  assert(OneError("reinforce x3", "no name"));
  assert(OneError("reinforce Gondorian_Soldier x51", "from 1 to 50"));
  assert(OneError("reinforce Gondorian_Soldier x2 x3", "two counts"));
  // They count towards the forty lines, and bring nothing to count.
  const MissionDef many = Parse(Waves(40, "wave Orc_Infantry") + "reinforce Gondorian_Soldier\n");
  assert(many.errors.size() == 1 && Has(many, "line 43:", "at most 40"));
  const MissionDef friends = Parse("name A\nobjective B\nreinforce Gondorian_Soldier x3\n");
  assert(friends.errors.size() == 1 && Has(friends, "nothing to count", "wave"));
}

void TestStages() {
  // A `stage` line starts the next goal: its own objective, rule, count and fighters.
  const MissionDef def = Parse("name A\nobjective First\nwave Orc_Infantry x3\n\nstage\nobjective Second\n"
                               "rule Kill_EnemyCaptain\ncount 1\nwave captain\nally Warg_Tamed after=0\n\n"
                               "STAGE\nobjective Third\nwave Orc_Archer x4\nwave Orc_Infantry x2 after=4\n");
  assert(def.errors.empty() && def.Stages() == 3 && def.more.size() == 2);
  assert(def.Stage(0).objective == "First" && def.Stage(0).Target() == 3 && !def.Stage(0).ownRule);
  assert(def.Stage(1).objective == "Second" && def.Stage(1).rule == "Kill_EnemyCaptain" && def.Stage(1).ownRule);
  assert(def.Stage(1).Target() == 1 && def.Stage(1).waves.size() == 2 && def.Stage(1).waves[1].ally);
  assert(def.Stage(2).Target() == 6 && def.Stage(2).rule == "PlayerKill_AnyKill_Enemy" && def.Stage(2).waves[1].after == 4);
  assert(Parse("name A\nobjective B\nwave Orc_Infantry\n").Stages() == 1);
  // Every stage needs its goal and something to count; after= looks at its own stage only.
  const MissionDef bare = Parse("name A\nobjective B\nwave Orc_Infantry x3\nstage\n");
  assert(bare.errors.size() == 2 && Has(bare, "line 4:", "stage 2 has no 'objective'") && Has(bare, "line 4:", "stage 2 has nothing to count"));
  const MissionDef late = Parse("name A\nobjective B\nwave Orc_Infantry x9\nstage\nobjective C\nwave Orc_Infantry x2\nwave Orc_Archer after=3\n");
  assert(late.errors.size() == 1 && Has(late, "line 7:", "only add up to 2"));
  // A key of a stage may come again in the next one, not twice in one.
  const MissionDef twice = Parse("name A\nobjective B\nwave Orc_Infantry\nstage\nobjective C\nobjective D\ncount 2\n");
  assert(twice.errors.size() == 1 && Has(twice, "line 6:", "already set on line 5"));
  // Keys of the whole mission stay single.
  const MissionDef name = Parse("name A\nobjective B\nwave Orc_Infantry\nstage\nname C\nobjective D\ncount 2\n");
  assert(name.errors.size() == 1 && Has(name, "line 5:", "already set on line 1"));
  // Five stages at most, and nothing after the word.
  std::string six = "name A\n";
  for (int i = 0; i < 6; ++i) six += std::string(i ? "stage\n" : "") + "objective B\ncount 2\n";
  const MissionDef many = Parse(six);
  assert(many.Stages() == 5 && Has(many, "line 16:", "at most 5 stages"));
  assert(OneError("stage two", "stands alone"));
  // A hosted mission has stages too: the first is the game's own goal, which may keep its count.
  const MissionDef hosted = Parse("name A\nobjective B\nhost DE_SC_OP1_KillSpearmen\nstage\nobjective C\ncount 2\n");
  assert(hosted.errors.empty() && hosted.Stages() == 2 && hosted.Target() == 0 && hosted.Stage(1).Target() == 2);
  const MissionDef empty = Parse("name A\nobjective B\nhost DE_SC_OP1_KillSpearmen\nstage\nobjective C\n");
  assert(empty.errors.size() == 1 && Has(empty, "line 4:", "stage 2 has nothing to count"));
}

void TestSurvive() {
  // A stage can be a time to live through instead of kills.
  const MissionDef def = Parse("name A\nobjective Hold out\nsurvive 90\nwave Orc_Infantry x5\n");
  assert(def.errors.empty() && def.survive == 90 && def.Target() == 1);
  assert(Parse("name A\nobjective Hold out\nsurvive 60\n").errors.empty());
  assert(OneError("survive 0", "from 1 to 3600 seconds"));
  assert(OneError("survive soon", "whole number"));
  const MissionDef both = Parse("name A\nobjective B\nsurvive 60\ncount 5\n");
  assert(both.errors.size() == 1 && Has(both, "line 4:", "not both"));
  const MissionDef after = Parse("name A\nobjective B\nsurvive 60\nwave Orc_Infantry x5\nwave Orc_Archer after=2\n");
  assert(after.errors.size() == 1 && Has(after, "line 5:", "nothing is counted"));
}

void TestWaveOptions() {
  // at=: a fixed spot. name= and level=: which captain.
  const MissionDef def = Parse("name A\nobjective B\nwave Orc_Infantry x3 at=18097,3863,-36219\n"
                               "wave captain name=Ar-Benu level=20-35\nally captain LEVEL=40 after=1\nreinforce Warg_Tamed AT=1,2,3\n");
  assert(def.errors.empty() && def.waves.size() == 4);
  assert(def.waves[0].hasAt && def.waves[0].at[0] == 18097.0f && def.waves[0].at[1] == 3863.0f && def.waves[0].at[2] == -36219.0f);
  assert(!def.waves[1].hasAt && def.waves[1].who == "Ar-Benu" && def.waves[1].minLevel == 20 && def.waves[1].maxLevel == 35);
  assert(def.waves[2].minLevel == 40 && def.waves[2].maxLevel == 0 && def.waves[2].after == 1 && def.waves[3].hasAt);
  assert(OneError("wave Orc_Infantry at=1,2", "three whole numbers"));
  assert(OneError("wave Orc_Infantry at=1,2,x", "three whole numbers"));
  assert(OneError("wave Orc_Infantry at=1,2,3 at=4,5,6", "'at=' twice"));
  assert(OneError("wave Orc_Infantry at=99999999,2,3", "10000000"));
  assert(OneError("wave Orc_Infantry name=Bob", "only for 'captain'"));
  assert(OneError("wave Orc_Infantry level=5", "only for 'captain'"));
  assert(OneError("wave captain name=", "'name=' has nothing"));
  assert(OneError("wave captain level=0", "from 1 to 999"));
  assert(OneError("wave captain level=30-20", "smaller first"));
  assert(OneError("wave captain level=high", "level=20 or level=20-35"));
}

void TestProtect() {
  // Someone at the player's side who has to live.
  const MissionDef def = Parse("name A\nobjective B\nwave Orc_Infantry x3\nprotect Gondorian_Captain\nPROTECT Gondorian_Soldier x2 at=1,2,3\n");
  assert(def.errors.empty() && def.waves.size() == 3 && def.Target() == 3);
  assert(def.waves[1].protect && def.waves[1].ally && !def.waves[1].reinforce && def.waves[2].count == 2 && def.waves[2].hasAt);
  assert(!def.waves[0].protect);
  assert(OneError("protect", "'protect' has nothing after it"));
  assert(OneError("protect Gondorian_Captain after=2", "no 'after='"));
}

void TestBonusAndUnlocks() {
  const MissionDef def = Parse("name A\nobjective B\nwave Orc_Infantry x3\nbonus time 120 mirian 500\nrequires first-blood.mission\nonce\nauthor Some One\n");
  assert(def.errors.empty() && def.bonusTime == 120 && def.bonusMirian == 500 && def.needs == "first-blood.mission" && def.once);
  assert(def.author == "Some One");
  const MissionDef plain = Parse("name A\nobjective B\nwave Orc_Infantry\n");
  assert(plain.bonusTime == 0 && plain.needs.empty() && !plain.once && plain.author.empty() && plain.Key() == "test.mission");
  MissionDef packed = plain;
  packed.pack = "Siege";
  assert(packed.Key() == "Siege/test.mission");
  assert(OneError("bonus", "bonus time 120 mirian 500"));
  assert(OneError("bonus time 120", "bonus time 120 mirian 500"));
  assert(OneError("bonus kills 3 mirian 5", "bonus time 120 mirian 500"));
  assert(OneError("bonus time 0 mirian 500", "from 1 to 3600"));
  assert(OneError("bonus time 60 mirian 2000000", "from 1 to 1000000"));
  assert(OneError("requires", "'requires' has nothing after it"));
  assert(OneError("once more", "stands alone"));
  const MissionDef twice = Parse("name A\nobjective B\nwave Orc_Infantry\nonce\nonce\n");
  assert(twice.errors.size() == 1 && Has(twice, "line 5:", "already set"));
}

void TestSettings() {
  const Settings none = ParseSettings("");
  assert(none.reinforceKey == 0x7A && !none.allHosts && none.errors.empty()); // F11
  const Settings set = ParseSettings("# my keys\r\nreinforce_key F6\nhosts all\n");
  assert(set.reinforceKey == 0x75 && set.allHosts && set.errors.empty());
  assert(ParseSettings("reinforce_key r").reinforceKey == 'R' && ParseSettings("reinforce_key 7").reinforceKey == '7');
  assert(ParseSettings("reinforce_key none").reinforceKey == 0 && ParseSettings("REINFORCE_KEY f12").reinforceKey == 0x7B);
  assert(!ParseSettings("hosts outposts").allHosts);
  const Settings bad = ParseSettings("reinforce_key F13\nhosts some\nspeed 3\n");
  assert(bad.reinforceKey == 0x7A && !bad.allHosts && bad.errors.size() == 3 && bad.errors[0].starts_with("line 1:"));
}

void TestProgress() {
  const Progress none = ParseProgress("");
  assert(none.empty());
  const Progress read = ParseProgress("2 first-blood.mission\r\n1 Siege/the gate.mission\nbroken\n0 never.mission\n\n");
  assert(read.size() == 2 && read.at("first-blood.mission") == 2 && read.at("Siege/the gate.mission") == 1);
  assert(ParseProgress(FormatProgress(read)) == read);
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

void TestPlaceAndHost() {
  // A place is one of the game's own quests by name: the mission starts where that one does.
  const MissionDef def = WithLine("PLACE  DE_Execution_00   # the pit by the gate");
  assert(def.errors.empty() && def.placeQuest == "DE_Execution_00" && def.region.empty() && def.hostQuest.empty());
  assert(Parse("name A\nobjective B\nwave Orc_Infantry\n").placeQuest.empty());
  assert(OneError("place", "'place' has nothing after it"));
  assert(OneError("place DE Execution", "one word"));
  // A host is a quest of the game the mission runs on: its place, its intro, its own enemies.
  const MissionDef hosted = Parse("name A\nobjective B\nhost DE_SC_OP1_KillSpearmen\n");
  assert(hosted.errors.empty() && hosted.hostQuest == "DE_SC_OP1_KillSpearmen" && hosted.Target() == 0 && !hosted.ownRule);
  assert(Parse("name A\nobjective B\nhost DE_SC_OP1_KillSpearmen\nrule Kill_AnyEnemy\ncount 12\n").ownRule);
  assert(OneError("host", "'host' has nothing after it"));
  // The host brings enemies of its own, so a wave may wait for more kills than the file's waves add up to.
  assert(Parse("name A\nobjective B\nhost DE_SC_OP1_KillSpearmen\ncount 30\nwave Warg_Brown x2 after=12\nally Troll_Tame after=20\n").errors.empty());
  const MissionDef past = Parse("name A\nobjective B\nhost DE_SC_OP1_KillSpearmen\ncount 30\nwave Warg_Brown x2 after=30\n");
  assert(past.errors.size() == 1 && Has(past, "line 5:", "'count' ends the mission at 30"));
  // One spot a mission: a marker, a place or a host.
  const MissionDef both = Parse("name A\nobjective B\nwave Orc_Infantry\nmarker desert 1 2 3\nplace DE_Execution_00\n");
  assert(both.errors.size() == 1 && Has(both, "line 5:", "'marker' on line 4"));
  const MissionDef three = Parse("name A\nobjective B\nhost DE_SC_OP1_KillSpearmen\nplace DE_Execution_00\nmarker desert 1 2 3\n");
  assert(three.errors.size() == 2 && Has(three, "line 4:", "'host' on line 3") && Has(three, "line 5:", "'host' on line 3"));
  const MissionDef twice = Parse("name A\nobjective B\nwave Orc_Infantry\nplace DE_Execution_00\nplace DE_Execution_01\n");
  assert(twice.errors.size() == 1 && Has(twice, "line 5:", "already set"));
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
  TestAllies();
  TestReinforce();
  TestStages();
  TestSurvive();
  TestWaveOptions();
  TestProtect();
  TestBonusAndUnlocks();
  TestSettings();
  TestProgress();
  TestAfterMistakes();
  TestMarker();
  TestPlaceAndHost();
  TestRewardMistakes();
  TestSeveralMistakes();
  TestEmptyFile();
  return 0;
}
