# Writing a mission

A mission is one text file. You write it in any text editor, put it in a
folder, and it shows up in the game. No tools and no programming.

## Where the file goes

Into the `Missions` folder next to the framework's DLL, inside the game's
folder:

    x64\plugins\Missions\my-mission.mission

The file name must end in `.mission`. Save the file as UTF-8 (Notepad does
that by itself), so accents and other alphabets come out right in the game.

## A full example

    name       Ambush at the Gate
    desc       Five Uruks are waiting for you. Leave none standing.
    objective  Defeat the ambushers
    count      5
    rule       PlayerKill_AnyKill_Enemy
    wave       Orc_Infantry x3
    wave       Orc_Berserker x2 after=3
    time       180
    leave      8000
    radius     700
    reward     mirian 1500
    reward     item PC_Mirian_Comb_TribeBattle

Three infantry appear around you. After three kills, two berserkers join.
Kill five enemies within three minutes, without walking more than 80 metres
away, and you get 1500 Mirian and an item.

Only `name`, `objective` and one `wave` are needed, so the smallest mission
is three lines. The `missions` folder of the framework has three examples to
start from:

- `first-blood.mission`: the smallest one.
- `two-waves.mission`: a second wave that waits for your progress, and a
  reward.
- `against-the-clock.mission`: a time limit and a leave distance.

## How a line works

Every line is a key, then a space, then its value.

- Capitals do not matter in the key: `Name` and `name` are the same.
- Empty lines are fine.
- `#` starts a comment, up to the end of the line. It counts as a comment at
  the start of a line or after a space. So `Gate#2` keeps its `#`, and in
  `Gate #2` the `#2` is dropped.
- The order of the lines is up to you. Only the order of the `wave` lines
  matters, because of `after`.
- Each key goes in once. Only `wave`, `ally`, `reinforce`, `protect`,
  `stage` and `reward item` can be repeated. After a `stage` line the keys of
  a stage (`objective`, `count`, `rule`, `survive`) can be set again.

## The keys

| Key | What it is | Limits |
|---|---|---|
| `name` | The mission's title. Needed. | |
| `objective` | The goal the game shows on screen while you play. Needed. | |
| `desc` | A longer description. | |
| `wave` | A group of enemies. See below. | 1 to 50 enemies |
| `ally` | A group of fighters on your side. See below. | 1 to 50 fighters |
| `reinforce` | A group on your side that comes when you call it. See below. | 1 to 50 fighters |
| `protect` | Someone on your side who has to live. See below. | 1 to 50 fighters; 40 `wave`, `ally`, `reinforce` and `protect` lines together |
| `stage` | Starts the next stage of the mission, with its own goal. See below. | 5 stages |
| `survive` | The stage's goal is to stay alive this many seconds. See below. | 1 to 3600 |
| `count` | How many kills end the mission. | 1 to 255 |
| `rule` | What counts as a kill. | a name from `rules.md` |
| `time` | Time limit in seconds. The mission fails when it runs out. | up to 3600 |
| `leave` | How far you may walk from where you started, in centimetres. Further, and the mission fails. | 500 to 100000 |
| `radius` | How far from you the enemies appear, in centimetres. | 100 to 5000, normally 600 |
| `reward mirian` | Mirian paid when you win. | up to 1000000 |
| `reward item` | An item handed out when you win. | 10 items |
| `bonus` | Extra Mirian for a fast finish: `bonus time 120 mirian 500`. | 1 to 3600 seconds, up to 1000000 Mirian |
| `once` | The rewards are given the first time only. | |
| `requires` | The mission stays locked until another one is finished: its file name. See "Packs". | |
| `author` | Your name, shown with the mission. | |
| `marker` | Gives the mission a quest marker in the world: a region and a spot in it. See below. | |
| `place` | Instead of `marker`: the marker stands where one of the game's own missions starts. See below. | the name of one of the game's quests |
| `icon` | The look of the marker. | a name from `icons.md`, normally `QuestSide_Blade` |
| `host` | Runs the mission on one of the game's own missions: its place, its intro, its own enemies. See below. | the name of one of the game's quests |

Distances are in centimetres: 100 is one metre. Leave `time` or `leave` out,
or set them to 0, for no limit.

### wave

    wave <enemy> x<how many> after=<kills>

- The enemy is a name from `enemies.md`.
- `x3` means three of them. No space between `x` and the number. A plain `3`
  works too. Without it you get one.
- `after=3` holds the wave back until three kills are counted. Without it the
  wave is there from the start.

`after` can't ask for more kills than the waves above it bring. With
`wave Orc_Infantry x3` on top, the next wave can say `after=3` at most. So
write the waves in the order they appear.

Enemies appear on a ring around you. `radius` sets its size. To put a wave
at a spot of your choice instead, give it the spot:

    wave Orc_Archer x4 at=18400,3863,36500

Three numbers with commas and no spaces: the same numbers "Log my position"
writes into the log. One fighter stands on the spot, several stand around
it. `at=` works on `ally`, `reinforce` and `protect` lines too. A spot more
than 300 metres from you is ignored (the wave then comes to you), so a
mission that runs somewhere else than planned still works.

Some names in `enemies.md` are the game's own words for its beasts: `Warg`
is a caragor, `Troll` a graug, `Goblin` a ghul, `FellBeast` a drake. What an
enemy looks like may have to be loaded first, so a beast can appear a few
seconds after the orcs of the same wave.

Instead of a name you can write `captain`:

    wave captain x2 after=10

That calls real captains of the army of the region you are in, the strongest
first, with their names, traits and levels. Only captains who are free come:
alive, not on a mission, not already in the world. If the region has fewer
than you ask for, fewer come, so give such a mission a `count` it can reach
without them. They are the game's real captains: what happens to them in the
fight stays.

You can say which captain:

    wave captain name=Skoth
    wave captain x2 level=30-45
    ally captain level=60

`name=` takes the captain whose name holds that text. Capitals do not
matter; write `_` for a space. `level=30-45` takes captains of those
levels, `level=60` those of level 60 and up. When nobody fits, nobody comes.

### ally

    ally Gondorian_Soldier x4
    ally Warg_Tamed x2 after=10
    ally captain x3

An `ally` line reads like a `wave` line, but these fighters are on your
side. They appear close to you and are not counted. Use the names of
friendly characters: the Gondor soldiers, the tamed beasts (`Warg_Tamed`,
`Troll_Tame`, `Goblin_Tame`). `ally captain` calls your own captains of the
region. An ally that waits for kills (`after=`) has to stand below the waves
that bring those kills.

With allies in the fight, use `rule Kill_AnyEnemy`: it counts every enemy
that dies, not only the ones you kill yourself.

### reinforce

    reinforce Gondorian_Soldier x6
    reinforce Warg_Tamed x3
    reinforce captain x2

A `reinforce` line is a group on your side that waits until you call it.
Press F11 while the mission runs, or pick "Call reinforcements" in the
Custom Missions menu. Each call brings one line, from the top of the file
down, so three lines are three calls. The fighters appear close to you and
are not counted, like allies. There is no `after=`: you decide when. In a
mission with stages a `reinforce` line belongs to its stage: what you did
not call is gone when the stage ends.

### protect

    protect Gondorian_Captain
    protect Gondorian_Soldier x2 at=18400,3863,36500

Fighters on your side who have to live. They appear at the start, like
allies. When one of them dies the mission fails. They count as dead too
when the game takes them out of the world, so keep them near you.

### stage and survive

A mission can have up to five stages. Each has its own goal on screen and
its own fighters, and the next one starts when the goal is reached:

    name       The Gate
    objective  Clear the gate
    wave       Orc_Infantry x4

    stage
    objective  Hold out for a minute
    survive    60
    wave       Orc_Archer x3

    stage
    objective  Kill their captain
    rule       Kill_EnemyCaptain
    count      1
    wave       captain

Everything above the first `stage` line is stage one. After a `stage` line
come that stage's `objective` (needed), its `count` and `rule`, and its
`wave`, `ally`, `reinforce` and `protect` lines. `after=` counts the kills
of its own stage. Keys of the whole mission (`name`, `desc`, `time`,
`leave`, `radius`, the rewards, the marker) go anywhere, once.

`survive 60` makes a stage a time to live through: after 60 seconds its
goal is done. Such a stage has no `count`, and its waves no `after=`.

The mission is won when the last stage is.

Stages work on a `host` too. Stage one is then the game's own first goal
(the outpost's "kill so many"), with your text, count and rule. When it is
done the game brings its chief, as it always does, and your next stage
starts at the same time. The mission is won when your last stage is done
and the chief is dead, in either order.

### count and rule

Without `count`, the mission ends when every enemy of every wave is counted.
That works up to 255 enemies in total. 255 is as far as the game counts for
one objective, so `count` stops there too.

With `count`, it ends at that number. The counter does not care where an
enemy comes from: an Uruk who was standing there before the mission counts
too. So in a busy camp a mission can have a `count` and no `wave` at all.

`rule` changes what counts. Without it every enemy you kill counts.
`rule PlayerKill_AllStealthKills` counts stealth kills only, for example.
`rules.md` has all the names.

### reward

    reward mirian 1500
    reward item PC_Mirian_Comb_TribeBattle

An item is named the way the game names it inside. The game has several
thousand items, so there is no list here. `PC_Mirian_Comb_TribeBattle` is one
of the game's own Mirian rewards.

## Give it a place in the world

Every mission is in the pause menu. A `marker` line also gives it a quest
marker in the world, the same blue beam the game's own missions start from:

    marker desert -1194 5435 34720

Walk into the marker and the mission starts. To start it again, step out of
the marker and back in. While a mission runs the markers are gone, and they
come back when it ends. Without a `marker` line a mission starts from the
pause menu only.

The region map does not show these markers yet. You have to know where one
stands, or look for the beam. That is why every mission is in the pause menu
too.

The first word is the region, and the marker is there in that region only.
The game's names for the regions are `desert`, `island`, `MtnPass`,
`snowMtn`, `volcano`, `MinasIthil` and `Gondor`. Capitals do not matter.
The three numbers are the spot, in centimetres. The middle one is the
height. You don't work them out yourself:

1. In the game, stand where the marker should be.
2. Open the pause menu, pick CUSTOM MISSIONS, then "Log my position".
3. Open `SoWCustomMissionFramework.log`, next to the DLL. Near the end is a
   line like `where you stand: marker desert -1194 5435 34720`.
4. Copy it from `marker` on into your mission file.

A position belongs to one place in one region, so the three example missions
have no `marker` line. Add your own the same way.

Instead of numbers you can name one of the game's own missions, and the
marker stands where that one starts: an outpost, a pit, a camp.

    place DE_TribeFight_Slaughter_00

The names are in `hosts.md`, by region. The `places` command (see "Commands
for authors") writes the ones of the region you are in into the log, with
their positions. A mission has a
`marker` or a `place`, not both. In another region the mission is in the
pause menu only.

Picked from the pause menu, a mission with a spot takes you there first.

`icon` picks the look of the marker:

    icon QuestVendetta

Without it the marker is `QuestSide_Blade`. The names are in `icons.md`.
An `icon` line does nothing in a mission that has no `marker`.

## Run it on one of the game's own missions

    host DE_SC_OP1_KillSpearmen

With a `host` line the mission does not happen where you stand. It runs on
a mission the game already has at that place, for example one of the outpost
missions ("kill so many of them and the chief comes out"). The game takes
you there, plays that mission's own start, brings its own enemies and, when
it has one, its captain. Your file changes what it names:

- `name`, `desc` and `objective` replace the mission's texts.
- `count` and `rule` change its first goal. Leave them out and it keeps its
  own.
- `reward item` replaces its item reward, `reward mirian` is paid on top.
- `wave` and `ally` lines add fighters of your own around you. They are not
  needed: the host brings its own. A wave may wait (`after=`) for more kills
  than your own waves add up to, because the host's enemies count too.

The names are in `hosts.md`, by region; the `places` command lists the ones
of the region you are in.
The outpost missions are called `<region>_SC_OP<number>_...`. When the host
you name belongs to another region, the framework picks a mission of the
same kind in the region you are in, at random, and says in the log which.

Players can also pick the host themselves. The Custom Missions screen has a
Hosts tab with the outpost and fort missions of the region they are in.
What they pick there is used for every mission they start, also for one
without a `host` line (it keeps its own count and rule) and for one with
stages, until they pick "As the mission file says" or leave the region.

A mission has a `marker`, a `place` or a `host`, not more than one.

## Test it

1. Start the game and load your save.
2. Open the pause menu. A few seconds after the save is loaded it has a new
   entry, CUSTOM MISSIONS, right above the one that quits the game.
3. Pick your mission with a mouse click, Space or Enter.

The screen has tabs along the top. The first, Missions, lists every mission
of the `Missions` folder, sorted by file name. The pane on the right shows
its description, its rewards, how often you finished it and where it runs.
Under the missions are "Call reinforcements" (the same as F11, it also says
how many groups are left), "Abandon mission", which fails the mission that
is running, and "Log my position". Then comes a tab for every pack, and
last the Hosts tab.

A mission you win ends with the game's own ending screen. Close it with
Space.

You can check a file without the game. `MissionCheck.exe` (it comes with
the framework's releases, and builds from `tools/MissionCheck.cpp`) reads
mission files the way the framework does:

    MissionCheck.exe my.mission

It says `fine`, or lists the mistakes. The names of enemies, rules and
items are only checked in the game.

`docs/template.mission.txt` has every key with a short note, to copy from.

While a mission runs, the goal is on screen with its counter, like
`0 / 3 Kill the three Uruks`. A mission ends when the count is reached, when
`time` runs out, when you walk further than `leave`, or when you give up:
with "Abandon mission", or with the game's own "Leave mission" entry that
the pause menu shows during a mission. If you die, the mission ends too, and
nothing is paid. Enemies that are still alive walk off once you don't see
them.

You don't restart the game after a change. While no mission is running, the
framework looks at the `Missions` folder every 2 seconds. Save the file, and
the menu and the markers follow.

A file with mistakes is still in the list, with its first error next to it.
All errors are in `SoWCustomMissionFramework.log`, next to the DLL. Each one
says which line is wrong and why:

    line 7: a wave has from 1 to 50 enemies, not 'x90'

The names of enemies, rules, items and the icon are checked against the game
too. A typo there reads like `the game has no enemy called Orc_Infantery`.

A mission does not start while another quest of the game is running. Finish
or leave that one first.

### Commands for authors

For quick tests there is a command file. Make a text file called
`SoWCustomMissionFramework.cmd.txt` next to the DLL, with one command a line.
The framework reads it within half a second and deletes it. What a command
has to say goes into the log.

| Command | What it does |
|---|---|
| `start first-blood.mission` | Starts that mission where you stand. |
| `fail` | The same as "Abandon mission". |
| `reinforce` | The same as F11: calls the next `reinforce` group. |
| `status` | The state of the running mission, and where you stand. |
| `list AI/Templates` | Writes the names of one of the game's lists into the log. `Quest/AutoObjectives` and `Interface/NavMarkerTypes` are the lists behind `rules.md` and `icons.md`. |
| `icon QuestVendetta` | Puts a marker of that kind where you stand, to look at it. It stays until you leave the region. |
| `places` | Writes the names for `place` into the log: where the game's own missions start in this region. |

## Packs

Put several missions into a folder inside `Missions` and they are a pack:

    x64\plugins\Missions\The Long Night\1-the-gate.mission
    x64\plugins\Missions\The Long Night\2-the-keep.mission

The pack gets its own tab in the Custom Missions screen, named like the
folder. Folders inside a pack's folder are not read.

A mission can wait for another one:

    requires 1-the-gate.mission

It is listed as `[Locked]` and does not start until that mission was
finished once. The name is the other mission's file name; it is looked for
in the same pack first. `once` on a line of its own gives the rewards the
first time only. `author Your Name` puts your name into the description.

Which missions a player finished is kept in
`SoWCustomMissionFramework.progress.txt` next to the DLL, one line a
mission. Delete the file to start over.

## Settings

A player can put a file called `SoWCustomMissionFramework.ini` next to the
DLL. It is read while the game runs:

    reinforce_key H      # F1 to F12, a letter, a digit, or none. Normally F11
    hosts all            # outposts (normal) or all: what the Hosts tab lists

`hosts all` lists every mission of the game that has a place in the region,
not only outposts and forts. Most of those were never tried as hosts.

## Share it

Send the file. Whoever has the framework drops it into their own `Missions`
folder, and that's all.
