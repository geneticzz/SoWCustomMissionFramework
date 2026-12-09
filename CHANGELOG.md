# Changelog

## Unreleased

- `reinforce`: a group on your side that comes when you call it. F11 while
  the mission runs, or "Call reinforcements" in the Custom Missions menu.
  Each call brings the next `reinforce` line of the mission file.
- New command `reinforce`, the same as F11.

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
