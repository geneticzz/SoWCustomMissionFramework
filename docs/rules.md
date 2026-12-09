# Counting rules

These are the names a `rule` line takes. A rule tells the game what moves the mission's counter.
The names come from the game's own list (`Quest/AutoObjectives`), 913 in all.
Leave the `rule` line out and the mission counts every enemy you kill.

## Good ones to start with

| Rule | What it counts |
|---|---|
| `PlayerKill_AnyKill_Enemy` | Every enemy you kill. The default. |
| `PlayerKill_AnyKill` | Everything you kill, your own followers included. |
| `PlayerKill_AllMeleeKills` | Melee kills: sword attacks, executions, ground finishers. |
| `PlayerKill_AllRangedKills` | Ranged kills: the bow, shadow strikes included. |
| `PlayerKill_AllStealthKills` | Stealth kills, brutalize included. |
| `PlayerKillWith_Headshots` | Headshot kills. |
| `PlayerKillWith_Executions` | Kills by execution. |
| `PlayerKillWith_ShadowStrike` | Kills by shadow strike. |
| `PlayerKill_WhileMounted` | Kills while you ride a beast. |
| `PlayerKill_Orc` | Kills of orcs. `PlayerKill_Olog` is for Olog-hai, `PlayerKill_OrcOrOlog` for both. |
| `PlayerKill_Archer` | Kills of archers. Same idea: `PlayerKill_Defender`, `PlayerKill_Infantry`, `PlayerKill_Spearmen`. |
| `PlayerKill_Beast` | Kills of any beast. One kind only: `PlayerKill_Caragor`, `PlayerKill_Graug`, `PlayerKill_Drake`, `PlayerKill_Ghul`. |
| `PlayerKill_Target_OnFire` | Kills of an enemy that is burning. `PlayerKill_Target_Poisoned` is the same for poison. |
| `PlayerKill_While_LowHealth` | Kills while your health is under a quarter. `PlayerKill_While_FullHealth` is the opposite. |

A kill rule whose name ends in a region (`_Island`, `_MinasIthil`, `_MinasMorgul`, `_MtnPass`, `_SnowMtn`,
`_Volcano`) counts in that region only.

## All of them

Most names say what they count. Many count something other than kills: hits, brands, recruits and more.
The others can be tried: put the name on the `rule` line and watch the counter. If it does not move,
pick another.

### AI (13)

```
AI_Ally_HitTarget_Enemy                AI_HitTarget_Lifesteal_RecklessAoE
AI_Ally_HitTarget_Enemy_NotPitFighter  AI_HitTarget_Player
AI_Balrog_BeginFlee                    AI_OnFire
AI_Blinded                             AI_Pinned
AI_Frozen                              AI_Poisoned
AI_HitPlayer                           AI_Resurrected
AI_HitTarget_Lifesteal
```

### AIFlee (8)

```
AIFlee_Island               AIFlee_OrcOrOlog            AIFlee_Target_Captain
AIFlee_MinasMorgul          AIFlee_OrcOrOlog_Brutalize  AIFlee_Volcano
AIFlee_MtnPass              AIFlee_SnowMtn
```

### ApplyBuff (12)

```
ApplyBuff_Cursed                            ApplyBuff_Poisoned_byBarrel
ApplyBuff_Cursed_Target_Beast               ApplyBuff_Poisoned_Enemy_Any_ExceptInfight
ApplyBuff_Cursed_While_Mounted              ApplyBuff_Poisoned_FromPuke
ApplyBuff_Cursed_While_WrathFull            ApplyBuff_Poisoned_Target_Beast
ApplyBuff_Poisoned                          ApplyBuff_Poisoned_While_Mounted
ApplyBuff_Poisoned_Any                      ApplyBuff_Poisoned_While_WrathFull
```

### ApplyState (19)

```
ApplyState_Burning_FromAlliedMonster    ApplyState_Mnt_Graug_Freeze
ApplyState_Fire                         ApplyState_Mnt_Graug_Freeze_Capt
ApplyState_Fire_Enemy                   ApplyState_Pinned
ApplyState_Fire_Target_Beast            ApplyState_Poisoned_BF
ApplyState_Fire_While_Mounted           ApplyState_Poisoned_BF_While_HealthLow
ApplyState_Fire_While_WrathFull         ApplyState_Poisoned_BF_While_Mounted
ApplyState_Freeze                       ApplyState_Poisoned_BF_While_WrathFull
ApplyState_Freeze_Captain               ApplyState_Poisoned_Target_Beast
ApplyState_Freeze_While_WrathFull       ApplyState_Wknd_Captain
ApplyState_Frozen
```

### CB (22)

```
CB_AttackWith_StealthDrain                    CB_HitTarget_Executions_SnowMtn
CB_Dominate                                   CB_HitTarget_Executions_Target_Archer
CB_Dominate_Conquest                          CB_HitTarget_Executions_Target_Beast
CB_Drain                                      CB_HitTarget_Executions_Target_Captain
CB_Drain_TargetCursed                         CB_HitTarget_Executions_Target_CurseCaptain
CB_Hit_Execute_Trgt_Captain_While_LowHealth   CB_HitTarget_Executions_Target_FireCaptain
CB_Hit_Execute_While_LowHealth                CB_HitTarget_Executions_Target_Frozen
CB_HitTarget_Executions                       CB_HitTarget_Executions_Target_PoisonCaptain
CB_HitTarget_Executions_Island                CB_HitTarget_Executions_Vendetta
CB_HitTarget_Executions_MinasIthil            CB_HitTarget_Executions_Volcano
CB_HitTarget_Executions_MtnPass               CB_KillWith_Executions_Conquest
```

### CompleteQuest (13)

```
CompleteQuest_Conquest                   CompleteQuest_OnlineVendetta_Island
CompleteQuest_Conquest_Island            CompleteQuest_OnlineVendetta_MinasIthil
CompleteQuest_Conquest_MinasIthil        CompleteQuest_OnlineVendetta_MtnPass
CompleteQuest_Conquest_MtnPass           CompleteQuest_OnlineVendetta_SnowMtn
CompleteQuest_Conquest_SnowMtn           CompleteQuest_OnlineVendetta_Volcano
CompleteQuest_Conquest_Volcano           CompleteQuest_Revenge
CompleteQuest_OnlineVendetta
```

### DLC3 (15)

```
DLC3_Blind                                  DLC3_HitGraugWithExplosions
DLC3_Blind_Frozen                           DLC3_Kill_Blinded
DLC3_Blind_OnFire                           DLC3_Kill_PrevBlinded
DLC3_Blind_Poisoned                         DLC3_LightTraps
DLC3_Blind_RecentlyHitByLightTrap           DLC3_PlayerAttack_GameChangerStart
DLC3_BlindGhuls                             DLC3_PlayerPerformAttack_LightExplodeChord
DLC3_BlindOrcs                              DLC3_SpiderKillOrc
DLC3_GrenadeThrowAtGraug
```

### DLC4 (28)

```
DLC4_B30_ShootOverlord                       DLC4_SotP_EaglesEyrie_BirdOfPrey_Auto
DLC4_D4INT_Landing                           DLC4_SotP_ExplodeMines_Auto
DLC4_IfAloneCheck_AllyNearby                 DLC4_SotP_FillMight_Auto
DLC4_Player_EnterLowHealth_HasHealthPack     DLC4_SotP_HitUruksWithAoEStun_Auto
DLC4_Player_EnterLowHealth_NoLastChance      DLC4_SotP_HitUruksWithTalonStrike_Auto
DLC4_PlayerKill_AllStealthKills              DLC4_SotP_IgniteFrozenUruks_Auto
DLC4_PLBarKill_AerialRanged_ConBomb          DLC4_SotP_KillOrcWhileMounted_Auto
DLC4_PLBarKill_AerialRanged_FirAmmo          DLC4_SotP_PlayerExecuteCaptain
DLC4_PLBarKill_AerialRanged_FirBomb          DLC4_SotP_StealthChainOrcs_Helper_Auto
DLC4_PLBarKill_AerialRanged_NorAmmo          DLC4_SotP_StealthChainOrcs_HelperReset_Auto
DLC4_PLBarKill_AerialRanged_PoiAmmo          DLC4_SotP_StealthKillCaragors_Auto
DLC4_PLBarKill_AerialRanged_PoiBomb          DLC4_SotP_TargetItem_GlaiveKill_Auto
DLC4_RES_ShieldCharge                        DLC4_UseHealthPack
DLC4_ShootBait_Auto                          DLC4_WyrmKillOrc
```

### DoorPuzzle (5)

```
DoorPuzzle_Island      DoorPuzzle_MtnPass     DoorPuzzle_Volcano
DoorPuzzle_MinasIthil  DoorPuzzle_SnowMtn
```

### FM (25)

```
FM_Brand_Auto                     FM_MountedKills_Auto
FM_CaptureTimed                   FM_PlayerBrand_Drake
FM_CombatExecution_Auto           FM_PlayerBrand_Graug
FM_Counter_Auto                   FM_PlayerKill_Graug
FM_DominateCaptains_Auto          FM_PlayerKill_WhileMounted_Drake
FM_Fear_Auto                      FM_PlayerKill_WhileMounted_Graug
FM_InfightingKills                FM_PreventCaptureTimed
FM_KillBerserkers_Auto            FM_RangedKills
FM_KillDefenders_Auto             FM_Resurrected_Auto
FM_KillInfantry_Auto              FM_ShadowStrikes_Auto
FM_KillOlogs_Auto                 FM_StealthKills
FM_KillSapper_Auto                FM_Traps
FM_KillSpearmen_Auto
```

### FollowerKill (5)

```
FollowerKill_HasEasterling_ET_HealthOnKill  FollowerKill_Target_OnFire
FollowerKill_OrcOlog                        FollowerKill_Target_Poisoned
FollowerKill_Target_Cursed
```

### GondorCollectible (5)

```
GondorCollectible_Island      GondorCollectible_MtnPass     GondorCollectible_Volcano
GondorCollectible_MinasIthil  GondorCollectible_SnowMtn
```

### Kill (6)

```
Kill_Any           Kill_AnyEnemy      Kill_UndeadAlly
Kill_AnyAlly       Kill_EnemyCaptain  Kill_WithFire
```

### Player (78)

```
Player_AllMeleeBrands                  Player_HitCounter40
Player_AllRangedBrands                 Player_HitCounterIncrement
Player_AllStealthBrands                Player_HitCounterLose100
Player_AnyAttack_HealthAbovePCT50      Player_HitCounterReset
Player_AnyAttack_NotCursed             Player_HitCounterThreshold
Player_AnyBeastEat                     Player_HitCounterThresholdMounted
Player_AnyBrand                        Player_HitTarget_WrathFull
Player_Blaze_ABChord_Blind7            Player_Ignite_LightShieldFire5
Player_BrandFromAbove                  Player_InstantHOG
Player_CaragorEat                      Player_LedgeBrand
Player_CombatBrand                     Player_LightTrap_Blind4
Player_Counter                         Player_MountBeast
Player_Counter_InTimingWindow          Player_OnFire
Player_Counter_While_FullMight         Player_Poisoned
Player_Counter_While_FullWrath         Player_Recruit
Player_Counter_While_OnFire            Player_Recruit_Conquest
Player_Counter_While_Poisoned          Player_Recruit_Island
Player_Dominate                        Player_Recruit_MinasIthil
Player_Dominate_Conquest               Player_Recruit_MntPass
Player_Dominate_OnlineVendetta_Lvl20+  Player_Recruit_SnwMnt
Player_Drain                           Player_Recruit_Volcano
Player_Drain_Beast                     Player_RecruitCaptain_Island
Player_Drain_Captain                   Player_RecruitCaptain_MinasIthil
Player_Drain_TargetCursed              Player_RecruitCaptain_MtnPass
Player_Drain_Worm                      Player_RecruitCaptain_SnowMtn
Player_DrainBrand                      Player_RecruitCaptain_Volcano
Player_EndGameChanger                  Player_RemoveCurse_Ally
Player_Freeze_FromPinningShot          Player_RemoveOnFire_Ally
Player_Headshot_Ignite5                Player_RemovePoison_Ally
Player_HitCounter100                   Player_SetOnFire
Player_HitCounter20                    Player_ShadowBrand
Player_HitCounter25_Conquest           Player_ShadowStrike
Player_HitCounter25_Island             Player_Shame_Island
Player_HitCounter25_MinasIthil         Player_Shame_MinasIthil
Player_HitCounter25_MtnPass            Player_Shame_MtnPass
Player_HitCounter25_SnowMtn            Player_Shame_SnowMtn
Player_HitCounter25_Volcano            Player_Shame_Volcano
Player_HitCounter30                    Player_StealthBrand
Player_HitCounter35                    Player_StepInFirePit
```

### PlayerAttack (25)

```
PlayerAttack_AnyAttack_FactionMember
PlayerAttack_AnyAttack_NotFactionMember_OrcOlog
PlayerAttack_AnyAttack_NotFlurryQuickThrowDoT
PlayerAttack_AnyAttack_NotStepBack
PlayerAttack_AnyStealthAttempt
PlayerAttack_Archer
PlayerAttack_Berserker
PlayerAttack_Caragor
PlayerAttack_Defender
PlayerAttack_Drake
PlayerAttack_Ghul
PlayerAttack_Graug
PlayerAttack_HPLow_AnyAtk_OrcOlogMountable
PlayerAttack_HPLow_Melee_OrcOlogMountable
PlayerAttack_Infantry
PlayerAttack_Olog
PlayerAttack_RangedAttack_Charged
PlayerAttack_RangedAttack_FactionMember
PlayerAttack_Recruit
PlayerAttack_Recruit_Conquest
PlayerAttack_Shadowstrike_Target_Riding
PlayerAttack_Shame
PlayerAttack_Shame_OnlineVendetta_Lvl40+
PlayerAttack_Spearmen
PlayerAttack_SuperShame_OnlineVendetta_Lvl55+
```

### PlayerBrand (11)

```
PlayerBrand_Archer     PlayerBrand_Drake      PlayerBrand_Olog
PlayerBrand_Berserker  PlayerBrand_Ghul       PlayerBrand_OrcOrOlog
PlayerBrand_Caragor    PlayerBrand_Graug      PlayerBrand_Spearmen
PlayerBrand_Defender   PlayerBrand_Infantry
```

### PlayerHit (51)

```
PlayerHit_AOEMultiTarget
PlayerHit_BrutalStealth
PlayerHit_Crit_TargetCursed
PlayerHit_Crit_TargetFrozen
PlayerHit_Crit_TargetOnFire
PlayerHit_Crit_TargetPoisoned
PlayerHit_CritBonusDamage_NOT_FlurryFinisher
PlayerHit_Critical_WhileCursed
PlayerHit_Critical_WhileOnFire
PlayerHit_Critical_WhilePoisoned
PlayerHit_CriticalBonusDamage
PlayerHit_CriticalBonusDamage_Melee
PlayerHit_Daggers
PlayerHit_Enemies_FireTrap5
PlayerHit_Execute_Trgt_Captain_While_Cursed
PlayerHit_Execute_Trgt_Captain_While_LowHealth
PlayerHit_Execute_While_Cursed
PlayerHit_Execute_While_LowHealth
PlayerHit_FlurryFinisher
PlayerHit_Headshots
PlayerHit_Headshots_Conquest
PlayerHit_Headshots_Target_Enemy
PlayerHit_Headshots_Vendetta
PlayerHit_LC
PlayerHit_LC_Perfect
PlayerHit_Melee
PlayerHit_Melee_CriticalBonusDamage
PlayerHit_Melee_Target_Blinded
PlayerHit_QuickStunFinalHit
PlayerHit_Quickthrow
PlayerHit_Quickthrow_FullMight
PlayerHit_Quickthrow_Pinned
PlayerHit_Quickthrow_Target_Fleeing
PlayerHit_Quickthrow_Target_Frozen
PlayerHit_Quickthrow_Target_OnFire
PlayerHit_Quickthrow_Target_Poisoned
PlayerHit_Ranged
PlayerHit_Shanks
PlayerHit_ShoulderCharge
PlayerHit_SlideKick
PlayerHit_Stealth
PlayerHit_StealthAttack_Target_Captain
PlayerHit_StealthAttack_Target_Captain_Cursed
PlayerHit_StealthAttack_Target_Captain_Frozen
PlayerHit_StealthAttack_Target_Captain_OnFire
PlayerHit_StealthAttack_Target_Captain_Poisoned
PlayerHit_StealthAttack_Target_Cursed
PlayerHit_StealthAttack_Target_Frozen
PlayerHit_StealthAttack_Target_OnFire
PlayerHit_StealthAttack_Target_Poisoned
PlayerHit_Sword
```

### PlayerHitTarget (31)

```
PlayerHitTarget_BrutalExecutions
PlayerHitTarget_Executions
PlayerHitTarget_Executions_Island
PlayerHitTarget_Executions_MinasIthil
PlayerHitTarget_Executions_MtnPass
PlayerHitTarget_Executions_SnowMtn
PlayerHitTarget_Executions_Target_Archer
PlayerHitTarget_Executions_Target_Beast
PlayerHitTarget_Executions_Target_Captain
PlayerHitTarget_Executions_Target_CurseCaptain
PlayerHitTarget_Executions_Target_FireCaptain
PlayerHitTarget_Executions_Target_Frozen
PlayerHitTarget_Executions_Target_PoisonCaptain
PlayerHitTarget_Executions_Vendetta
PlayerHitTarget_Executions_Volcano
PlayerHitTarget_Executions_While_Cursed
PlayerHitTarget_Glaive
PlayerHitTarget_Headshots
PlayerHitTarget_Headshots_Beasts
PlayerHitTarget_Headshots_Island
PlayerHitTarget_Headshots_MinasIthil
PlayerHitTarget_Headshots_MtnPass
PlayerHitTarget_Headshots_NoFocus
PlayerHitTarget_Headshots_SnowMtn
PlayerHitTarget_Headshots_Target_Cursed
PlayerHitTarget_Headshots_Target_Frozen
PlayerHitTarget_Headshots_Target_OnFire
PlayerHitTarget_Headshots_Target_Poisoned
PlayerHitTarget_Headshots_Volcano
PlayerHitTarget_Quickthrow_Target_OnFire
PlayerHitTarget_Quickthrow_Target_Poisoned
```

### PlayerKill (229)

```
PlayerKill_AerialAllRangedKills
PlayerKill_AerialRanged_OnlineVendetta_Lvl40+
PlayerKill_AllMeleeKills
PlayerKill_AllRangedKills
PlayerKill_AllRangedKills_LastShot
PlayerKill_AllRangedKills_Target_Captain
PlayerKill_AllRangedKills_Target_Cursed
PlayerKill_AllRangedKills_Target_Frozen
PlayerKill_AllRangedKills_Target_OnFire
PlayerKill_AllRangedKills_Target_Poisoned
PlayerKill_AllRangedKills_While_FullHealth
PlayerKill_AllRangedKills_While_FullMight
PlayerKill_AllRangedKills_While_FullWrath
PlayerKill_AllRangedKills_While_GameChanger
PlayerKill_AllRangedKills_While_LowHealth
PlayerKill_AllRangedKills_While_Mounted
PlayerKill_AllRangedKills_While_NoFocus
PlayerKill_AllStealthKill_TrgtCptn_WhileVanish
PlayerKill_AllStealthKills
PlayerKill_AllStealthKills_Target_Archer
PlayerKill_AllStealthKills_Target_Blinded
PlayerKill_AllStealthKills_Target_Captain
PlayerKill_AllStealthKills_TargetFrozen
PlayerKill_AllStealthKills_Vendetta
PlayerKill_AnyBrutalize_OnlineVendetta_Lvl55+
PlayerKill_AnyKill
PlayerKill_AnyKill_Ally_NotRecentDecimateFollwr
PlayerKill_AnyKill_CurseCaptain
PlayerKill_AnyKill_DarkTribe
PlayerKill_AnyKill_Enemy
PlayerKill_AnyKill_FactionMember
PlayerKill_AnyKill_FactionMember_10sec
PlayerKill_AnyKill_FactionMember_Lvl45
PlayerKill_AnyKill_FeralTribe
PlayerKill_AnyKill_FireCaptain
PlayerKill_AnyKill_Frozen
PlayerKill_AnyKill_MachineTribe
PlayerKill_AnyKill_MauraderTribe
PlayerKill_AnyKill_MysticTribe
PlayerKill_AnyKill_NonFactionMember
PlayerKill_AnyKill_Not_CBCombo
PlayerKill_AnyKill_NotBranded
PlayerKill_AnyKill_OutlawTribe
PlayerKill_AnyKill_PerfectLC_C3
PlayerKill_AnyKill_PoisonCaptain
PlayerKill_AnyKill_PrevStateFrozen
PlayerKill_AnyKill_SlaughterTribe
PlayerKill_AnyKill_TerrorTribe
PlayerKill_AnyKill_WarmongerTribe
PlayerKill_Archer
PlayerKill_Archer_Island
PlayerKill_Archer_MinasMorgul
PlayerKill_Archer_MtnPass
PlayerKill_Archer_SnowMtn
PlayerKill_Archer_Volcano
PlayerKill_Assassin
PlayerKill_Beast
PlayerKill_Beastmaster
PlayerKill_Berserker
PlayerKill_BlindedEnemy
PlayerKill_BowQuickshot
PlayerKill_Captain_Poisoned
PlayerKill_Captain_WhileAtFullHealth
PlayerKill_Captains_OnlineConquest
PlayerKill_Caragor
PlayerKill_Caragor_Island
PlayerKill_Caragor_MinasMorgul
PlayerKill_Caragor_MtnPass
PlayerKill_Caragor_SnowMtn
PlayerKill_Caragor_Volcano
PlayerKill_CombatMaster
PlayerKill_Commander
PlayerKill_Decapitate_FactionMember
PlayerKill_Defender
PlayerKill_Defender_Island
PlayerKill_Defender_MinasMorgul
PlayerKill_Defender_MtnPass
PlayerKill_Defender_SnowMtn
PlayerKill_Defender_Volcano
PlayerKill_Destroyer
PlayerKill_Drake
PlayerKill_Drake_Island
PlayerKill_Drake_MinasIthil
PlayerKill_Drake_MtnPass
PlayerKill_Drake_SnowMtn
PlayerKill_Drake_Volcano
PlayerKill_DrakeFire
PlayerKill_DrakeNonAlly_WhileMounted_Graug
PlayerKill_DuringGameChanger
PlayerKill_FactionMember_Target_Frozen
PlayerKill_FactionMember_Target_OnFire
PlayerKill_FactionMember_Target_WasFrozen
PlayerKill_FactionMember_While_GameChanger
PlayerKill_FactionMember_While_LowHealth
PlayerKill_FactionMember_While_Mounted
PlayerKill_FactionMember_While_Poisoned
PlayerKill_FrozenBeforeExecute
PlayerKill_Ghul
PlayerKill_GhulRare
PlayerKill_Graug
PlayerKill_Graug_Island
PlayerKill_Graug_MinasMorgul
PlayerKill_Graug_MtnPass
PlayerKill_Graug_SnowMtn
PlayerKill_Graug_Volcano
PlayerKill_GraugNonAlly_WhileMounted_Caragor
PlayerKill_GraugNonAlly_WhileMounted_Drake
PlayerKill_GraugRockKill_Auto
PlayerKill_HeadExplode
PlayerKill_HoGKill
PlayerKill_Infantry
PlayerKill_Marksman
PlayerKill_Melee_Target_Blinded
PlayerKill_Mnt_Caragor_OnlineVendetta_Lvl20+
PlayerKill_Mnt_Drake_OnlineVendetta_Lvl55+
PlayerKill_Mnt_Graug_OnlineVendetta_Lvl40+
PlayerKill_MntdStlthKill_OnlineVendetta_Lvl40+
PlayerKill_MountedStealthKills
PlayerKill_MountedStealthKills_Target_Captain
PlayerKill_Olog
PlayerKill_Olog_Island
PlayerKill_Olog_MinasMorgul
PlayerKill_Olog_MtnPass
PlayerKill_Olog_SnowMtn
PlayerKill_Olog_Volcano
PlayerKill_OnlineVendetta_HighHealth_Lvl20+
PlayerKill_OnlineVendetta_HighHealth_Lvl40+
PlayerKill_OnlineVendetta_HighHealth_Lvl55+
PlayerKill_OnlineVendetta_HitstrkHigh_Lvl40+
PlayerKill_Orc
PlayerKill_Orc_Frozen
PlayerKill_Orc_Island
PlayerKill_Orc_MinasMorgul
PlayerKill_Orc_MtnPass
PlayerKill_Orc_OnFire
PlayerKill_Orc_Poisoned
PlayerKill_Orc_SnowMtn
PlayerKill_Orc_Volcano
PlayerKill_OrcOrOlog
PlayerKill_OrcOrOlog_Island
PlayerKill_OrcOrOlog_MinasIthil
PlayerKill_OrcOrOlog_MtnPass
PlayerKill_OrcOrOlog_SnowMtn
PlayerKill_OrcOrOlog_Volcano
PlayerKill_OrcOrOlog_WhileMounted
PlayerKill_Overlord
PlayerKill_PrevStateBlinded
PlayerKill_Quickthrow
PlayerKill_Quickthrow_Target_OnFire
PlayerKill_Quickthrow_Target_Poisoned
PlayerKill_Ranged_Target_Captain_Enraged
PlayerKill_Sapper
PlayerKill_Savage
PlayerKill_Savage_Island
PlayerKill_Savage_MinasMorgul
PlayerKill_Savage_MtnPass
PlayerKill_Savage_SnowMtn
PlayerKill_Savage_Volcano
PlayerKill_ShadowStrike_OnlineVendetta+Lvl55+
PlayerKill_SlidingAllRangedKills
PlayerKill_Spearman_Island
PlayerKill_Spearman_MinasMorgul
PlayerKill_Spearman_MtnPass
PlayerKill_Spearman_SnowMtn
PlayerKill_Spearman_Volcano
PlayerKill_Spearmen
PlayerKill_Stealth_Target_Archer_While_MntWarg
PlayerKill_Stealth_While_MntWarg
PlayerKill_StealthAttack_Island
PlayerKill_StealthAttack_MinasIthil
PlayerKill_StealthAttack_MtnPass
PlayerKill_StealthAttack_SnowMtn
PlayerKill_StealthAttack_Volcano
PlayerKill_StealthKill_OnlineVendetta_Lvl20+
PlayerKill_StealthKillCaragors
PlayerKill_Tank
PlayerKill_Target_CurseCaptain
PlayerKill_Target_Enraged
PlayerKill_Target_FireCaptain
PlayerKill_Target_FlurryEnd
PlayerKill_Target_Frozen
PlayerKill_Target_OnFire
PlayerKill_Target_PoisonCaptain
PlayerKill_Target_Poisoned
PlayerKill_Target_Undead
PlayerKill_TargetCapt_FlurryEnd
PlayerKill_Tracker
PlayerKill_Trickster
PlayerKill_Weakened
PlayerKill_Weakened_or_Feared
PlayerKill_Weakened_or_Feared_Captain
PlayerKill_Weakened_or_Feared_CaptainStatPred
PlayerKill_Weakened_or_Feared_Conquest
PlayerKill_Weakened_or_Feared_ConquestStatPred
PlayerKill_Weakened_or_Feared_Warchief
PlayerKill_Weakened_or_Feared_WarchiefStatPred
PlayerKill_Weakened_or_FearedStatPred
PlayerKill_While_Cursed
PlayerKill_While_FullHealth
PlayerKill_While_FullMight
PlayerKill_While_FullWrath
PlayerKill_While_GameChanger
PlayerKill_While_LowHealth
PlayerKill_While_Mounted
PlayerKill_While_Mounted_Caragor
PlayerKill_While_OnFire
PlayerKill_While_Poisoned
PlayerKill_WhileMounted
PlayerKill_WhileMounted_Caragor_Conquest
PlayerKill_WhileMounted_Caragor_Island
PlayerKill_WhileMounted_Caragor_MinasMorgul
PlayerKill_WhileMounted_Caragor_MtnPass
PlayerKill_WhileMounted_Caragor_SnowMtn
PlayerKill_WhileMounted_Caragor_Vendetta
PlayerKill_WhileMounted_Caragor_Volcano
PlayerKill_WhileMounted_Conquest
PlayerKill_WhileMounted_Drake
PlayerKill_WhileMounted_Graug
PlayerKill_WhileMounted_Graug_Island
PlayerKill_WhileMounted_Graug_MinasMorgul
PlayerKill_WhileMounted_Graug_MtnPass
PlayerKill_WhileMounted_Graug_SnowMtn
PlayerKill_WhileMounted_Graug_Volcano
PlayerKill_WhileMounted_Island
PlayerKill_WhileMounted_MinasMorgul
PlayerKill_WhileMounted_MtnPass
PlayerKill_WhileMounted_SnowMtn
PlayerKill_WhileMounted_Vendetta
PlayerKill_WhileMounted_Volcano
```

### PlayerKillWith (25)

```
PlayerKillWith_AnyBrutalize
PlayerKillWith_AnySilentKill
PlayerKillWith_BlindedFinisher
PlayerKillWith_BlindedFinisher_Captain
PlayerKillWith_ExctLvl2_OnlineVendetta_Lvl55+
PlayerKillWith_Executions
PlayerKillWith_Executions_Captain_ItemWasBlnd
PlayerKillWith_Executions_Conquest
PlayerKillWith_Executions_NotChains
PlayerKillWith_Executions_OnlineVendetta_Lvl20+
PlayerKillWith_Fall
PlayerKillWith_FlurryKill
PlayerKillWith_FromAboveBrutalize
PlayerKillWith_FromAboveSilentKill
PlayerKillWith_Graugapult
PlayerKillWith_Graugapult5Hit
PlayerKillWith_GroundExecutions
PlayerKillWith_Headshots
PlayerKillWith_Headshots_OnlineVendetta_Lvl20+
PlayerKillWith_LedgeBrutalize
PlayerKillWith_LedgeSilentKill
PlayerKillWith_ShadowStrike
PlayerKillWith_StandingBrutalize
PlayerKillWith_StandingExecution
PlayerKillWith_StandingSilentKill
```

### Recruit (65)

```
Recruit_Assassin             Recruit_Dark_Lvl40+          Recruit_Mystic_Lvl60+
Recruit_Assassin_Lvl20+      Recruit_Dark_Lvl60+          Recruit_Olog
Recruit_Assassin_Lvl40+      Recruit_Destroyer            Recruit_Outlaw_Lvl20+
Recruit_Assassin_Lvl60+      Recruit_Destroyer_Lvl20+     Recruit_Outlaw_Lvl40+
Recruit_Beastmaster          Recruit_Destroyer_Lvl40+     Recruit_Outlaw_Lvl60+
Recruit_Beastmaster_Lvl20+   Recruit_Destroyer_Lvl60+     Recruit_Poison
Recruit_Beastmaster_Lvl40+   Recruit_Feral_Lvl20+         Recruit_Slaughter_Lvl20+
Recruit_Beastmaster_Lvl60+   Recruit_Feral_Lvl40+         Recruit_Slaughter_Lvl40+
Recruit_Berserker            Recruit_Feral_Lvl60+         Recruit_Slaughter_Lvl60+
Recruit_Captain_Lvl15+       Recruit_Fire                 Recruit_Tank
Recruit_Captain_Lvl30+       Recruit_Machine_Lvl20+       Recruit_Tank_Lvl20+
Recruit_Captain_Lvl45+       Recruit_Machine_Lvl40+       Recruit_Tank_Lvl40+
Recruit_CombatMaster         Recruit_Machine_Lvl60+       Recruit_Tank_Lvl60+
Recruit_CombatMaster_Lvl20+  Recruit_Marauder_Lvl20+      Recruit_Terror_Lvl20+
Recruit_CombatMaster_Lvl40+  Recruit_Marauder_Lvl40+      Recruit_Terror_Lvl40+
Recruit_CombatMaster_Lvl60+  Recruit_Marauder_Lvl60+      Recruit_Terror_Lvl60+
Recruit_Commander            Recruit_Marksman             Recruit_Tracker
Recruit_Commander_Lvl20+     Recruit_Marksman_Lvl20+      Recruit_Trickster
Recruit_Commander_Lvl40+     Recruit_Marksman_Lvl40+      Recruit_Warmonger_Lvl20+
Recruit_Commander_Lvl60+     Recruit_Marksman_Lvl60+      Recruit_Warmonger_Lvl40+
Recruit_Curse                Recruit_Mystic_Lvl20+        Recruit_Warmonger_Lvl60+
Recruit_Dark_Lvl20+          Recruit_Mystic_Lvl40+
```

### Resurrect (18)

```
Resurrect_Assassin_Lvl20+      Resurrect_CombatMaster_Lvl20+  Resurrect_Marksman_Lvl20+
Resurrect_Assassin_Lvl40+      Resurrect_CombatMaster_Lvl40+  Resurrect_Marksman_Lvl40+
Resurrect_Assassin_Lvl55+      Resurrect_CombatMaster_Lvl55+  Resurrect_Marksman_Lvl55+
Resurrect_Beastmaster_Lvl20+   Resurrect_Commander_Lvl20+     Resurrect_Tank_Lvl20+
Resurrect_Beastmaster_Lvl40+   Resurrect_Commander_Lvl40+     Resurrect_Tank_Lvl40+
Resurrect_Beastmaster_Lvl55+   Resurrect_Commander_Lvl55+     Resurrect_Tank_Lvl55+
```

### SC (64)

```
SC_ActivateBrand_Auto             SC_HighAlarm_Level1_Auto
SC_AIFlee                         SC_HighAlarm_Level3_Auto
SC_AnyCaragorKills_Auto           SC_InfightingKills_Auto
SC_AnyKills_HighAlarm_Auto        SC_KillArchers_Auto
SC_AnyKills_MountedCaragor_Auto   SC_KillBerserkers_Auto
SC_BarrelStacks_Auto              SC_KillDefenders_Auto
SC_BeastKillOrc                   SC_KillFleeing
SC_BlackTable_Auto                SC_KillInfantry_Auto
SC_BrandArcher_Auto               SC_KillOlogs_Auto
SC_BrandBerserker_Auto            SC_KillSpearmen_Auto
SC_BrandDefender_Auto             SC_KillSupporters_Auto
SC_BrandOlog_Auto                 SC_KillWithFire
SC_BrandSpearmen_Auto             SC_KillWithoutAlarm
SC_BrandSupporters_Auto           SC_MeatGrinder_Auto
SC_Brutalize_Auto                 SC_MountedAnyExecutions_Auto
SC_CaragorBait_Auto               SC_MountedGroundExecutions_Auto
SC_CounterMounted_Auto            SC_MountedStealthKills_Auto
SC_CurseStatues_Auto              SC_OrcKillOrc
SC_DefenderKills                  SC_PoisonGrog_Auto
SC_DefenderKillsAI                SC_PrisonerPost_Auto
SC_DefenderKillsWarg              SC_RangedKillEnemies_NPC_Auto
SC_DrakeBait_Auto                 SC_RangedKillEnemies_Player_Auto
SC_ExplosionKills_Auto            SC_RangedKills_Auto
SC_ExplosionKills_HighAlarm_Auto  SC_RapidStealth_Auto
SC_FallKills_Auto                 SC_ReleaseCaragors_Auto
SC_FireKills                      SC_ReleasePrisoners_Auto
SC_FireKills_Auto                 SC_ShadowStrikes_Auto
SC_FireKills_HighAlarm_Auto       SC_StealthKills_Auto
SC_FireKillsProp                  SC_TerrifyEnemies_Auto
SC_FireKillsWraith                SC_Vault_Auto
SC_FireKillsWraithProp            SC_Wasps
SC_FireProp                       SC_WithoutAlarm_Auto
```

### ShadowWars (8)

```
ShadowWars_Backup_AnyComplete_NoArmor           ShadowWars_Backup_AnyComplete_NoIsildurMask
ShadowWars_Backup_AnyComplete_NoArPharazonMask  ShadowWars_Backup_AnyComplete_NoQuestLog
ShadowWars_Backup_AnyComplete_NoGenericMask     ShadowWars_Backup_AnyComplete_NoSistersMask
ShadowWars_Backup_AnyComplete_NoHelmMask        ShadowWars_Legacy_Complete
```

### ShelobCollectible (5)

```
ShelobCollectible_Island      ShelobCollectible_MtnPass     ShelobCollectible_Volcano
ShelobCollectible_MinasIthil  ShelobCollectible_SnowMtn
```

### SotP (38)

```
SotP_AerialRangedKillOrcs_Auto             SotP_KillGraug_Auto
SotP_BrandArchers_Auto                     SotP_KillOrcsOlogs_Auto
SotP_BrandedCaragorKillOrcs_Auto           SotP_MountedCaragorKillOrcs_Auto
SotP_BrandedKillOrcsOlogs_Auto             SotP_MountedOrcs_Auto
SotP_BrandedOrcHitPinnedOrc_Auto           SotP_MtnPass_SC_HitOrcsWithExplosion_Auto
SotP_BrandedOrcOlog_Auto                   SotP_OrcExplosionKills_Auto
SotP_CaragorArrowKills_Auto                SotP_OrcHitPinnedOrc_Auto
SotP_CaragorDFAKills_Auto                  SotP_PlayerKillGraug_Auto
SotP_CaragorMountedExecutions_Auto         SotP_ReleaseGronds_Auto
SotP_CaragorMountedOrcExecutions_Auto      SotP_SC_BarrelStacks_Auto
SotP_DrakeKillOrcsOlogs_Auto               SotP_StealthBrandOrc_Auto
SotP_FireExecute_Auto                      SotP_StealthKillDefenders_Auto
SotP_GhulKilled_Auto                       SotP_StealthKillOlog_Auto
SotP_GoblinExplosionKills_Auto             SotP_StealthKillOrc_Auto
SotP_GraugFire_Auto                        SotP_TargetItem_Brand
SotP_GraugPoison_Auto                      SotP_TargetItem_Flee
SotP_GraugRockKill_Auto                    SotP_TargetItem_Kill
SotP_HeadshotOrcs_Auto                     SotP_TargetOnFireKill_Auto
SotP_HitStreak25+                          SotP_Volcano_03_HitOrcsWithExplosion_Auto
```

### TowerPurify (5)

```
TowerPurify_Island      TowerPurify_MtnPass     TowerPurify_Volcano
TowerPurify_MinasIthil  TowerPurify_SnowMtn
```

### Vendetta (16)

```
Vendetta_1Sword_Complete               Vendetta_4Armor_Complete
Vendetta_1Sword_Unlock_Dominate        Vendetta_4Armor_Unlock
Vendetta_1Sword_Unlock_Kill            Vendetta_4Armor_Unlock_Recruit
Vendetta_1Sword_Unlock_QuestComplete   Vendetta_5Cape_Complete
Vendetta_2Dagger_Complete              Vendetta_5Cape_Unlock
Vendetta_2Dagger_Unlock                Vendetta_5Cape_Unlock_MountedBeastHit
Vendetta_3Bow_Complete                 Vendetta_6Ring_Complete
Vendetta_3Bow_Unlock                   Vendetta_6Ring_Unlock
```

### Others (68)

```
3Bow_L_HasMoreShadowStrikes              OPT_Poisoned
AIFlee                                   OPT_WithoutDetection
AIWeakened                               OPT_WraithBurnKills
Ally_HitEnemy                            OrcKillOrc
Ally_TakeDamage                          PC_HP_High
ApplySlaughterDoT                        PC_LowHP
BeastAlly_KillCaptain                    PC_LowHP_WasPreviouslyNot
BeastKillOrc                             PlayerAttackWith_GroundTakedown
Blade_Side01_Opt                         PlayerAttackWith_StealthDrain
Blade_Side02_BladeKillAI                 PlayerExecute_Archer
Blade_Side02_BrandedKillAI               PlayerExecute_FactionMember
Blade_Side04_Opt                         PlayerHit
Bruz_Side03_PlayerKillonCaragor_Auto     PlayerHitstreak10+
BuddyTargets_Auto                        PlayerHitstreak15+
Caragor_PlayerMounted_KillGraug          PlayerHitstreak20+
CaragorKillOrc                           PlayerHitstreak40+
Carnun03_Opt                             PlayerHitstreak50+
CBHit_Daggers                            PlayerIsHit
CompanionKill_HoGKill                    PlayerIsHit_ExcludeDoTs
Dominate                                 PlayerIsHitByElite
Drake_PlayerMounted_KillGraug            PlayerKillOrcWith_StandingExecution
Easterling_EnemiesDropAmmo_KillTarget    PlayerMissesAttack
Easterling_EnemiesDropCoins_KillTarget   PLBarKill_ExecuteMarkSilentKill
Easterling_EnemiesExplode_KillTarget     PLBarKill_StealthKills_NotExecuteMarked
Finale_RaiseDead                         PLBoG_TakeDamage
FollowerKill                             QuestCompleted_Conquest
FortAssault_InstaKills                   QuestCompleted_Vendetta
FortAssult_WargKills                     Shelob02_Opt
FortifyBuffEnds                          Shelob03_Opt
GhulKillOrc                              SniperKillThrownOrc
Gondor03_Opt                             StateChange_EndFrozen
Graug_PlayerMounted_KillDrake            TalionIsCursed
GraugKillOrc                             TalionOnFire
OPT_BurnKills                            WrathActive
```
