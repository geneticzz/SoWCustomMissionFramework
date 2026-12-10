# SoW Custom Mission Framework

Custom missions for Middle-earth: Shadow of War. A mission is one small text
file. Drop it into a folder and it's in the game, with its own goal on
screen, its own enemies, a kill counter and rewards. You can write one in
Notepad and send it to a friend.

The framework is the part everybody needs: one DLL that reads the mission
files and runs them through the game's own quest system.

Version 0.3-Alpha. What changed is in [CHANGELOG.md](CHANGELOG.md).

## What you need

- Shadow of War on PC. It was made and tested on the Steam version, 1.21.
- A DLL loader that loads DLLs from the game's `x64\plugins` folder, such as
  "Shadow of War DLL Loader" on Nexus Mods.

## Install

1. Get `SoWCustomMissionFramework.dll` from the
   [releases](https://github.com/geneticzz/SoWCustomMissionFramework/releases)
   and put it into `<game>\x64\plugins\`. `MissionCheck.exe` next to it is
   for people who write missions: it checks a mission file without the
   game. The game does not need it.
2. Make a folder `<game>\x64\plugins\Missions\` and put mission files in it.
   The files in `missions` here are a start.
3. Start the game and load your save.

## Play a mission

Open the pause menu. A few seconds after your save is loaded it has a new
entry, CUSTOM MISSIONS, right above the one that quits the game. Pick a
mission with a mouse click, Space or Enter.

The mission starts where you stand. Its goal and counter show up on screen,
the enemies appear around you, and the game counts your kills. Reach the
count and you get the rewards.

A mission can also have a marker in the world, the blue beam the game's own
missions start from. Walk into it and the mission starts.

A mission can hold reinforcements back for you. Press F11 to call the next
group to your side, or pick "Call reinforcements" in the same menu.

To give up, pick "Abandon mission" in the same menu, or the game's own
"Leave mission" entry.

## Write your own

This is a whole mission:

    name       First Blood
    objective  Kill the three Uruks
    wave       Orc_Infantry x3

Save it as `<game>\x64\plugins\Missions\first-blood.mission`. The game does
not need a restart: the menu picks the file up within two seconds.

There is more: several waves that wait for your progress, allies and
reinforcements you call, real captains, missions in several stages, someone
to protect, a time to live through, a time limit, Mirian and item rewards,
a marker in the world, missions that run on one of the game's outposts, and
packs of missions that unlock one after the other.

- [docs/mission-format.md](docs/mission-format.md): the guide, with every key.
- [docs/template.mission.txt](docs/template.mission.txt): every key with a
  short note, to copy from.
- [docs/enemies.md](docs/enemies.md): the names of the enemies.
- [docs/rules.md](docs/rules.md): the counting rules.
- [docs/icons.md](docs/icons.md): the looks a marker can have.
- [docs/hosts.md](docs/hosts.md): the game's own missions by region, to run a
  mission on (`host`) or to start it at (`place`).

## Share a mission

Send the file. Whoever has the framework drops it into their own `Missions`
folder.

## What works and what does not yet

Seen working in the game:

- The pause menu entry and its screen, with mouse, Space and Enter.
- The goal on screen with the mission's own text, kills counted by the game,
  missions that complete, fail on time or distance, and get abandoned.
- Mirian and item rewards.
- Markers in the world, and starting a mission by walking into one.
- Changing a mission file while the game runs.
- Running next to another mod that adds its own pause menu entries.

New in 0.2-Alpha, and seen in the game:

- Allies at your side, tamed beasts, Ologs, caragors, ghuls and graugs as
  enemies, real captains of the region on both sides.
- A mission hosted on an outpost mission: you are taken there, the game's
  own mission starts and brings its garrison, and a captain of the region
  comes out as its chief.
- More characters at once. The game lets 24 of its ambient characters live
  at a time. With the framework installed that limit is 255, the most the
  game's own settings take, all the time. The game has 200 slots for them;
  what it does past 200 is not tried. A mod that already set the limit to
  200 or more is left alone.

New in 0.3-Alpha, and seen in the game:

- Reinforcements you call with F11 or from the menu.
- Missions in stages: one goal after the other, each with its own fighters,
  and stages that are a time to live through.
- `protect`: the mission fails when the one you guard dies.
- Waves at a spot of your choice, captains picked by name or level.
- The game's own ending screen when you win, closed with Space.
- Tabs in the Custom Missions screen: a tab for every pack of missions,
  locked missions that open when another one is finished, and a Hosts tab
  where you pick the outpost your missions run on.
- In a hosted mission: your own text and count on the first goal, and the
  chief's name in the goal that tells you to defeat him.
- A settings file for the reinforcement key.

Not there yet, or not tried:

- A hosted mission was started, played, abandoned and (by a player) won,
  but its ending was not looked at since the last changes.
- A mission with stages on a host (stage one on the game's own goal, the
  others added to the game's mission) is built and not tried yet.
- The Hosts tab lists the fort's missions too. Of those only
  `DE_DT_Challenge_00` was run, the others not.
- The limit of 255 characters is not tried without another mod that
  already raises it.
- The region map does not show the markers. You find them by the beam.
- No dialogue, no cutscenes, no scripts of your own.
- One mission at a time, and none while another quest of the game runs.
- Gamepad: the confirm button is wired like Space and Enter, but nobody
  tried it.
- GOG: the framework finds the game's functions by byte patterns, and those
  were checked against the GOG exe file. Nobody played it there yet.
- Markers were only tried in one region.

The framework itself writes nothing into your save. The quest it borrows is
put back as it was when the mission ends, and its markers are gone after a
reload until it places them again. What you do in the fight counts like
anywhere else in the game: kills, deaths and rewards.

## When something goes wrong

Look into `<game>\x64\plugins\SoWCustomMissionFramework.log`. Its first lines
say whether the game's functions were found (`addresses found by pattern:
27 of 27`) and how many mission files were read. A file with a mistake is
named there with the line that is wrong. The mission is also still in the
menu, with its first error next to it.

## Build it yourself

You need CMake and Visual Studio's C++ compiler, 64 bit.

    cmake -S . -B build -A x64
    cmake --build build --config Release
    ctest --test-dir build -C Release

The DLL is `build\Release\SoWCustomMissionFramework.dll`. The three tests
check the mission file reader, the pause menu screen against a fake game,
and that every game address in the sources has its byte pattern (that one
needs Python).

How the framework works inside is in
[docs/internals.md](docs/internals.md).
