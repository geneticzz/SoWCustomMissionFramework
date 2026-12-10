# Changelog

## Unreleased

New keys for mission files (docs/mission-format.md):

- `reinforce`: a group on your side that comes when you call it. F11 while
  the mission runs, or "Call reinforcements" in the Custom Missions menu.
  Each call brings the next `reinforce` line of the mission file.
- `stage`: a mission can have up to five stages. Each has its own goal on
  screen, its own count and rule and its own fighters. The next one starts
  when the goal is reached.
- `survive`: a stage that is a time to live through.
- `protect`: fighters on your side who have to live, or the mission fails.
- `at=x,y,z` on a wave: it appears at that spot, not around you.
- `name=` and `level=` on a `captain` wave: which captain comes.
- `bonus time 120 mirian 500`: extra Mirian for a fast finish.
- `requires`, `once`, `author`: a mission that stays locked until another
  is finished, rewards the first time only, and your name in the menu.

The Custom Missions screen:

- It has tabs now. A folder inside `Missions` is a pack with a tab of its
  own.
- The Hosts tab lists the outpost and fort missions of the region you are
  in. Pick one and every mission you start runs there, until you pick "As
  the mission file says" or leave the region.
- It shows how often you finished a mission. That is kept in
  `SoWCustomMissionFramework.progress.txt`.
- A mission with stages runs on a host too, the picked one or its own
  `host` line: stage one is the game's first goal, the later stages are
  added to the game's mission as goals of their own.

Other changes:

- A mission of your own ends with the game's ending screen, with the
  mission's icon on it. Close it with Space.
- In a hosted mission the goal that tells you to defeat the chief has his
  name, and the first goal your text and count.
- `SoWCustomMissionFramework.ini` next to the DLL: `reinforce_key` and
  `hosts`.
- `MissionCheck.exe` checks mission files without the game.
- `docs/template.mission.txt`: every key, to copy from. New example
  `missions/the-gate.mission`, three stages.
- New command `reinforce`, the same as F11. `start` takes a pack's mission
  as `pack/file.mission`.

## 0.2-Alpha

New keys for mission files (docs/mission-format.md):

- `ally`: fighters on your side. Gondor soldiers, tamed beasts, a friendly
  Olog. They stand close to you and are not counted.
- `captain` as a name: `wave captain x2` calls real captains of the region's
  army, `ally captain x3` your own. They come with their names, traits and
  levels, and what happens to them in the fight stays.
- `host`: the mission runs on one of the game's own missions, for example an
  outpost mission. You are taken there, the game's mission starts, brings its
  garrison and, after the kills, its chief. Your file changes the texts, the
  count, the rule and the reward, and can add waves and allies. A host from
  another region is replaced by a mission of the same kind where you are.
- `place`: the marker stands where one of the game's own missions starts.

Other changes:

- Beasts and special characters work as enemies and allies: what they look
  like is loaded before they are put into the world.
- Picked from the pause menu, a mission with a spot takes you there first.
- A fighter the game refuses at one spot is tried again closer to you.
- With the framework installed the game's limit of ambient characters is 255
  instead of 24. A mod that already keeps it at 200 or more is left alone.
- `rule Kill_AnyEnemy` is the rule to use with allies: every enemy that falls
  counts.
- New command `places`: the names for `place` and `host` in the region you
  are in. docs/hosts.md has them all, by region.
- Two new example missions: `mayhem.mission` (hosted on an outpost mission)
  and `mayhem-field.mission` (in the open field).
- A mission that ends without being completed says why: time, distance,
  abandoned.

Seen working in the game: allies, tamed and wild beasts, Ologs, captains on
both sides, the hosted outpost mission starting, its garrison and its chief.

Built and not tried in the game yet: the mission's own text on a hosted
mission's first goal, the chief's name in the goal that follows, the ending
screen, the 255 limit without another mod raising it.

Still missing: an introduction scene for captains a `wave` brings, and the
markers on the region map.

## 0.1-Alpha

First release: missions from `.mission` text files, the CUSTOM MISSIONS entry
in the pause menu, markers in the world, waves, time and distance limits,
Mirian and item rewards.
