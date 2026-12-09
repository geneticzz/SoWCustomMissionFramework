# Hosts and places

These are the game's own missions, by region. A `host` line runs your mission on one of them: at its
place, with its start and its own enemies. A `place` line only puts your mission's marker where that
one starts. Both take a name from this list (`mission-format.md`).

The list is the game's database, 1921 quests in the six regions below. Only one was run as a host so
far: `DE_SC_OP1_KillSpearmen`, an outpost mission in the desert. The outpost and fort missions are
the kind hosts were built for. Everything else is here for `place`, and for trying.

A name only works in its own region. In another region a `host` falls back to a mission of the same
kind there, picked at random, and a `place` gives no marker.

How to read a name: the first letters are the region, `SC_OP3` is outpost 3, `SC_F` or `DT_F` the
fort, and the rest says what has to be killed or done.

## Lithlad (`desert`)

Checked in the running game: 173 of these 303 have a place in the world. The others are versions the
game only makes when it offers them (mostly revenge and vendetta versions), so they are left out here.

### Outpost and fort missions

Kill so many of one kind, then the chief comes out. The kind `host` was made for.

```
DE_DT_Challenge_00              DE_SC_F_TrackDown               DE_SC_OP3_KillSpearmen
DE_SC_F_BaitCaragors            DE_SC_F_Trap                    DE_SC_OP3_RangedKillEnemies
DE_SC_F_BrandSupporters         DE_SC_OP1_KillArchers           DE_SC_OP3_RapidStealth
DE_SC_F_Explosions              DE_SC_OP1_KillBerserkers        DE_SC_OP3_SustainedAlarm
DE_SC_F_GraugDoor               DE_SC_OP1_KillDefenders         DE_SC_OP3_TerrifyEnemies
DE_SC_F_Grond                   DE_SC_OP1_KillOlogs             DE_SC_OP4_KillArchers
DE_SC_F_KillArchers             DE_SC_OP1_KillSpearmen          DE_SC_OP4_KillBerserkers
DE_SC_F_KillBerserkers          DE_SC_OP1_RangedKillEnemies     DE_SC_OP4_KillDefenders
DE_SC_F_KillCaragors            DE_SC_OP1_RapidStealth          DE_SC_OP4_KillOlogs
DE_SC_F_KillDefenders           DE_SC_OP1_SustainedAlarm        DE_SC_OP4_KillSpearmen
DE_SC_F_KillOlogs               DE_SC_OP1_TerrifyEnemies        DE_SC_OP4_RangedKillEnemies
DE_SC_F_KillSpearmen            DE_SC_OP2_KillArchers           DE_SC_OP4_RapidStealth
DE_SC_F_KillSupporters          DE_SC_OP2_KillBerserkers        DE_SC_OP4_SustainedAlarm
DE_SC_F_KillsWithoutAlarm       DE_SC_OP2_KillDefenders         DE_SC_OP4_TerrifyEnemies
DE_SC_F_MatchOverlord           DE_SC_OP2_KillOlogs             DE_SC_OP5_KillArchers
DE_SC_F_MountedKillsCaragor     DE_SC_OP2_KillSpearmen          DE_SC_OP5_KillBerserkers
DE_SC_F_MountedKillsGraugapult  DE_SC_OP2_RangedKillEnemies     DE_SC_OP5_KillDefenders
DE_SC_F_PoisonGrog              DE_SC_OP2_RapidStealth          DE_SC_OP5_KillOlogs
DE_SC_F_RaiseArmy               DE_SC_OP2_SustainedAlarm        DE_SC_OP5_KillSpearmen
DE_SC_F_RangedKills             DE_SC_OP2_TerrifyEnemies        DE_SC_OP5_RangedKillEnemies
DE_SC_F_RapidStealth            DE_SC_OP3_KillArchers           DE_SC_OP5_RapidStealth
DE_SC_F_ReleaseCaragors         DE_SC_OP3_KillBerserkers        DE_SC_OP5_SustainedAlarm
DE_SC_F_StealthKills            DE_SC_OP3_KillDefenders         DE_SC_OP5_TerrifyEnemies
DE_SC_F_SustainedAlarm          DE_SC_OP3_KillOlogs
```

### Nemesis missions

Executions, feasts, duels, trials, raids and the like between captains.

```
DE_BeastHunt_00         DE_Execution_02         DE_Rescue_00
DE_BeastHunt_01         DE_Feast_00             DE_Rescue_01
DE_BeastHunt_02         DE_Feast_01             DE_Rescue_02
DE_CampRaid_00          DE_Feast_02             DE_SpyGuardBetrayal_00
DE_CampRaid_01          DE_GraugHeist_00        DE_SpyGuardBetrayal_01
DE_CampRaid_02          DE_GraugHeist_01        DE_SpyGuardBetrayal_02
DE_Chase_00             DE_Invasion_00          DE_SpyGuardBetrayal_03
DE_Chase_01             DE_Invasion_01          DE_SpyGuardBetrayal_04
DE_Chase_02             DE_Raid_Caragors_00     DE_SpyGuardBetrayal_05
DE_DarkHunt_00          DE_Raid_Caragors_01     DE_Trial_Caragor_00
DE_DarkHunt_01          DE_Raid_Caragors_02     DE_Trial_Caragor_01
DE_DarkHunt_02          DE_Raid_Checkpoint_00   DE_Trial_Caragor_02
DE_Duel_00              DE_Raid_Checkpoint_01   DE_Trial_Ghuls_00
DE_Duel_01              DE_Raid_Checkpoint_02   DE_Trial_Ghuls_01
DE_Duel_02              DE_Raid_Supplies_00     DE_Trial_Ghuls_02
DE_Execution_00         DE_Raid_Supplies_01     DE_Trial_Graug_00
DE_Execution_01         DE_Raid_Supplies_02     DE_Trial_Graug_01
```

### Hunting missions

```
DE_Camp_00              DE_Drills_02            DE_Guard_Checkpoint_01
DE_Camp_01              DE_Execution1_00        DE_Guard_Checkpoint_02
DE_Camp_02              DE_Execution1_01        DE_Guard_Supplies_00
DE_Caravan1_00          DE_Execution1_02        DE_Guard_Supplies_01
DE_Caravan1_01          DE_FeastSingle_00       DE_Guard_Supplies_02
DE_Caravan1_02          DE_FeastSingle_01       DE_Guard_WarCouncil_00
DE_Chase1_00            DE_FeastSingle_02       DE_Guard_WarCouncil_01
DE_Chase1_01            DE_Guard_Caragors_00    DE_Guard_WarCouncil_02
DE_Chase1_02            DE_Guard_Caragors_01    DE_Lumberjacks_00
DE_Drills_00            DE_Guard_Caragors_02    DE_Lumberjacks_01
DE_Drills_01            DE_Guard_Checkpoint_00  DE_Lumberjacks_02
```

### Online vendetta starts

```
DE_Vendetta_00  DE_Vendetta_02  DE_Vendetta_04
DE_Vendetta_01  DE_Vendetta_03
```

### Tribe fights

```
DE_TribeBat_Outlaw_00       DE_TribeFight_Outlaw_01     DE_TribeFight_Slaughter_01
DE_TribeBat_Slaughter_00    DE_TribeFight_Outlaw_02     DE_TribeFight_Slaughter_02
DE_TribeFight_Outlaw_00     DE_TribeFight_Slaughter_00
```

### Fight pits

```
DE_Gauntlet   DE_Gauntlet2  DE_Gauntlet3
```

### Others

```
DE_Arena        DE_ArenaOnline
```

## Minas Ithil / Minas Morgul (`MinasIthil`)

### Outpost and fort missions

Kill so many of one kind, then the chief comes out. The kind `host` was made for.

```
MI_DT_Challenge_00           MI_SC_OP1_KillArchers        MI_SC_OP3_ReleasePrisoners
MI_DT_SeekOut_00             MI_SC_OP1_KillBerserkers     MI_SC_OP3_StealthKills
MI_OP1_DT_F_KillArchers      MI_SC_OP1_KillDefenders      MI_SC_OP3_SustainedAlarm
MI_OP1_DT_F_KillBerserkers   MI_SC_OP1_KillOlogs          MI_SC_OP4_BaitCaragors
MI_OP1_DT_F_KillDefenders    MI_SC_OP1_KillSpearmen       MI_SC_OP4_BrandSupporters
MI_OP1_DT_F_KillOlogs        MI_SC_OP1_KillSupporters     MI_SC_OP4_KillArchers
MI_OP1_DT_F_KillSpearmen     MI_SC_OP1_KillsWithoutAlarm  MI_SC_OP4_KillBerserkers
MI_OP1_DT_F_RapidStealth     MI_SC_OP1_PoisonGrog         MI_SC_OP4_KillDefenders
MI_OP1_DT_F_SustainedAlarm   MI_SC_OP1_RangedKills        MI_SC_OP4_KillOlogs
MI_OP2_DT_F_KillArchers      MI_SC_OP1_RapidStealth       MI_SC_OP4_KillSpearmen
MI_OP2_DT_F_KillBerserkers   MI_SC_OP1_ReleasePrisoners   MI_SC_OP4_KillSupporters
MI_OP2_DT_F_KillDefenders    MI_SC_OP1_StealthKills       MI_SC_OP4_KillsWithoutAlarm
MI_OP2_DT_F_KillOlogs        MI_SC_OP1_SustainedAlarm     MI_SC_OP4_RangedKills
MI_OP2_DT_F_KillSpearmen     MI_SC_OP2_BrandSupporters    MI_SC_OP4_RapidStealth
MI_OP2_DT_F_RapidStealth     MI_SC_OP2_Explosions         MI_SC_OP4_ReleasePrisoners
MI_OP2_DT_F_SustainedAlarm   MI_SC_OP2_KillArchers        MI_SC_OP4_StealthKills
MI_OP3_DT_F_KillArchers      MI_SC_OP2_KillBerserkers     MI_SC_OP4_SustainedAlarm
MI_OP3_DT_F_KillBerserkers   MI_SC_OP2_KillDefenders      MI_SC_OP5_BrandSupporters
MI_OP3_DT_F_KillDefenders    MI_SC_OP2_KillOlogs          MI_SC_OP5_KillArchers
MI_OP3_DT_F_KillOlogs        MI_SC_OP2_KillSpearmen       MI_SC_OP5_KillBerserkers
MI_OP3_DT_F_KillSpearmen     MI_SC_OP2_KillSupporters     MI_SC_OP5_KillCaragors
MI_OP3_DT_F_RapidStealth     MI_SC_OP2_KillsWithoutAlarm  MI_SC_OP5_KillDefenders
MI_OP3_DT_F_SustainedAlarm   MI_SC_OP2_RangedKills        MI_SC_OP5_KillOlogs
MI_OP4_DT_F_KillArchers      MI_SC_OP2_RapidStealth       MI_SC_OP5_KillSpearmen
MI_OP4_DT_F_KillBerserkers   MI_SC_OP2_ReleasePrisoners   MI_SC_OP5_KillSupporters
MI_OP4_DT_F_KillDefenders    MI_SC_OP2_StealthKills       MI_SC_OP5_KillsWithoutAlarm
MI_OP4_DT_F_KillOlogs        MI_SC_OP2_SustainedAlarm     MI_SC_OP5_Protection
MI_OP4_DT_F_KillSpearmen     MI_SC_OP3_BrandSupporters    MI_SC_OP5_RangedKills
MI_OP4_DT_F_RapidStealth     MI_SC_OP3_KillArchers        MI_SC_OP5_RapidStealth
MI_OP4_DT_F_SustainedAlarm   MI_SC_OP3_KillBerserkers     MI_SC_OP5_ReleasePrisoners
MI_OP5_DT_F_KillArchers      MI_SC_OP3_KillDefenders      MI_SC_OP5_StealthKills
MI_OP5_DT_F_KillBerserkers   MI_SC_OP3_KillOlogs          MI_SC_OP5_SustainedAlarm
MI_OP5_DT_F_KillDefenders    MI_SC_OP3_KillSpearmen       MI_SC_Retry_OP1
MI_OP5_DT_F_KillOlogs        MI_SC_OP3_KillSupporters     MI_SC_Retry_OP2
MI_OP5_DT_F_KillSpearmen     MI_SC_OP3_KillsWithoutAlarm  MI_SC_Retry_OP3
MI_OP5_DT_F_RapidStealth     MI_SC_OP3_RangedKills        MI_SC_Retry_OP4
MI_OP5_DT_F_SustainedAlarm   MI_SC_OP3_RapidStealth       MI_SC_Retry_OP5
MI_SC_OP1_BrandSupporters    MI_SC_OP3_ReleaseCaragors
```

### Outpost missions, online vendetta versions

The same missions as the game offers them for an online vendetta.

```
MI_SC_OP1_Vendetta_KillArchers     MI_SC_OP2_Vendetta_RapidStealth    MI_SC_OP4_Vendetta_KillOlogs
MI_SC_OP1_Vendetta_KillBerserkers  MI_SC_OP2_Vendetta_SustainedAlarm  MI_SC_OP4_Vendetta_KillSpearmen
MI_SC_OP1_Vendetta_KillDefenders   MI_SC_OP3_Vendetta_KillArchers     MI_SC_OP4_Vendetta_RapidStealth
MI_SC_OP1_Vendetta_KillOlogs       MI_SC_OP3_Vendetta_KillBerserkers  MI_SC_OP4_Vendetta_SustainedAlarm
MI_SC_OP1_Vendetta_KillSpearmen    MI_SC_OP3_Vendetta_KillDefenders   MI_SC_OP5_Vendetta_KillArchers
MI_SC_OP1_Vendetta_RapidStealth    MI_SC_OP3_Vendetta_KillOlogs       MI_SC_OP5_Vendetta_KillBerserkers
MI_SC_OP1_Vendetta_SustainedAlarm  MI_SC_OP3_Vendetta_KillSpearmen    MI_SC_OP5_Vendetta_KillDefenders
MI_SC_OP2_Vendetta_KillArchers     MI_SC_OP3_Vendetta_RapidStealth    MI_SC_OP5_Vendetta_KillOlogs
MI_SC_OP2_Vendetta_KillBerserkers  MI_SC_OP3_Vendetta_SustainedAlarm  MI_SC_OP5_Vendetta_KillSpearmen
MI_SC_OP2_Vendetta_KillDefenders   MI_SC_OP4_Vendetta_KillArchers     MI_SC_OP5_Vendetta_RapidStealth
MI_SC_OP2_Vendetta_KillOlogs       MI_SC_OP4_Vendetta_KillBerserkers  MI_SC_OP5_Vendetta_SustainedAlarm
MI_SC_OP2_Vendetta_KillSpearmen    MI_SC_OP4_Vendetta_KillDefenders
```

### Nemesis missions

Executions, feasts, duels, trials, raids and the like between captains.

```
MI_BeastHunt_00         MI_DuelG_Origin         MI_Raid_Checkpoint_00
MI_BeastHunt_01         MI_Duel_00              MI_Raid_Checkpoint_00G
MI_BeastHunt_02         MI_Duel_01              MI_Raid_Checkpoint_01
MI_CampRaid2_00         MI_Duel_02              MI_Raid_Checkpoint_01G
MI_CampRaid2_01         MI_Execution1_G_PS_00   MI_Raid_Checkpoint_02
MI_CampRaid2_02         MI_Execution1_G_PS_01   MI_Raid_Checkpoint_02G
MI_CampRaidG_00         MI_Execution1_G_PS_02   MI_Raid_Supplies_00
MI_CampRaidG_01         MI_Execution2_00        MI_Raid_Supplies_00G
MI_CampRaidG_02         MI_Execution2_01        MI_Raid_Supplies_01
MI_CampRaid_00          MI_Execution2_02        MI_Raid_Supplies_01G
MI_CampRaid_01          MI_Execution_00         MI_Raid_Supplies_02
MI_CampRaid_02          MI_Execution_01         MI_Raid_Supplies_02G
MI_Caravan2Ambush_00    MI_Execution_02         MI_RescueG_00
MI_Caravan2Ambush_01    MI_FeastG_00            MI_RescueG_01
MI_Caravan2Ambush_02    MI_FeastG_01            MI_RescueG_02
MI_Caravan2_00          MI_FeastG_02            MI_RescueG_Origin
MI_Caravan2_01          MI_Feast_00             MI_Rescue_00
MI_Caravan2_02          MI_Feast_01             MI_Rescue_01
MI_ChaseG_00            MI_Feast_02             MI_Rescue_02
MI_ChaseG_01            MI_GetGang_Orcs_00      MI_TargetPractice_00
MI_ChaseG_02            MI_GetGang_Orcs_01      MI_TargetPractice_01
MI_Chase_00             MI_Invasion_00          MI_TargetPractice_02
MI_Chase_01             MI_Invasion_01          MI_TrialCaragor_00
MI_Chase_02             MI_Raid_Caragors_00     MI_TrialCaragor_01
MI_Convoy_00            MI_Raid_Caragors_00G    MI_TrialCaragor_02
MI_Convoy_01            MI_Raid_Caragors_01     MI_Trial_Gondor_00
MI_Convoy_02            MI_Raid_Caragors_01G    MI_Trial_Gondor_01
MI_DuelG_00             MI_Raid_Caragors_02     MI_Trial_Gondor_Origin
MI_DuelG_01             MI_Raid_Caragors_02G
```

### Hunting missions

```
MI_Camp_00              MI_Execution1_00        MI_Guard_Checkpoint_02
MI_Camp_01              MI_Execution1_01        MI_Guard_Supplies_00
MI_Camp_02              MI_Execution1_02        MI_Guard_Supplies_01
MI_Caravan1_00          MI_FeastSingle_00       MI_Guard_Supplies_02
MI_Caravan1_01          MI_FeastSingle_01       MI_Guard_WarCouncil_00
MI_Caravan1_02          MI_FeastSingle_02       MI_Guard_WarCouncil_01
MI_Chase1_00            MI_Guard_Camp_00        MI_Guard_WarCouncil_02
MI_Chase1_01            MI_Guard_Caragors_00    MI_Lumberjacks_00
MI_Chase1_02            MI_Guard_Caragors_01    MI_Lumberjacks_01
MI_Drills_00            MI_Guard_Caragors_02    MI_Lumberjacks_02
MI_Drills_01            MI_Guard_Checkpoint_00
MI_Drills_02            MI_Guard_Checkpoint_01
```

### Revenge versions

The Nemesis missions as the game offers them for revenge on a captain.

```
MI_Camp_00_Revenge              MI_Drills_02_Revenge            MI_Guard_Checkpoint_01_Revenge
MI_Camp_01_Revenge              MI_Execution1_00_Revenge        MI_Guard_Checkpoint_02_Revenge
MI_Camp_02_Revenge              MI_Execution1_01_Revenge        MI_Guard_Supplies_00_Revenge
MI_Caravan1_00_Revenge          MI_Execution1_02_Revenge        MI_Guard_Supplies_01_Revenge
MI_Caravan1_01_Revenge          MI_FeastSingle_00_Revenge       MI_Guard_Supplies_02_Revenge
MI_Caravan1_02_Revenge          MI_FeastSingle_01_Revenge       MI_Guard_WarCouncil_00_Revenge
MI_Chase1_00_Revenge            MI_FeastSingle_02_Revenge       MI_Guard_WarCouncil_01_Revenge
MI_Chase1_01_Revenge            MI_Guard_Caragors_00_Revenge    MI_Guard_WarCouncil_02_Revenge
MI_Chase1_02_Revenge            MI_Guard_Caragors_01_Revenge    MI_Lumberjacks_00_Revenge
MI_Drills_00_Revenge            MI_Guard_Caragors_02_Revenge    MI_Lumberjacks_01_Revenge
MI_Drills_01_Revenge            MI_Guard_Checkpoint_00_Revenge  MI_Lumberjacks_02_Revenge
```

### Online vendettas

```
MI_Camp_00_Vendetta              MI_Drills_02_Vendetta            MI_Guard_Checkpoint_02_Vendetta
MI_Camp_01_Vendetta              MI_Execution1_00_Vendetta        MI_Guard_Supplies_00_Vendetta
MI_Camp_02_Vendetta              MI_Execution1_01_Vendetta        MI_Guard_Supplies_01_Vendetta
MI_Camp_Vendetta_00              MI_Execution1_02_Vendetta        MI_Guard_Supplies_02_Vendetta
MI_Caravan1_00_Vendetta          MI_FeastSingle_00_Vendetta       MI_Guard_WarCouncil_00_Vendetta
MI_Caravan1_01_Vendetta          MI_FeastSingle_01_Vendetta       MI_Guard_WarCouncil_01_Vendetta
MI_Caravan1_02_Vendetta          MI_FeastSingle_02_Vendetta       MI_Guard_WarCouncil_02_Vendetta
MI_Chase1_00_Vendetta            MI_Guard_Caragors_00_Vendetta    MI_Lumberjacks_00_Vendetta
MI_Chase1_01_Vendetta            MI_Guard_Caragors_01_Vendetta    MI_Lumberjacks_01_Vendetta
MI_Chase1_02_Vendetta            MI_Guard_Caragors_02_Vendetta    MI_Lumberjacks_02_Vendetta
MI_Drills_00_Vendetta            MI_Guard_Checkpoint_00_Vendetta
MI_Drills_01_Vendetta            MI_Guard_Checkpoint_01_Vendetta
```

### Online vendetta starts

```
MI_Vendetta_00  MI_Vendetta_02  MI_Vendetta_04
MI_Vendetta_01  MI_Vendetta_03
```

### Tribe fights

```
MI_TribeBat_Outlaw_00       MI_TribeFight_Outlaw_01     MI_TribeFight_Slaughter_01
MI_TribeBat_Slaughter_00    MI_TribeFight_Outlaw_02     MI_TribeFight_Slaughter_02
MI_TribeFight_Outlaw_00     MI_TribeFight_Slaughter_00
```

### Fight pits

```
MI_Gauntlet   MI_Gauntlet2  MI_Gauntlet3
```

### Others

```
MI_Arena
```

## Seregost (`snowMtn`)

### Outpost and fort missions

Kill so many of one kind, then the chief comes out. The kind `host` was made for.

```
SM_DT_Challenge_00              SM_SC_AC_KillSpearmen           SM_SC_P_RapidStealth
SM_DT_F_BaitCaragors            SM_SC_AC_RapidStealth           SM_SC_P_Retry_OP2
SM_DT_F_BrandSupporters         SM_SC_AC_Retry_OP3              SM_SC_P_StealthKills
SM_DT_F_Explosions              SM_SC_AC_SustainedAlarm         SM_SC_P_SustainedAlarm
SM_DT_F_GraugDoor               SM_SC_BaitCaragors              SM_SC_PoisonGrog
SM_DT_F_Grond                   SM_SC_BrandSupporters           SM_SC_RaiseArmy
SM_DT_F_KillArchers             SM_SC_EscapeDetection           SM_SC_RangedKills
SM_DT_F_KillBerserkers          SM_SC_Explosions                SM_SC_RapidStealth
SM_DT_F_KillCaragors            SM_SC_GraugDoor                 SM_SC_ReleaseCaragors
SM_DT_F_KillDefenders           SM_SC_Grond                     SM_SC_StealthKills
SM_DT_F_KillOlogs               SM_SC_InterceptSupplies         SM_SC_SustainedAlarm
SM_DT_F_KillSpearmen            SM_SC_KillArchers               SM_SC_TrackDown
SM_DT_F_KillSupporters          SM_SC_KillBerserkers            SM_SC_Trap
SM_DT_F_KillsWithoutAlarm       SM_SC_KillCaragors              SM_SC_VantagePoint
SM_DT_F_MountedKillsCaragor     SM_SC_KillDefenders             SM_SC_W_BrandSupporters
SM_DT_F_MountedKillsGraugapult  SM_SC_KillOlogs                 SM_SC_W_EscapeDetection
SM_DT_F_PoisonGrog              SM_SC_KillSpearmen              SM_SC_W_KillArchers
SM_DT_F_RaiseArmy               SM_SC_KillSupporters            SM_SC_W_KillBerserkers
SM_DT_F_RangedKills             SM_SC_KillsWithoutAlarm         SM_SC_W_KillDefenders
SM_DT_F_RapidStealth            SM_SC_MatchOverlord             SM_SC_W_KillOlogs
SM_DT_F_ReleaseCaragors         SM_SC_MountedKillsCaragor       SM_SC_W_KillSpearmen
SM_DT_F_StealthKills            SM_SC_MountedKillsGraugapult    SM_SC_W_KillSupporters
SM_DT_F_SustainedAlarm          SM_SC_P_BrandSupporters         SM_SC_W_PoisonGrog
SM_DT_F_TrackDown               SM_SC_P_KillArchers             SM_SC_W_RangedKills
SM_DT_F_Trap                    SM_SC_P_KillBerserkers          SM_SC_W_RapidStealth
SM_DT_SeekOut_00                SM_SC_P_KillDefenders           SM_SC_W_Retry_OP1
SM_SC_AC_KillArchers            SM_SC_P_KillOlogs               SM_SC_W_StealthKills
SM_SC_AC_KillBerserkers         SM_SC_P_KillSpearmen            SM_SC_W_SustainedAlarm
SM_SC_AC_KillDefenders          SM_SC_P_KillSupporters          SM_SC_W_Trap
SM_SC_AC_KillOlogs              SM_SC_P_RangedKills
```

### Outpost missions, online vendetta versions

The same missions as the game offers them for an online vendetta.

```
SM_SC_AC_Vendetta_KillArchers          SM_SC_Vendetta_KillDefenders
SM_SC_AC_Vendetta_KillBerserkers       SM_SC_Vendetta_KillOlogs
SM_SC_AC_Vendetta_KillDefenders        SM_SC_Vendetta_KillSpearmen
SM_SC_AC_Vendetta_KillOlogs            SM_SC_Vendetta_KillSupporters
SM_SC_AC_Vendetta_KillSpearmen         SM_SC_Vendetta_KillsWithoutAlarm
SM_SC_AC_Vendetta_RapidStealth         SM_SC_Vendetta_MountedKillsCaragor
SM_SC_AC_Vendetta_SustainedAlarm       SM_SC_Vendetta_MountedKillsGraugapult
SM_SC_P_Vendetta_KillArchers           SM_SC_Vendetta_PoisonGrog
SM_SC_P_Vendetta_KillBerserkers        SM_SC_Vendetta_RaiseArmy
SM_SC_P_Vendetta_KillDefenders         SM_SC_Vendetta_RangedKills
SM_SC_P_Vendetta_KillOlogs             SM_SC_Vendetta_RapidStealth
SM_SC_P_Vendetta_KillSpearmen          SM_SC_Vendetta_ReleaseCaragors
SM_SC_P_Vendetta_RapidStealth          SM_SC_Vendetta_StealthKills
SM_SC_P_Vendetta_SustainedAlarm        SM_SC_Vendetta_SustainedAlarm
SM_SC_Vendetta_BaitCaragors            SM_SC_Vendetta_TrackDown
SM_SC_Vendetta_BrandSupporters         SM_SC_Vendetta_Trap
SM_SC_Vendetta_CurseStatues            SM_SC_Vendetta_VantagePoint
SM_SC_Vendetta_EscapeDetection         SM_SC_W_Vendetta_KillArchers
SM_SC_Vendetta_Explosions              SM_SC_W_Vendetta_KillBerserkers
SM_SC_Vendetta_GraugDoor               SM_SC_W_Vendetta_KillDefenders
SM_SC_Vendetta_Grond                   SM_SC_W_Vendetta_KillOlogs
SM_SC_Vendetta_InterceptSupplies       SM_SC_W_Vendetta_KillSpearmen
SM_SC_Vendetta_KillArchers             SM_SC_W_Vendetta_RapidStealth
SM_SC_Vendetta_KillBerserkers          SM_SC_W_Vendetta_SustainedAlarm
SM_SC_Vendetta_KillCaragors
```

### Nemesis missions

Executions, feasts, duels, trials, raids and the like between captains.

```
SM_BeastHunt_00         SM_Duel_00              SM_Raid_Supplies_01
SM_BeastHunt_01         SM_Duel_01              SM_Raid_Supplies_02
SM_BeastHunt_02         SM_Duel_02              SM_Rescue_00
SM_BeastHunt_03         SM_Duel_03              SM_Rescue_01
SM_BeastHunt_04         SM_Duel_04              SM_Rescue_02
SM_CampRaid2_00         SM_Duel_05              SM_Rescue_03
SM_CampRaid2_01         SM_Execution2_00        SM_Rescue_04
SM_CampRaid2_02         SM_Execution2_01        SM_Rescue_05
SM_CampRaid2_03         SM_Execution2_02        SM_SpyGuardBetrayal_00
SM_CampRaid_00          SM_Execution2_03        SM_SpyGuardBetrayal_01
SM_CampRaid_01          SM_Execution_00         SM_SpyGuardBetrayal_02
SM_CampRaid_02          SM_Execution_01         SM_SpyGuardBetrayal_03
SM_CampRaid_03          SM_Execution_02         SM_SpyGuardBetrayal_04
SM_Caravan2Ambush_00    SM_Execution_03         SM_SpyGuardBetrayal_05
SM_Caravan2Ambush_01    SM_Feast_00             SM_TargetPractice_00
SM_Caravan2Ambush_02    SM_Feast_01             SM_TargetPractice_01
SM_Caravan2_00          SM_Feast_02             SM_TargetPractice_02
SM_Caravan2_01          SM_GraugHeist_00        SM_Trial_00
SM_Caravan2_02          SM_GraugHeist_01        SM_Trial_01
SM_Chase_00             SM_Invasion_00          SM_Trial_02
SM_Chase_01             SM_Invasion_01          SM_Trial_Ghuls
SM_Chase_02             SM_Raid_Caragors_00     SM_Trial_Ghuls_00
SM_Convoy_00            SM_Raid_Caragors_01     SM_Trial_Ghuls_01
SM_Convoy_01            SM_Raid_Caragors_02     SM_Trial_Ghuls_02
SM_Convoy_02            SM_Raid_Checkpoint_00   SM_Trial_Graug
SM_DarkHunt_00          SM_Raid_Checkpoint_01   SM_Trial_Graug_01
SM_DarkHunt_01          SM_Raid_Checkpoint_02
SM_DarkHunt_02          SM_Raid_Supplies_00
```

### Hunting missions

```
SM_Camp_00              SM_Execution1_00        SM_Guard_Checkpoint_02
SM_Camp_01              SM_Execution1_01        SM_Guard_Supplies_00
SM_Camp_02              SM_Execution1_02        SM_Guard_Supplies_01
SM_Caravan1_00          SM_Execution1_03        SM_Guard_Supplies_02
SM_Caravan1_01          SM_FeastSingle_00       SM_Guard_WarCouncil_00
SM_Caravan1_02          SM_FeastSingle_01       SM_Guard_WarCouncil_01
SM_Chase1_00            SM_FeastSingle_02       SM_Guard_WarCouncil_02
SM_Chase1_01            SM_Guard_Caragors_00    SM_Lumberjacks_00
SM_Chase1_02            SM_Guard_Caragors_01    SM_Lumberjacks_01
SM_Drills_00            SM_Guard_Caragors_02    SM_Lumberjacks_02
SM_Drills_01            SM_Guard_Checkpoint_00
SM_Drills_02            SM_Guard_Checkpoint_01
```

### Revenge versions

The Nemesis missions as the game offers them for revenge on a captain.

```
SM_Camp_00_Revenge              SM_Execution1_01_Revenge        SM_Guard_Checkpoint_01_Revenge
SM_Camp_01_Revenge              SM_Execution1_02_Revenge        SM_Guard_Checkpoint_02_Revenge
SM_Camp_02_Revenge              SM_Execution1_03_Revenge        SM_Guard_Supplies_00_Revenge
SM_Caravan1_00_Revenge          SM_FeastSingle_00_Revenge       SM_Guard_Supplies_01_Revenge
SM_Caravan1_01_Revenge          SM_FeastSingle_01_Revenge       SM_Guard_Supplies_02_Revenge
SM_Caravan1_02_Revenge          SM_FeastSingle_02_Revenge       SM_Guard_WarCouncil_00_Revenge
SM_Chase1_00_Revenge            SM_FeastSingle_UB_00            SM_Guard_WarCouncil_01_Revenge
SM_Chase1_01_Revenge            SM_FeastSingle_UB_01            SM_Guard_WarCouncil_02_Revenge
SM_Chase1_02_Revenge            SM_FeastSingle_UB_02            SM_Lumberjacks_00_Revenge
SM_Drills_00_Revenge            SM_Guard_Caragors_00_Revenge    SM_Lumberjacks_01_Revenge
SM_Drills_01_Revenge            SM_Guard_Caragors_01_Revenge    SM_Lumberjacks_02_Revenge
SM_Drills_02_Revenge            SM_Guard_Caragors_02_Revenge
SM_Execution1_00_Revenge        SM_Guard_Checkpoint_00_Revenge
```

### Online vendettas

```
SM_Camp_00_Vendetta              SM_Execution1_00_Vendetta        SM_Guard_Checkpoint_02_Vendetta
SM_Camp_01_Vendetta              SM_Execution1_01_Vendetta        SM_Guard_Supplies_00_Vendetta
SM_Camp_02_Vendetta              SM_Execution1_02_Vendetta        SM_Guard_Supplies_01_Vendetta
SM_Caravan1_00_Vendetta          SM_Execution1_03_Vendetta        SM_Guard_Supplies_02_Vendetta
SM_Caravan1_01_Vendetta          SM_FeastSingle_00_Vendetta       SM_Guard_WarCouncil_00_Vendetta
SM_Caravan1_02_Vendetta          SM_FeastSingle_01_Vendetta       SM_Guard_WarCouncil_01_Vendetta
SM_Chase1_00_Vendetta            SM_FeastSingle_02_Vendetta       SM_Guard_WarCouncil_02_Vendetta
SM_Chase1_01_Vendetta            SM_Guard_Caragors_00_Vendetta    SM_Lumberjacks_00_Vendetta
SM_Chase1_02_Vendetta            SM_Guard_Caragors_01_Vendetta    SM_Lumberjacks_01_Vendetta
SM_Drills_00_Vendetta            SM_Guard_Caragors_02_Vendetta    SM_Lumberjacks_02_Vendetta
SM_Drills_01_Vendetta            SM_Guard_Checkpoint_00_Vendetta
SM_Drills_02_Vendetta            SM_Guard_Checkpoint_01_Vendetta
```

### Online vendetta starts

```
SM_Vendetta_00  SM_Vendetta_02  SM_Vendetta_04
SM_Vendetta_01  SM_Vendetta_03
```

### Tribe fights

```
SM_TribeBat_Outlaw_00       SM_TribeFight_Outlaw_01     SM_TribeFight_Slaughter_01
SM_TribeBat_Slaughter_00    SM_TribeFight_Outlaw_02     SM_TribeFight_Slaughter_02
SM_TribeFight_Outlaw_00     SM_TribeFight_Slaughter_00
```

### Fight pits

```
SM_Gauntlet   SM_Gauntlet2  SM_Gauntlet3
```

### Others

```
SM_Arena              SM_ArenaOnline        SM_FortAssault_Intro
```

## Cirith Ungol (`MtnPass`)

### Outpost and fort missions

Kill so many of one kind, then the chief comes out. The kind `host` was made for.

```
MP_DT_F_BaitCaragors            MP_F_BrandSupporters            MP_SC_F_Trap
MP_DT_F_BrandSupporters         MP_F_KillSupporters             MP_SC_F_VantagePoint
MP_DT_F_Explosions              MP_F_RaiseArmy                  MP_SC_OP1_KillArchers
MP_DT_F_GraugDoor               MP_F_RangedKills                MP_SC_OP1_KillBerserkers
MP_DT_F_Grond                   MP_F_StealthKills               MP_SC_OP1_KillDefenders
MP_DT_F_KillArchers             MP_SC_F_BaitCaragors            MP_SC_OP1_KillOlogs
MP_DT_F_KillBerserkers          MP_SC_F_EscapeDetection         MP_SC_OP1_KillSpearmen
MP_DT_F_KillCaragors            MP_SC_F_Explosions              MP_SC_OP1_RapidStealth
MP_DT_F_KillDefenders           MP_SC_F_GraugDoor               MP_SC_OP1_SustainedAlarm
MP_DT_F_KillOlogs               MP_SC_F_Grond                   MP_SC_OP2_KillArchers
MP_DT_F_KillSpearmen            MP_SC_F_InterceptSupplies       MP_SC_OP2_KillBerserkers
MP_DT_F_KillSupporters          MP_SC_F_KillArchers             MP_SC_OP2_KillDefenders
MP_DT_F_KillsWithoutAlarm       MP_SC_F_KillBerserkers          MP_SC_OP2_KillOlogs
MP_DT_F_MountedKillsCaragor     MP_SC_F_KillCaragors            MP_SC_OP2_KillSpearmen
MP_DT_F_MountedKillsGraugapult  MP_SC_F_KillDefenders           MP_SC_OP2_RapidStealth
MP_DT_F_PoisonGrog              MP_SC_F_KillOlogs               MP_SC_OP2_SustainedAlarm
MP_DT_F_RaiseArmy               MP_SC_F_KillSpearmen            MP_SC_OP3_KillArchers
MP_DT_F_RangedKills             MP_SC_F_KillsWithoutAlarm       MP_SC_OP3_KillBerserkers
MP_DT_F_RapidStealth            MP_SC_F_MatchOverlord           MP_SC_OP3_KillDefenders
MP_DT_F_ReleaseCaragors         MP_SC_F_MountedKillsCaragor     MP_SC_OP3_KillOlogs
MP_DT_F_StealthKills            MP_SC_F_MountedKillsGraugapult  MP_SC_OP3_KillSpearmen
MP_DT_F_SustainedAlarm          MP_SC_F_PoisonGrog              MP_SC_OP3_RapidStealth
MP_DT_F_TrackDown               MP_SC_F_RapidStealth            MP_SC_OP3_SustainedAlarm
MP_DT_F_Trap                    MP_SC_F_ReleaseCaragors         MP_SC_Retry_OP1
MP_DT_W_Challenge_00            MP_SC_F_SustainedAlarm          MP_SC_Retry_OP2
MP_DT_W_SeekOut_00              MP_SC_F_TrackDown               MP_SC_Retry_OP3
```

### Outpost missions, online vendetta versions

The same missions as the game offers them for an online vendetta.

```
MP_SC_OP1_Vendetta_KillArchers         MP_SC_Vendetta_Explosions
MP_SC_OP1_Vendetta_KillBerserkers      MP_SC_Vendetta_GraugDoor
MP_SC_OP1_Vendetta_KillDefenders       MP_SC_Vendetta_Grond
MP_SC_OP1_Vendetta_KillOlogs           MP_SC_Vendetta_InterceptSupplies
MP_SC_OP1_Vendetta_KillSpearmen        MP_SC_Vendetta_KillArchers
MP_SC_OP1_Vendetta_RapidStealth        MP_SC_Vendetta_KillBerserkers
MP_SC_OP1_Vendetta_SustainedAlarm      MP_SC_Vendetta_KillCaragors
MP_SC_OP2_Vendetta_KillArchers         MP_SC_Vendetta_KillDefenders
MP_SC_OP2_Vendetta_KillBerserkers      MP_SC_Vendetta_KillOlogs
MP_SC_OP2_Vendetta_KillDefenders       MP_SC_Vendetta_KillSpearmen
MP_SC_OP2_Vendetta_KillOlogs           MP_SC_Vendetta_KillSupporters
MP_SC_OP2_Vendetta_KillSpearmen        MP_SC_Vendetta_KillsWithoutAlarm
MP_SC_OP2_Vendetta_RapidStealth        MP_SC_Vendetta_MountedKillsCaragor
MP_SC_OP2_Vendetta_SustainedAlarm      MP_SC_Vendetta_MountedKillsGraugapult
MP_SC_OP3_Vendetta_KillArchers         MP_SC_Vendetta_PoisonGrog
MP_SC_OP3_Vendetta_KillBerserkers      MP_SC_Vendetta_RaiseArmy
MP_SC_OP3_Vendetta_KillDefenders       MP_SC_Vendetta_RangedKills
MP_SC_OP3_Vendetta_KillOlogs           MP_SC_Vendetta_RapidStealth
MP_SC_OP3_Vendetta_KillSpearmen        MP_SC_Vendetta_ReleaseCaragors
MP_SC_OP3_Vendetta_RapidStealth        MP_SC_Vendetta_StealthKills
MP_SC_OP3_Vendetta_SustainedAlarm      MP_SC_Vendetta_SustainedAlarm
MP_SC_Vendetta_BaitCaragors            MP_SC_Vendetta_TrackDown
MP_SC_Vendetta_BrandSupporters         MP_SC_Vendetta_Trap
MP_SC_Vendetta_CurseStatues            MP_SC_Vendetta_VantagePoint
MP_SC_Vendetta_EscapeDetection
```

### Nemesis missions

Executions, feasts, duels, trials, raids and the like between captains.

```
MP_BeastHunt_00         MP_Duel_00              MP_Raid_Checkpoint_01
MP_BeastHunt_01         MP_Duel_01              MP_Raid_Checkpoint_02
MP_BeastHunt_02         MP_Duel_02              MP_Raid_Supplies_00
MP_BloodBros_00         MP_Execution2_00        MP_Raid_Supplies_01
MP_BloodBros_01         MP_Execution2_01        MP_Raid_Supplies_02
MP_BloodBros_02         MP_Execution2_02        MP_Rescue_00
MP_CampRaid2_00         MP_Execution_00         MP_Rescue_01
MP_CampRaid2_01         MP_Execution_01         MP_Rescue_02
MP_CampRaid2_02         MP_Execution_02         MP_SpyGuardBetrayal_00
MP_CampRaid_00          MP_Feast_00             MP_SpyGuardBetrayal_01
MP_CampRaid_01          MP_Feast_01             MP_SpyGuardBetrayal_02
MP_CampRaid_02          MP_Feast_02             MP_SpyGuardBetrayal_03
MP_Caravan2Ambush_00    MP_Forge_00             MP_SpyGuardBetrayal_04
MP_Caravan2Ambush_01    MP_Funeral_00           MP_SpyGuardBetrayal_05
MP_Caravan2Ambush_02    MP_Funeral_01           MP_TargetPractice_00
MP_Caravan2_00          MP_Funeral_02           MP_TargetPractice_01
MP_Caravan2_01          MP_GraugHeist_00        MP_TargetPractice_02
MP_Caravan2_02          MP_GraugHeist_01        MP_Trial_Caragor_00
MP_Chase_00             MP_GraugHeist_02        MP_Trial_Caragor_01
MP_Chase_01             MP_HunterCamp_00        MP_Trial_Caragor_02
MP_Chase_02             MP_Invasion_00          MP_Trial_Ghuls_00
MP_Convoy_00            MP_Invasion_01          MP_Trial_Ghuls_01
MP_Convoy_01            MP_JailBreak_00         MP_Trial_Ghuls_02
MP_Convoy_02            MP_Raid_Caragors_00     MP_Trial_Graug_00
MP_DarkHunt_00          MP_Raid_Caragors_01     MP_Trial_Graug_01
MP_DarkHunt_01          MP_Raid_Caragors_02     MP_Trial_Graug_02
MP_DarkHunt_02          MP_Raid_Checkpoint_00
```

### Hunting missions

```
MP_Camp_00              MP_Drills_02            MP_Guard_Checkpoint_01
MP_Camp_01              MP_Execution1_00        MP_Guard_Checkpoint_02
MP_Camp_02              MP_Execution1_01        MP_Guard_Supplies_00
MP_Caravan1_00          MP_Execution1_02        MP_Guard_Supplies_01
MP_Caravan1_01          MP_FeastSingle_00       MP_Guard_Supplies_02
MP_Caravan1_02          MP_FeastSingle_01       MP_Guard_WarCouncil_00
MP_Chase1_00            MP_FeastSingle_02       MP_Guard_WarCouncil_01
MP_Chase1_01            MP_Guard_Caragors_00    MP_Guard_WarCouncil_02
MP_Chase1_02            MP_Guard_Caragors_01    MP_Lumberjacks_00
MP_Drills_00            MP_Guard_Caragors_02    MP_Lumberjacks_01
MP_Drills_01            MP_Guard_Checkpoint_00  MP_Lumberjacks_02
```

### Revenge versions

The Nemesis missions as the game offers them for revenge on a captain.

```
MP_Camp_00_Revenge              MP_Execution1_00_Revenge        MP_Guard_Checkpoint_00_Revenge
MP_Camp_01_Revenge              MP_Execution1_01_Revenge        MP_Guard_Checkpoint_01_Revenge
MP_Camp_02_Revenge              MP_Execution1_02_Revenge        MP_Guard_Checkpoint_02_Revenge
MP_Caravan1_00_Revenge          MP_FeastSingle_00_Revenge       MP_Guard_Supplies_00_Revenge
MP_Caravan1_01_Revenge          MP_FeastSingle_01_Revenge       MP_Guard_Supplies_01_Revenge
MP_Caravan1_02_Revenge          MP_FeastSingle_02_Revenge       MP_Guard_Supplies_02_Revenge
MP_Chase1_00_Revenge            MP_FeastSingle_UB_00            MP_Guard_WarCouncil_00_Revenge
MP_Chase1_01_Revenge            MP_FeastSingle_UB_01            MP_Guard_WarCouncil_01_Revenge
MP_Chase1_02_Revenge            MP_FeastSingle_UB_02            MP_Guard_WarCouncil_02_Revenge
MP_Drills_00_Revenge            MP_Guard_Caragors_00_Revenge    MP_Lumberjacks_00_Revenge
MP_Drills_01_Revenge            MP_Guard_Caragors_01_Revenge    MP_Lumberjacks_01_Revenge
MP_Drills_02_Revenge            MP_Guard_Caragors_02_Revenge    MP_Lumberjacks_02_Revenge
```

### Online vendettas

```
MP_Camp_00_Vendetta              MP_Drills_02_Vendetta            MP_Guard_Checkpoint_01_Vendetta
MP_Camp_01_Vendetta              MP_Execution1_00_Vendetta        MP_Guard_Checkpoint_02_Vendetta
MP_Camp_02_Vendetta              MP_Execution1_01_Vendetta        MP_Guard_Supplies_00_Vendetta
MP_Caravan1_00_Vendetta          MP_Execution1_02_Vendetta        MP_Guard_Supplies_01_Vendetta
MP_Caravan1_01_Vendetta          MP_FeastSingle_00_Vendetta       MP_Guard_Supplies_02_Vendetta
MP_Caravan1_02_Vendetta          MP_FeastSingle_01_Vendetta       MP_Guard_WarCouncil_00_Vendetta
MP_Chase1_00_Vendetta            MP_FeastSingle_02_Vendetta       MP_Guard_WarCouncil_01_Vendetta
MP_Chase1_01_Vendetta            MP_Guard_Caragors_00_Vendetta    MP_Guard_WarCouncil_02_Vendetta
MP_Chase1_02_Vendetta            MP_Guard_Caragors_01_Vendetta    MP_Lumberjacks_00_Vendetta
MP_Drills_00_Vendetta            MP_Guard_Caragors_02_Vendetta    MP_Lumberjacks_01_Vendetta
MP_Drills_01_Vendetta            MP_Guard_Checkpoint_00_Vendetta  MP_Lumberjacks_02_Vendetta
```

### Online vendetta starts

```
MP_Vendetta_00  MP_Vendetta_02  MP_Vendetta_04
MP_Vendetta_01  MP_Vendetta_03
```

### Tribe fights

```
MP_TribeBat_Outlaw_00       MP_TribeFight_Outlaw_01     MP_TribeFight_Slaughter_01
MP_TribeBat_Slaughter_00    MP_TribeFight_Outlaw_02     MP_TribeFight_Slaughter_02
MP_TribeFight_Outlaw_00     MP_TribeFight_Slaughter_00
```

### Fight pits

```
MP_Gauntlet   MP_Gauntlet2  MP_Gauntlet3
```

### Others

```
MP_Arena        MP_ArenaOnline
```

## Nurnen (`island`)

### Outpost and fort missions

Kill so many of one kind, then the chief comes out. The kind `host` was made for.

```
IS_DT_Challenge_00              IS_SC_F_BrandSupporters         IS_SC_OP1_KillArchers
IS_DT_F_BaitCaragors            IS_SC_F_EscapeDetection         IS_SC_OP1_KillBerserkers
IS_DT_F_BrandSupporters         IS_SC_F_Explosions              IS_SC_OP1_KillDefenders
IS_DT_F_Explosions              IS_SC_F_GraugDoor               IS_SC_OP1_KillOlogs
IS_DT_F_GraugDoor               IS_SC_F_Grond                   IS_SC_OP1_KillSpearmen
IS_DT_F_Grond                   IS_SC_F_KillArchers             IS_SC_OP1_RapidStealth
IS_DT_F_KillArchers             IS_SC_F_KillBerserkers          IS_SC_OP1_SustainedAlarm
IS_DT_F_KillBerserkers          IS_SC_F_KillCaragors            IS_SC_OP2_KillArchers
IS_DT_F_KillCaragors            IS_SC_F_KillDefenders           IS_SC_OP2_KillBerserkers
IS_DT_F_KillDefenders           IS_SC_F_KillOlogs               IS_SC_OP2_KillDefenders
IS_DT_F_KillOlogs               IS_SC_F_KillSpearmen            IS_SC_OP2_KillOlogs
IS_DT_F_KillSpearmen            IS_SC_F_KillSupporters          IS_SC_OP2_KillSpearmen
IS_DT_F_KillSupporters          IS_SC_F_KillsWithoutAlarm       IS_SC_OP2_RapidStealth
IS_DT_F_KillsWithoutAlarm       IS_SC_F_MatchOverlord           IS_SC_OP2_SustainedAlarm
IS_DT_F_MountedKillsCaragor     IS_SC_F_MountedKillsCaragor     IS_SC_OP3_KillArchers
IS_DT_F_MountedKillsGraugapult  IS_SC_F_MountedKillsGraugapult  IS_SC_OP3_KillBerserkers
IS_DT_F_PoisonGrog              IS_SC_F_PoisonGrog              IS_SC_OP3_KillDefenders
IS_DT_F_RaiseArmy               IS_SC_F_RaiseArmy               IS_SC_OP3_KillOlogs
IS_DT_F_RangedKills             IS_SC_F_RangedKills             IS_SC_OP3_KillSpearmen
IS_DT_F_RapidStealth            IS_SC_F_RapidStealth            IS_SC_OP3_RapidStealth
IS_DT_F_ReleaseCaragors         IS_SC_F_ReleaseCaragors         IS_SC_OP3_SustainedAlarm
IS_DT_F_StealthKills            IS_SC_F_StealthKills            IS_SC_Retry_OP1
IS_DT_F_SustainedAlarm          IS_SC_F_SustainedAlarm          IS_SC_Retry_OP2
IS_DT_F_TrackDown               IS_SC_F_TrackDown               IS_SC_Retry_OP3
IS_DT_F_Trap                    IS_SC_F_Trap
IS_SC_F_BaitCaragors            IS_SC_F_VantagePoint
```

### Outpost missions, online vendetta versions

The same missions as the game offers them for an online vendetta.

```
IS_SC_OP1_Vendetta_KillArchers         IS_SC_Vendetta_Explosions
IS_SC_OP1_Vendetta_KillBerserkers      IS_SC_Vendetta_GraugDoor
IS_SC_OP1_Vendetta_KillDefenders       IS_SC_Vendetta_Grond
IS_SC_OP1_Vendetta_KillOlogs           IS_SC_Vendetta_InterceptSupplies
IS_SC_OP1_Vendetta_KillSpearmen        IS_SC_Vendetta_KillArchers
IS_SC_OP1_Vendetta_RapidStealth        IS_SC_Vendetta_KillBerserkers
IS_SC_OP1_Vendetta_SustainedAlarm      IS_SC_Vendetta_KillCaragors
IS_SC_OP2_Vendetta_KillArchers         IS_SC_Vendetta_KillDefenders
IS_SC_OP2_Vendetta_KillBerserkers      IS_SC_Vendetta_KillOlogs
IS_SC_OP2_Vendetta_KillDefenders       IS_SC_Vendetta_KillSpearmen
IS_SC_OP2_Vendetta_KillOlogs           IS_SC_Vendetta_KillSupporters
IS_SC_OP2_Vendetta_KillSpearmen        IS_SC_Vendetta_KillsWithoutAlarm
IS_SC_OP2_Vendetta_RapidStealth        IS_SC_Vendetta_MountedKillsCaragor
IS_SC_OP2_Vendetta_SustainedAlarm      IS_SC_Vendetta_MountedKillsGraugapult
IS_SC_OP3_Vendetta_KillArchers         IS_SC_Vendetta_PoisonGrog
IS_SC_OP3_Vendetta_KillBerserkers      IS_SC_Vendetta_RaiseArmy
IS_SC_OP3_Vendetta_KillDefenders       IS_SC_Vendetta_RangedKills
IS_SC_OP3_Vendetta_KillOlogs           IS_SC_Vendetta_RapidStealth
IS_SC_OP3_Vendetta_KillSpearmen        IS_SC_Vendetta_ReleaseCaragors
IS_SC_OP3_Vendetta_RapidStealth        IS_SC_Vendetta_StealthKills
IS_SC_OP3_Vendetta_SustainedAlarm      IS_SC_Vendetta_SustainedAlarm
IS_SC_Vendetta_BaitCaragors            IS_SC_Vendetta_TrackDown
IS_SC_Vendetta_BrandSupporters         IS_SC_Vendetta_Trap
IS_SC_Vendetta_CurseStatues            IS_SC_Vendetta_VantagePoint
IS_SC_Vendetta_EscapeDetection
```

### Nemesis missions

Executions, feasts, duels, trials, raids and the like between captains.

```
IS_BeastHunt_00         IS_Execution_00         IS_Raid_Supplies_02
IS_BeastHunt_01         IS_Execution_01         IS_Rescue_00
IS_BeastHunt_02         IS_Execution_02         IS_Rescue_01
IS_CampRaid_00          IS_Feast_00             IS_Rescue_02
IS_CampRaid_01          IS_Feast_01             IS_SpyGuardBetrayal_00
IS_CampRaid_02          IS_Feast_02             IS_SpyGuardBetrayal_01
IS_Caravan2Ambush_00    IS_GraugHeist_00        IS_SpyGuardBetrayal_02
IS_Caravan2Ambush_01    IS_GraugHeist_01        IS_SpyGuardBetrayal_03
IS_Caravan2Ambush_02    IS_Invasion_00          IS_SpyGuardBetrayal_04
IS_Chase_00             IS_Invasion_01          IS_SpyGuardBetrayal_05
IS_Chase_01             IS_Raid_Caragors_00     IS_Trial_00
IS_Chase_02             IS_Raid_Caragors_01     IS_Trial_01
IS_DarkHunt_00          IS_Raid_Caragors_02     IS_Trial_02
IS_DarkHunt_01          IS_Raid_Checkpoint_00   IS_Trial_Ghuls_00
IS_DarkHunt_02          IS_Raid_Checkpoint_01   IS_Trial_Ghuls_01
IS_Duel_00              IS_Raid_Checkpoint_02   IS_Trial_Ghuls_02
IS_Duel_01              IS_Raid_Supplies_00     IS_Trial_Graug_00
IS_Duel_02              IS_Raid_Supplies_01     IS_Trial_Graug_01
```

### Hunting missions

```
IS_Camp_00              IS_Drills_02            IS_Guard_Checkpoint_01
IS_Camp_01              IS_Execution1_00        IS_Guard_Checkpoint_02
IS_Camp_02              IS_Execution1_01        IS_Guard_Supplies_00
IS_Caravan1_00          IS_Execution1_02        IS_Guard_Supplies_01
IS_Caravan1_01          IS_FeastSingle_00       IS_Guard_Supplies_02
IS_Caravan1_02          IS_FeastSingle_01       IS_Guard_WarCouncil_00
IS_Chase1_00            IS_FeastSingle_02       IS_Guard_WarCouncil_01
IS_Chase1_01            IS_Guard_Caragors_00    IS_Guard_WarCouncil_02
IS_Chase1_02            IS_Guard_Caragors_01    IS_Lumberjacks_00
IS_Drills_00            IS_Guard_Caragors_02    IS_Lumberjacks_01
IS_Drills_01            IS_Guard_Checkpoint_00  IS_Lumberjacks_02
```

### Revenge versions

The Nemesis missions as the game offers them for revenge on a captain.

```
IS_Camp_00_Revenge              IS_Execution1_00_Revenge        IS_Guard_Checkpoint_00_Revenge
IS_Camp_01_Revenge              IS_Execution1_01_Revenge        IS_Guard_Checkpoint_01_Revenge
IS_Camp_02_Revenge              IS_Execution1_02_Revenge        IS_Guard_Checkpoint_02_Revenge
IS_Caravan1_00_Revenge          IS_FeastSingle_00_Revenge       IS_Guard_Supplies_00_Revenge
IS_Caravan1_01_Revenge          IS_FeastSingle_01_Revenge       IS_Guard_Supplies_01_Revenge
IS_Caravan1_02_Revenge          IS_FeastSingle_02_Revenge       IS_Guard_Supplies_02_Revenge
IS_Chase1_00_Revenge            IS_FeastSingle_UB_00            IS_Guard_WarCouncil_00_Revenge
IS_Chase1_01_Revenge            IS_FeastSingle_UB_01            IS_Guard_WarCouncil_01_Revenge
IS_Chase1_02_Revenge            IS_FeastSingle_UB_02            IS_Guard_WarCouncil_02_Revenge
IS_Drills_00_Revenge            IS_Guard_Caragors_00_Revenge    IS_Lumberjacks_00_Revenge
IS_Drills_01_Revenge            IS_Guard_Caragors_01_Revenge    IS_Lumberjacks_01_Revenge
IS_Drills_02_Revenge            IS_Guard_Caragors_02_Revenge    IS_Lumberjacks_02_Revenge
```

### Online vendettas

```
IS_Camp_00_Vendetta              IS_Drills_02_Vendetta            IS_Guard_Checkpoint_01_Vendetta
IS_Camp_01_Vendetta              IS_Execution1_00_Vendetta        IS_Guard_Checkpoint_02_Vendetta
IS_Camp_02_Vendetta              IS_Execution1_01_Vendetta        IS_Guard_Supplies_00_Vendetta
IS_Caravan1_00_Vendetta          IS_Execution1_02_Vendetta        IS_Guard_Supplies_01_Vendetta
IS_Caravan1_01_Vendetta          IS_FeastSingle_00_Vendetta       IS_Guard_Supplies_02_Vendetta
IS_Caravan1_02_Vendetta          IS_FeastSingle_01_Vendetta       IS_Guard_WarCouncil_00_Vendetta
IS_Chase1_00_Vendetta            IS_FeastSingle_02_Vendetta       IS_Guard_WarCouncil_01_Vendetta
IS_Chase1_01_Vendetta            IS_Guard_Caragors_00_Vendetta    IS_Guard_WarCouncil_02_Vendetta
IS_Chase1_02_Vendetta            IS_Guard_Caragors_01_Vendetta    IS_Lumberjacks_00_Vendetta
IS_Drills_00_Vendetta            IS_Guard_Caragors_02_Vendetta    IS_Lumberjacks_01_Vendetta
IS_Drills_01_Vendetta            IS_Guard_Checkpoint_00_Vendetta  IS_Lumberjacks_02_Vendetta
```

### Online vendetta starts

```
IS_Vendetta_00  IS_Vendetta_02  IS_Vendetta_04
IS_Vendetta_01  IS_Vendetta_03
```

### Tribe fights

```
IS_TribeBat_Outlaw_00       IS_TribeFight_Outlaw_01     IS_TribeFight_Slaughter_01
IS_TribeBat_Slaughter_00    IS_TribeFight_Outlaw_02     IS_TribeFight_Slaughter_02
IS_TribeFight_Outlaw_00     IS_TribeFight_Slaughter_00
```

### Fight pits

```
IS_Gauntlet   IS_Gauntlet2  IS_Gauntlet3
```

### Others

```
IS_Arena        IS_ArenaOnline
```

## Gorgoroth (`volcano`)

### Outpost and fort missions

Kill so many of one kind, then the chief comes out. The kind `host` was made for.

```
VO_DT_Challenge_00              VO_SC_F_BrandSupporters         VO_SC_OP1_KillArchers
VO_DT_F_BaitCaragors            VO_SC_F_EscapeDetection         VO_SC_OP1_KillBerserkers
VO_DT_F_BrandSupporters         VO_SC_F_Explosions              VO_SC_OP1_KillDefenders
VO_DT_F_Explosions              VO_SC_F_GraugDoor               VO_SC_OP1_KillOlogs
VO_DT_F_GraugDoor               VO_SC_F_Grond                   VO_SC_OP1_KillSpearmen
VO_DT_F_Grond                   VO_SC_F_KillArchers             VO_SC_OP1_RapidStealth
VO_DT_F_KillArchers             VO_SC_F_KillBerserkers          VO_SC_OP1_SustainedAlarm
VO_DT_F_KillBerserkers          VO_SC_F_KillCaragors            VO_SC_OP2_KillArchers
VO_DT_F_KillCaragors            VO_SC_F_KillDefenders           VO_SC_OP2_KillBerserkers
VO_DT_F_KillDefenders           VO_SC_F_KillOlogs               VO_SC_OP2_KillDefenders
VO_DT_F_KillOlogs               VO_SC_F_KillSpearmen            VO_SC_OP2_KillOlogs
VO_DT_F_KillSpearmen            VO_SC_F_KillSupporters          VO_SC_OP2_KillSpearmen
VO_DT_F_KillSupporters          VO_SC_F_KillsWithoutAlarm       VO_SC_OP2_RapidStealth
VO_DT_F_KillsWithoutAlarm       VO_SC_F_MatchOverlord           VO_SC_OP2_SustainedAlarm
VO_DT_F_MountedKillsCaragor     VO_SC_F_MountedKillsCaragor     VO_SC_OP3_KillArchers
VO_DT_F_MountedKillsGraugapult  VO_SC_F_MountedKillsGraugapult  VO_SC_OP3_KillBerserkers
VO_DT_F_PoisonGrog              VO_SC_F_PoisonGrog              VO_SC_OP3_KillDefenders
VO_DT_F_RaiseArmy               VO_SC_F_RaiseArmy               VO_SC_OP3_KillOlogs
VO_DT_F_RangedKills             VO_SC_F_RangedKills             VO_SC_OP3_KillSpearmen
VO_DT_F_RapidStealth            VO_SC_F_RapidStealth            VO_SC_OP3_RapidStealth
VO_DT_F_ReleaseCaragors         VO_SC_F_ReleaseCaragors         VO_SC_OP3_SustainedAlarm
VO_DT_F_StealthKills            VO_SC_F_StealthKills            VO_SC_Retry_OP1
VO_DT_F_SustainedAlarm          VO_SC_F_SustainedAlarm          VO_SC_Retry_OP2
VO_DT_F_TrackDown               VO_SC_F_TrackDown               VO_SC_Retry_OP3
VO_DT_F_Trap                    VO_SC_F_Trap
VO_SC_F_BaitCaragors            VO_SC_F_VantagePoint
```

### Outpost missions, online vendetta versions

The same missions as the game offers them for an online vendetta.

```
VO_SC_OP1_Vendetta_KillArchers         VO_SC_Vendetta_Explosions
VO_SC_OP1_Vendetta_KillBerserkers      VO_SC_Vendetta_GraugDoor
VO_SC_OP1_Vendetta_KillDefenders       VO_SC_Vendetta_Grond
VO_SC_OP1_Vendetta_KillOlogs           VO_SC_Vendetta_InterceptSupplies
VO_SC_OP1_Vendetta_KillSpearmen        VO_SC_Vendetta_KillArchers
VO_SC_OP1_Vendetta_RapidStealth        VO_SC_Vendetta_KillBerserkers
VO_SC_OP1_Vendetta_SustainedAlarm      VO_SC_Vendetta_KillCaragors
VO_SC_OP2_Vendetta_KillArchers         VO_SC_Vendetta_KillDefenders
VO_SC_OP2_Vendetta_KillBerserkers      VO_SC_Vendetta_KillOlogs
VO_SC_OP2_Vendetta_KillDefenders       VO_SC_Vendetta_KillSpearmen
VO_SC_OP2_Vendetta_KillOlogs           VO_SC_Vendetta_KillSupporters
VO_SC_OP2_Vendetta_KillSpearmen        VO_SC_Vendetta_KillsWithoutAlarm
VO_SC_OP2_Vendetta_RapidStealth        VO_SC_Vendetta_MountedKillsCaragor
VO_SC_OP2_Vendetta_SustainedAlarm      VO_SC_Vendetta_MountedKillsGraugapult
VO_SC_OP3_Vendetta_KillArchers         VO_SC_Vendetta_PoisonGrog
VO_SC_OP3_Vendetta_KillBerserkers      VO_SC_Vendetta_RaiseArmy
VO_SC_OP3_Vendetta_KillDefenders       VO_SC_Vendetta_RangedKills
VO_SC_OP3_Vendetta_KillOlogs           VO_SC_Vendetta_RapidStealth
VO_SC_OP3_Vendetta_KillSpearmen        VO_SC_Vendetta_ReleaseCaragors
VO_SC_OP3_Vendetta_RapidStealth        VO_SC_Vendetta_StealthKills
VO_SC_OP3_Vendetta_SustainedAlarm      VO_SC_Vendetta_SustainedAlarm
VO_SC_Vendetta_BaitCaragors            VO_SC_Vendetta_TrackDown
VO_SC_Vendetta_BrandSupporters         VO_SC_Vendetta_Trap
VO_SC_Vendetta_CurseStatues            VO_SC_Vendetta_VantagePoint
VO_SC_Vendetta_EscapeDetection
```

### Nemesis missions

Executions, feasts, duels, trials, raids and the like between captains.

```
VO_BeastHunt_00         VO_Execution_02         VO_Rescue_00
VO_BeastHunt_01         VO_Feast_00             VO_Rescue_01
VO_BeastHunt_02         VO_Feast_01             VO_Rescue_02
VO_CampRaid_00          VO_Feast_02             VO_SpyGuardBetrayal_00
VO_CampRaid_01          VO_GraugHeist_00        VO_SpyGuardBetrayal_01
VO_CampRaid_02          VO_GraugHeist_01        VO_SpyGuardBetrayal_02
VO_Chase_00             VO_Invasion_00          VO_SpyGuardBetrayal_03
VO_Chase_01             VO_Invasion_01          VO_SpyGuardBetrayal_04
VO_Chase_02             VO_Raid_Caragors_00     VO_SpyGuardBetrayal_05
VO_DarkHunt_00          VO_Raid_Caragors_01     VO_Trial_00
VO_DarkHunt_01          VO_Raid_Caragors_02     VO_Trial_01
VO_DarkHunt_02          VO_Raid_Checkpoint_00   VO_Trial_02
VO_Duel_00              VO_Raid_Checkpoint_01   VO_Trial_Ghuls_00
VO_Duel_01              VO_Raid_Checkpoint_02   VO_Trial_Ghuls_01
VO_Duel_02              VO_Raid_Supplies_00     VO_Trial_Ghuls_02
VO_Execution_00         VO_Raid_Supplies_01     VO_Trial_Graug_00
VO_Execution_01         VO_Raid_Supplies_02     VO_Trial_Graug_01
```

### Hunting missions

```
VO_Camp_00              VO_Drills_02            VO_Guard_Checkpoint_01
VO_Camp_01              VO_Execution1_00        VO_Guard_Checkpoint_02
VO_Camp_02              VO_Execution1_01        VO_Guard_Supplies_00
VO_Caravan1_00          VO_Execution1_02        VO_Guard_Supplies_01
VO_Caravan1_01          VO_FeastSingle_00       VO_Guard_Supplies_02
VO_Caravan1_02          VO_FeastSingle_01       VO_Guard_WarCouncil_00
VO_Chase1_00            VO_FeastSingle_02       VO_Guard_WarCouncil_01
VO_Chase1_01            VO_Guard_Caragors_00    VO_Guard_WarCouncil_02
VO_Chase1_02            VO_Guard_Caragors_01    VO_Lumberjacks_00
VO_Drills_00            VO_Guard_Caragors_02    VO_Lumberjacks_01
VO_Drills_01            VO_Guard_Checkpoint_00  VO_Lumberjacks_02
```

### Revenge versions

The Nemesis missions as the game offers them for revenge on a captain.

```
VO_Camp_00_Revenge              VO_Execution1_00_Revenge        VO_Guard_Checkpoint_00_Revenge
VO_Camp_01_Revenge              VO_Execution1_01_Revenge        VO_Guard_Checkpoint_01_Revenge
VO_Camp_02_Revenge              VO_Execution1_02_Revenge        VO_Guard_Checkpoint_02_Revenge
VO_Caravan1_00_Revenge          VO_FeastSingle_00_Revenge       VO_Guard_Supplies_00_Revenge
VO_Caravan1_01_Revenge          VO_FeastSingle_01_Revenge       VO_Guard_Supplies_01_Revenge
VO_Caravan1_02_Revenge          VO_FeastSingle_02_Revenge       VO_Guard_Supplies_02_Revenge
VO_Chase1_00_Revenge            VO_FeastSingle_UB_00            VO_Guard_WarCouncil_00_Revenge
VO_Chase1_01_Revenge            VO_FeastSingle_UB_01            VO_Guard_WarCouncil_01_Revenge
VO_Chase1_02_Revenge            VO_FeastSingle_UB_02            VO_Guard_WarCouncil_02_Revenge
VO_Drills_00_Revenge            VO_Guard_Caragors_00_Revenge    VO_Lumberjacks_00_Revenge
VO_Drills_01_Revenge            VO_Guard_Caragors_01_Revenge    VO_Lumberjacks_01_Revenge
VO_Drills_02_Revenge            VO_Guard_Caragors_02_Revenge    VO_Lumberjacks_02_Revenge
```

### Online vendettas

```
VO_Camp_00_Vendetta              VO_Drills_02_Vendetta            VO_Guard_Checkpoint_01_Vendetta
VO_Camp_01_Vendetta              VO_Execution1_00_Vendetta        VO_Guard_Checkpoint_02_Vendetta
VO_Camp_02_Vendetta              VO_Execution1_01_Vendetta        VO_Guard_Supplies_00_Vendetta
VO_Caravan1_00_Vendetta          VO_Execution1_02_Vendetta        VO_Guard_Supplies_01_Vendetta
VO_Caravan1_01_Vendetta          VO_FeastSingle_00_Vendetta       VO_Guard_Supplies_02_Vendetta
VO_Caravan1_02_Vendetta          VO_FeastSingle_01_Vendetta       VO_Guard_WarCouncil_00_Vendetta
VO_Chase1_00_Vendetta            VO_FeastSingle_02_Vendetta       VO_Guard_WarCouncil_01_Vendetta
VO_Chase1_01_Vendetta            VO_Guard_Caragors_00_Vendetta    VO_Guard_WarCouncil_02_Vendetta
VO_Chase1_02_Vendetta            VO_Guard_Caragors_01_Vendetta    VO_Lumberjacks_00_Vendetta
VO_Drills_00_Vendetta            VO_Guard_Caragors_02_Vendetta    VO_Lumberjacks_01_Vendetta
VO_Drills_01_Vendetta            VO_Guard_Checkpoint_00_Vendetta  VO_Lumberjacks_02_Vendetta
```

### Online vendetta starts

```
VO_Vendetta_00  VO_Vendetta_02  VO_Vendetta_04
VO_Vendetta_01  VO_Vendetta_03
```

### Tribe fights

```
VO_TribeBat_Outlaw_00       VO_TribeFight_Outlaw_01     VO_TribeFight_Slaughter_01
VO_TribeBat_Slaughter_00    VO_TribeFight_Outlaw_02     VO_TribeFight_Slaughter_02
VO_TribeFight_Outlaw_00     VO_TribeFight_Slaughter_00
```

### Fight pits

```
VO_Gauntlet   VO_Gauntlet2  VO_Gauntlet3
```

### Others

```
VO_Arena        VO_ArenaOnline
```
