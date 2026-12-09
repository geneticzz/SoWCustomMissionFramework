# How the framework works inside

Notes for people who change the framework. Mission authors need
`mission-format.md` only. Addresses are offsets in the Steam build
(image base `0x140000000`); the DLL finds each by a byte pattern
(`src/AddressPatterns.inc`), so it does not depend on them staying put.

## The parts

| File | What it does |
|---|---|
| `dllmain.cpp` | Reads the mission files, keeps menu and markers in step with them, starts what was picked. Also the command file. |
| `MissionFile.h` | The `.mission` reader. No game calls, so the tests run it. |
| `Mission.cpp` | Runs one mission as a quest of the game. |
| `Markers.cpp` | The markers in the world and the walk-in start. |
| `PauseMenu.cpp` | The CUSTOM MISSIONS entry and its screen. |
| `World.cpp` | Player, region, enemies, Mirian, engine objects. |
| `GameDb.cpp`, `Records.h` | The game's database: lists and records by name, record copies and edits. |
| `Strings.cpp` | Our own texts in the game's string table. |
| `GameThread.cpp` | A call on the game's own thread. |
| `Game.cpp`, `PatternScan.h` | Addresses by pattern, safe reads, the log. |

Everything that touches game state runs on the game's thread.

## What a mission is in the game

- A mission runs as a real quest. The game cannot register new quest records
  (its quest manager indexes records by their position in `Quest/Quests`), so
  the framework rewrites one the game ships but never uses, `DEBUGTEST`, and
  its objective `DEBUGTEST_OBJ`, in memory, and puts them back afterwards.
- The quest object is made by the engine when a mission starts and removed
  when it ends. A quest object left bound to an available record would be
  started again by the game's own quest evaluation.
- Never borrow a stock quest object: its own script runs inside the mission.
- One quest at a time: a mission does not start while another quest is active.

## Game facts the code relies on

Root and managers:

| What | Where |
|---|---|
| systems root | `*(base + 0x26FFAA8)` |
| quest manager | `*(root + 0x6C60)` |
| quest table | manager `+24`: entries, `+32` count, `+40` the `Quest/Quests` list |
| table entry | 64 bytes: `+0` record, `+40` quest object, `+52` eleven saved bytes |
| region | `*(*(root + 0x6C68) + 432)`: the record of the region the player is in |
| world manager | `*(base + 0x26FFAB0)`; `+3928` object set for run-time objects; `+0xF58` spawn context |
| engine server | `*(base + 0x26FF058)`; virtual `+88` GetClass(name), `+64` CreateObject(params) |
| player | `*(*(base + 0x26FFA98) + 0x888)`; position `+0xAC` (x, y up, z; centimetres) |

Game database: a list (category) is 88 bytes: `+0` name, `+0x28` record
count, `+0x38` records (40 bytes each: `+8` descriptors, `+16` values, `+24`
its list, `+32` name), `+80` name hash. The lists sit in one array sorted by
hash. The framework starts from the `Quest/Quests` list (quest table `+40`)
and walks that array to find other lists by name. The running game has 2742
lists.

Quest object (`Quest`, vtable `0x1F9DFE0`): `+296` state, `+300` pending
state or -1, `+600` record, `+392` objectives (`+8` first entry; 64-byte
entries, `+28` progress). Remove from world = virtual `+216`. The progress
is one byte, so a mission counts to 255 at most.

States seen for a mission:

- completed: 3, 4, 13 to 16, 17 (Active), 19, 20, 25, 0
- failed by `FailQuest`, left through the game's own pause entry, or ended
  by the player's death: 17, 19, 25, 0. State 21 never shows, so the
  framework remembers why it asked for a fail.

Functions the framework calls:

| Address | Call |
|---|---|
| `0x4FA558` | quest object of a record (record) |
| `0x19F060C` | ActivateBypassTrigger(quest): starts an Inactive quest |
| `0x7D3B84` | DisplayObjective(quest, objective record, visible) |
| `0x19F2CE8`, `0x19F10C4` | FailQuest(quest), Cancel(quest) |
| `0x103508` | the active quest, or 0 |
| `0x43DAA0` | init of the engine's create parameters |
| `0x1036D0` | spawn request (context, tag, transform, AI template record, 1, 1, 0, owner 0, 0) -> handle |
| `0x2749B0` | NPC of a spawn handle (handle, 0) |
| `0x1A8BC08` | despawn once out of sight (npc, 0, 0, 0) |
| `0x1BCAF30`, `0x36A17C`, `0x189353C` | Mirian: stat of the purse, its record, redraw of the counter |

Create parameters: `+4` position, `+64` class, `+360` object name (inline
text), `+408` property record, `+416` object set (required). The property
record holds what the class reads when it is created: for a `Quest` the
string `QuestRecord` (the quest record's name; the engine then binds the
quest by itself), for a `NavMarker` the string `Type`.

Spawn transform: `{float x, y, z; u32 0; u64 1058642330; u32 1061997773}`.
The enemy entry is a record of the list `AI/Templates`. An NPC is alive when
`*(npc + 0x26A8)` is its health part, `*(health + 40) == npc` and the byte at
`health + 1184` is 0.

Record rewrites for a mission: quest type (property hash `0x9E810EAA`) =
`Quest/Types:TribeFight`; quest and objective name (hash `0x87B8EE23`) and
the quest's `Description`, `StartPointDescription`, `ShortDescription` = our
text keys; objective `AutoObjective` = a `Quest/AutoObjectives` record,
`CompleteProgress` = the count; quest `ItemRewards` = records of
`Inventory/Items`, which the game hands out itself at completion. Texts are
served by a hook on the string table: vtable `0x2008F70` slot `+0x48` =
GetString(self, id, key), stock function `0x472010`, id = the game's name
hash of the key.

Mirian: the purse is `*(player + 9032)`. `0x1BCAF30(purse)` gives its
currency stat, `0x36A17C(purse, stat)` the stat's record, whose `+32` is the
count.

Game thread: the engine's event runner thunk `0x1015560` (a 5-byte jump to
`0x10154D0`, one caller). The framework points that jump at its own stub,
which calls the framework and then goes on to where the jump pointed before.
Other mods hook the same thunk; a watchdog puts the redirect back when it is
gone.

After a mission: restore both records, write the eleven saved bytes of the
quest table entry back (completion marks would otherwise be saved), remove
the quest object, send leftover enemies away.

## Pause menu

The entry and its screen are copies of the game's own menu records, the way
the Options screen is built: a button (`ComponentButton:Display_Gamma`) and
its label record per item, the Gameplay tab, its two trees and the Options
layer. The pause menu's list is `MenuTreeBase:MinorSelection`; its
`BaseNodes` gets our entry (a copy of `GenericAction:Root_Options`) in front
of the last one. The label's `PaneImage` and the button's `PaneBundle` are
cleared, or the help pane shows the brightness test picture.

Menu manager: `*(*(base + 0x26FFB08) + 80)`; `+0x560` how many layers are
up; `0x31A560` pops the top one.

A press: the button class (`CUITreeNodeComponentButtonData`, vtable
`0x1F8B420`) has HandleInput in slot 10, and the framework swaps that slot.
A node holds its record at `+40`. The input it is offered has at `+0` what
it is and at `+4` the key or button that made it, numbered like the
`Device` of the game's button records (32 Space, 13 Return, 40 Down, 2010
gamepad A).

- A mouse click arrives as kind 32, and that is the only thing the game's
  own handler takes.
- A confirm key arrives as its own kind (Space was 145, Return 376) and the
  game's handler turns it down. The screen then pushes the button's
  `LayerToPush` by itself. Our buttons have none, so the hook also takes the
  keys of the game's confirm command, `Profile/Commands:MenuEnter`: it reads
  their `Device` numbers from that record's `PCKeyboard` and `PCGamepad`
  lists.

A press gets the game's pulse (`0x46F804`) and click sound (`0x7459AC`).

While a quest runs, the pause menu has one more entry of the game's own
("Leave mission"), so entries below it sit one row lower.

Another mod may hook the same string table slot and only go in over the
game's untouched function. So the framework waits 8 seconds after a save is
loaded before it touches the menu, and after that it only puts its string
hook back when the slot holds the game's own function again.

## Markers

A marker is an engine object of the class `NavMarker` (class definition
`0x26750A8`, vtable `0x1DC04B8`, 0x558 bytes), made like the quest object.
When it is created it reads three properties: `Type` (a record name of
`Interface/NavMarkerTypes`, `Waypoint` when missing), `TargetInitiallyOn`
(on when missing) and `FOWUnlock`. For `QuestSide_Blade` the result is the
quest-start beam in the world.

The framework makes one per mission that names the current region, as soon
as the world has its player, takes them out while a mission runs and makes
them again afterwards. A new player object or another region record means a
new world: the old markers went with it. Markers are not written into the
save (checked: quit to the main menu and continue).

The region map does not show them. What was tried, without any icon
appearing:

- the engine's own switch, `NavMarker:DisplayMapTarget` (native
  `0x109B00(object + 288, 1)`),
- forcing the marker's byte `+1048`, which the game's "show on map" test
  (`0x109ECC`) accepts by itself,
- seven marker types with a map target of their own (quest, vendetta,
  conquest, tribe, objective, user waypoint),
- making the markers while the region loads and long after.

Open questions for whoever picks this up: the same test also wants the
byte `+1047`, which `0x1CD0C8` sets from a HUD state match, and stock quest
markers belong to a `QuestTrigger` object (class definition `0x26748D0`)
with a quest record behind it.

## Addresses

`src/AddressPatterns.inc` has one row per address: the Steam address, a byte
pattern, and where in the match the address is. `PatternScan.h` explains the
row kinds. The patterns are searched in a second mapping of the game's file,
not in the running code, because other mods may already have written their
hooks into that.

The rows are made with the author's IDA-based tooling, which is not part of
this repository, and were checked against the Steam and the GOG exe. A new
address in the sources needs its row first; the `AddressPatterns` test
(`tools/check_addresses.py`) fails until it has one. With no row the DLL
uses the Steam address in the Steam build and switches the feature off in
any other.

## Saves

The game loads its save through Steam's remote storage. Never copy save
files into Steam's `userdata` folder while Steam runs: the game then reads a
cut-off file and writes a fresh profile over the save.
