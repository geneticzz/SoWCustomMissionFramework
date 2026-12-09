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
- Each key goes in once. Only `wave` and `reward item` can be repeated.

## The keys

| Key | What it is | Limits |
|---|---|---|
| `name` | The mission's title. Needed. | |
| `objective` | The goal the game shows on screen while you play. Needed. | |
| `desc` | A longer description. | |
| `wave` | A group of enemies. See below. | 1 to 50 enemies, 20 waves |
| `count` | How many kills end the mission. | 1 to 255 |
| `rule` | What counts as a kill. | a name from `rules.md` |
| `time` | Time limit in seconds. The mission fails when it runs out. | up to 3600 |
| `leave` | How far you may walk from where you started, in centimetres. Further, and the mission fails. | 500 to 100000 |
| `radius` | How far from you the enemies appear, in centimetres. | 100 to 5000, normally 600 |
| `reward mirian` | Mirian paid when you win. | up to 1000000 |
| `reward item` | An item handed out when you win. | 10 items |
| `marker` | Gives the mission a quest marker in the world: a region and a spot in it. See below. | |
| `icon` | The look of the marker. | a name from `icons.md`, normally `QuestSide_Blade` |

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

Enemies appear on a ring around you. `radius` sets its size.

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

`icon` picks the look of the marker:

    icon QuestVendetta

Without it the marker is `QuestSide_Blade`. The names are in `icons.md`.
An `icon` line does nothing in a mission that has no `marker`.

## Test it

1. Start the game and load your save.
2. Open the pause menu. A few seconds after the save is loaded it has a new
   entry, CUSTOM MISSIONS, right above the one that quits the game.
3. Pick your mission with a mouse click, Space or Enter.

The screen lists every mission, sorted by file name. The pane on the right
shows its description, its Mirian reward and the region of its marker. Under
the missions are "Abandon mission", which fails the mission that is running,
and "Log my position".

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
| `status` | The state of the running mission, and where you stand. |
| `list AI/Templates` | Writes the names of one of the game's lists into the log. `Quest/AutoObjectives` and `Interface/NavMarkerTypes` are the lists behind `rules.md` and `icons.md`. |
| `icon QuestVendetta` | Puts a marker of that kind where you stand, to look at it. It stays until you leave the region. |

## Share it

Send the file. Whoever has the framework drops it into their own `Missions`
folder, and that's all.
