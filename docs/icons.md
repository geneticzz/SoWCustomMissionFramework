# Marker icons

These are the names an `icon` line takes: the game's list of marker types (`Interface/NavMarkerTypes`), 525 in all.
The icon is the look of a mission's marker in the world. It only matters for a mission
with a `marker` line.

## Good ones to start with

The quest markers:

| Icon | What its name says |
|---|---|
| `QuestSide_Blade` | A side quest marker. The default. |
| `QuestSide_Ratbag`, `QuestSide_Carnun`, `QuestSide_Gondor`, `QuestSide_Statues` | The side quest markers of other story lines. |
| `QuestGoldenPath_Generic` | A main story marker. |
| `QuestVendetta` | An online vendetta marker. |
| `QuestConquest` | An online conquest marker. |

Only the default, `QuestSide_Blade`, has been looked at in the game: it is the blue beam the game's own
side missions start from. To see another one, put it where you stand with the `icon` command
(`mission-format.md`, "Commands for authors"). The region map shows none of them.

## All of them

Most of the 525 are not quest markers. They are what the game puts on enemies, items, button prompts
and other things on screen. They are listed because the game knows them, not because they look right
as a mission's marker.

```
AI_Trait_SniperShot_TargetingPlayer     LootDrop_1Sword_3Common
AlarmOff                                LootDrop_1Sword_4Epic
AlarmOn                                 LootDrop_1Sword_5Legendary
Ambusher_HideNavMarker                  LootDrop_1Sword_6Mythic
Ammo                                    LootDrop_1Sword_Blade_5Legendary
ArcherBranded                           LootDrop_2Dagger_3_5Rare
ArcherGolden                            LootDrop_2Dagger_3Common
ArcherNormal                            LootDrop_2Dagger_4Epic
Arena                                   LootDrop_2Dagger_5Legendary
ArenaOrc                                LootDrop_2Dagger_6Mythic
AttractPrompt                           LootDrop_2Dagger_Blade_5Legendary
AvailableMark                           LootDrop_3Bow_3_5Rare
AwarenessGlimpsed                       LootDrop_3Bow_3Common
AwarenessGlimpsedVisible                LootDrop_3Bow_4Epic
AwarenessPerceived                      LootDrop_3Bow_5Legendary
AwarenessPerceivedVisible               LootDrop_3Bow_6Mythic
AwarenessRecognized                     LootDrop_3Bow_Blade_5Legendary
AwarnessRecognizedVisible               LootDrop_3BowHam_3_5Rare
BaitReticle                             LootDrop_3BowHam_3Common
Balrog                                  LootDrop_3BowHam_4Epic
Balrog_C3_DiveAttack_Invalid            LootDrop_3BowHam_5Legendary
BalrogNav                               LootDrop_3BowHam_6Mythic
Barrow                                  LootDrop_3BowSnipe_3_5Rare
Barrows_Locked                          LootDrop_3BowSnipe_3Common
Barrows_Unlocked                        LootDrop_3BowSnipe_4Epic
BerserkerNormal                         LootDrop_3BowSnipe_5Legendary
Blade                                   LootDrop_3BowSnipe_6Mythic
Blade_bubble                            LootDrop_4Armor_3_5Rare
BootTracks                              LootDrop_4Armor_3Common
BuddyHelp                               LootDrop_4Armor_4Epic
CapturePoint                            LootDrop_4Armor_5Legendary
CapturePoint_DLC4                       LootDrop_4Armor_6Mythic
Carnan2_Hazard_Indicator                LootDrop_4Armor_Blade_5Legendary
Carnun                                  LootDrop_5Cape_3_5Rare
ChainMarker_KBM                         LootDrop_5Cape_3Common
Character!Marked                        LootDrop_5Cape_4Epic
Character_Baranor                       LootDrop_5Cape_5Legendary
Character_Blade                         LootDrop_5Cape_6Mythic
Character_Castamir                      LootDrop_5Cape_Blade_5Legendary
Character_Gollum                        LootDrop_6Light_Blade_5Legendary
Character_GondorianpowerStruggle        LootDrop_6Ring_3_5Rare
Character_Idril                         LootDrop_6Ring_3Common
Character_Ratbag                        LootDrop_6Ring_4Epic
Character_Serka                         LootDrop_6Ring_5Legendary
Character_Shelob                        LootDrop_6Ring_6Mythic
Character_Talion_AI                     LootDrop_DLC4CrossBow_Common
CharacterArena                          LootDrop_DLC4CrossBow_Epic
Characterconfrontation                  LootDrop_DLC4CrossBow_Legendary
CharacterDeathThreat                    LootDrop_DLC4CrossBow_Rare
CharacterGoldenLocked                   LootDrop_DLC4Sheild_Common
CharacterHunting                        LootDrop_DLC4Shield_Epic
CharacterLocked                         LootDrop_DLC4Shield_Legendary
CharacterOnlineArena                    LootDrop_DLC4Shield_Rare
CharacterOutpost                        lootDropArmor
CharacterpowerStruggle                  lootDropArmorGold
CharacterpowerStruggle_Rescue           lootDropArmorWhite
CharacterRevenge                        lootDropBoots
Collectible_Artifact                    lootDropBootsGold
Collectible_Barrows_Invisible           lootDropBootsWhite
Collectible_Barrows_MaxRng              lootDropBow
Collectible_Flower_A                    lootDropBowGold
Collectible_Flower_B                    lootDropBowWhite
Collectible_Flower_C                    lootDropCape
Collectible_Flower_D                    lootDropCapeGold
Collectible_Flower_E                    lootDropCapeWhite
Collectible_Flower_F                    lootDropCoin
Collectible_Flower_G                    lootDropDagger
Collectible_Flower_H                    lootDropDaggerGold
Collectible_Flower_I                    lootDropDaggerWhite
Collectible_Flower_J                    lootDropGem
Collectible_Flower_K                    lootDropMirian
Collectible_Flower_L                    lootDropRing
Collectible_Flower_M                    lootDropRingGold
Collectible_Flower_N                    lootDropRingWhite
Collectible_Flower_O                    lootDropSword
Collectible_Gems                        lootDropSwordGold
Collectible_Gems_Special                lootDropSwordWhite
Collectible_Glyph                       LootIndicator
Collectible_Gondor                      Mark_ByPlayer
Collectible_Gondor_MaxRng               Mark_DeathPresented
Collectible_Gondor_vFX                  MarkAndExecute_Nav
Collectible_GondorGrunt                 MarkAndExecute_Nav_KBM
Collectible_Identify_MaxRng             MarkedTargetMinimap
Collectible_Intel                       MarkExecute_ByPlayer
Collectible_Mirian                      Monument
Collectible_PuzzleDoor                  Monument_Game
Collectible_PuzzlePiece                 Monument_Map
Collectible_PuzzlePiece_MaxRng          MountTarget
Collectible_Spider                      MountTargetFar
Collectible_Spider_MaxRng               NonQuestGoldenPath_Barrows
Collectible_Spider_QuestStart           NonQuestGoldenPath_Conquest
Collectible_Spider_vFX                  NonQuestGoldenPath_Generic
Collectible_Sword                       NPC
Collectible_Torvin_vFX                  NPCHostile
Combat_Buddy                            Objective_GutALLMapsMaxRngChar
Combat_CannotBlock                      Objective_GutALLMapsMaxRngObj
Combat_CannotCounter                    Objective_GutALLMapsMaxRngOptObj
Combat_CannotCounter_Balrog             Objective_GutALLMapsMedRngChar_Fade
Combat_CannotCounter_Troll              Objective_GutALLMapsMedRngObj
Combat_CannotCounter_Warg               Objective_GutMiniMapMaxRngChar
Combat_CannotCounter_Werewyrm           Objective_GutMiniMapMaxRngChar_Num
Combat_CannotParry                      Objective_GutMiniMapMaxRngChar_Tall
Combat_CannotPerry_Olog                 Objective_GutMiniMapMaxRngObj
Combat_Marked                           Objective_GutMiniMapMaxRngObj_Fade
Combat_MulitHitCounter                  Objective_GutMiniMapMaxRngObj_Num
Combat_NormalCounter                    Objective_GutMiniMapMedRngChar
Combat_NormalCounter_Warg               Objective_GutMiniMapMedRngObj
Combat_SpecialCounter                   Objective_GutNoMapLowRng
CombatPrompt                            Objective_GutNoMapMedRng
CombatResPrompt                         Objective_NoGutMiniMapFarRngChar
confrontation                           Objective_NoGutMiniMapLowRngChar
Crebain                                 Objective_NoGutMiniMapLowRngObj
Curse_Mine                              Objective_NoGutMiniMapMaxRngChar
DaggerReticle                           Objective_NoGutMiniMapMaxRngChar_Tall
DeadFriend                              Objective_NoGutMiniMapMaxRngObj
Death_Poison_aoe                        Objective_NoGutMiniMapMaxRngObj_NoWrld
DeathThreatMap                          Objective_NoGutMiniMapMedRngChar
Debug_Flower_A                          Objective_NoGutMiniMapMedRngObj
Debug_Flower_B                          Objective_NoGutMiniMapNoGutLongRngObj
Debug_Flower_C                          Objective_NoGutMiniMapNullRngChar
Debug_Flower_D                          Objective_NoGutMiniMapNullRngObj
Debug_Flower_E                          OffScreenDamage
Debug_Flower_F                          Online_Arena
Debug_Flower_G                          OrcMountTarget
Debug_Flower_H                          OrcMountTargetFar
Debug_Flower_I                          OutpostAlarm
Debug_Flower_J                          PC_CharacterTag
Debug_Flower_K                          PC_WorldTag
Debug_Flower_L                          PhotoModeAnchor
Debug_Flower_M                          PlayerLocal
Debug_Flower_N                          PlayerUI
Debug_Flower_O                          Poison
DefendersNormal                         Poison_aoe
DEMO_GoldenPathReveal                   Poison_Grenade
DEMO_GoldenPathReveal10                 powerStruggle
DEMO_GoldenPathReveal11                 powerStruggle_Rescue
DEMO_GoldenPathReveal12                 Quest_GearChallenge
DEMO_GoldenPathReveal13                 Quest_GearChallenge_beast
DEMO_GoldenPathReveal14                 Quest_GearChallenge_Fire
DEMO_GoldenPathReveal15                 Quest_GearChallenge_Frost
DEMO_GoldenPathReveal2                  Quest_GearChallenge_light
DEMO_GoldenPathReveal3                  Quest_GearChallenge_Poison
DEMO_GoldenPathReveal4                  Quest_OutpostAssault
DEMO_GoldenPathReveal5                  Quest_OutpostAssault_Empty
DEMO_GoldenPathReveal6                  QuestConquest
DEMO_GoldenPathReveal7                  QuestGoldenPath_Blade
DEMO_GoldenPathReveal8                  QuestGoldenPath_Carnun
DEMO_GoldenPathReveal9                  QuestGoldenPath_FortAssault
DLC3_Talion                             QuestGoldenPath_Generic
DLC4_LootBody_NavMarker_Common          QuestGoldenPath_Gondor
DLC4_LootBody_NavMarker_Epic            QuestGoldenPath_Ratbag
DLC4_LootBody_NavMarker_Legendary       QuestGoldenPath_Sauron
DLC4_lootDropCoin                       QuestGoldenPath_Shelob
DLC4_lootDropConBomb                    QuestGoldenPath_TorvinCollectible
DLC4_lootDropFirAmmo                    QuestLog_FortAssaultComplete
DLC4_lootDropFirBomb                    QuestLog_OutpostComplete
DLC4_lootDropHealthPack                 QuestSide_Blade
DLC4_lootDropNorAmmo                    QuestSide_Carnun
DLC4_lootDropPoiAmmo                    QuestSide_Gondor
DLC4_lootDropPoiBomb                    QuestSide_Ratbag
DLC4_SupplyDrop_NavMarker               QuestSide_Statues
Dominate_Monster                        QuestTribe_Outlaw
Dominate_Monster_Caragor                QuestTribe_Slaughter
Dominate_Monster_Graug                  QuestVendetta
Domination_Icon                         RaiseAlarmDestination
DoorCamp                                RaiseAlarmFollower
DoorFort                                RaiseAlarmNPC
DoorPuzzleCharacterLocked               Ratbag
DoorPuzzleLocked                        Region_Lvl1
DPad_Down_Progress                      Region_Lvl2
DPad_DownB_Progress                     Region_Lvl3
DrainStatue_Icon                        Region_Lvl4
Drake                                   RegionGeneric
DrakeBait                               RessurrectionStone_Activated
EnemyHealthBar                          Revenge
Explosive                               Rune_Green_1Base
Fellbeast_Summon                        Rune_Green_2Forged
Firepit                                 Rune_Green_3Crafted
Flower_All                              Rune_Green_4Mighty
FlyNest                                 Rune_Green_5Wondrous
Followers                               Rune_Red_1Base
ForgeTower_Locked                       Rune_Red_2Forged
ForgeTower_Unlocked                     Rune_Red_3Crafted
Fort                                    Rune_Red_4Mighty
Fort_Owned                              Rune_Red_5Wondrous
FriendAI                                Rune_White_1Base
FriendAI_OnZoneMap                      Rune_White_2Forged
G_AwarenessGlimpsed                     Rune_White_3Crafted
G_AwarenessGlimpsedVisible              Rune_White_4Mighty
G_AwarenessPerceived                    Rune_White_5Wondrous
G_AwarenessPerceivedVisible             Sauron
G_AwarenessRecognized                   Sauron_war
G_AwarnessRecognizedVisible             SauronUI
GameMode_DLC3                           Script_Nazgul_Hidden
GameMode_DLC4                           ShadowStepKillMarker
GarrisonAssignmentMarkerText            ShadowStepMarker
Gem_Blade_1Base                         Shelob
Gem_Blade_2Forged                       ShelobFinal_Locked
Gem_Blade_3Crafted                      SideMission_CharacterLocked
Gem_Blade_4Mighty                       SideMission_Locked
Gem_Blade_5Wondrous                     Social_QuestVendetta
GhulHealthBar                           SpearmenNormal
GhulMarker                              SpiderNest
GhulNest                                StealthBreak
ghulTracks                              Store_Vendor
GlideKickTarget                         StoreMarkerText
GoblinMound                             StoreMarkerText_Gear
GoblinRetreat                           TerrorHeadIcon
Goblins                                 TerrorIcon
GoblinsBlue                             TerrorIcon_PartB
goldenH                                 ToppleWall
GoldenMission_CharacterLocked           Tribal_Beast
GoldenMission_Locked                    Tribal_Black
goldenT                                 Tribal_Industrial
Gollum                                  Tribal_Mystic
GondorAlly                              Tribal_Regal
Gondorian_powerStruggle                 Tribal_Scavenger
GP_Carnan1_Caragor                      Tribal_Slaughter
GP_Carnan1_Goblin                       Tribal_Terror
GP_Carnan2_Graug_Broken                 Tribal_WarMonger
GP_CartHealthBar                        Troll
Grapple_Marker                          Troll_Summon
Graugapult                              TrollBlue
Graugapult_PlayerRiding                 TrollHealthBar
Graugapult_PlayerRiding_Count           UserWaypoint
GraugBait                               WarBanner_NPC
Grenade                                 WarBanner_Prop
Grenade_AI_Talion                       WarDrum_Drumming
Grenade_Friendly                        Warg
Grenade_Nazgul                          Warg_Objective
Hammer                                  Warg_Objective_LongRng
HangingBait                             Warg_Summon
HealthAndIcon                           WargAwarenessGlimpsed
HierarchyHand                           WargAwarenessPerceived
HierarchyMarker_SlotBodyguard           WargAwarenessRecognized
HierarchyMarkerText                     WargAwarnessVisible
HierarchyMarkerText_Dead                WargBlue
HierarchyMarkerText_empty               WargHealthBar
HierarchyMarkerText_MercEntryPoint      WargNoMarker
HierarchyMarkerText_MercEntryPoint_UH   WitchKing
HierarchyOrc                            WorldMap_POI_BlackGates
HierarchyOrc_HuntRegion                 WorldMap_POI_CarachAngren
HierarchyOrc_Social                     WorldMap_POI_Durthang
HierarchyOrc_Tower                      WorldMap_POI_EredGlamhoth
HierarchyWhiteHand                      WorldMap_POI_MinasMorgul
HierarchyWhiteHand_UpClose              WorldMap_POI_MinasTirith
Hunting                                 WorldMap_POI_Osgiliath
IdentifyTarget                          WorldMap_POI_TamonAngren
IdentifyTargetGroup                     WorldMap_POI_Thaurband
IdentifyTargetPresented                 WorldMap_POI_Udun
InfantryNormal                          WorldMap_Store
Intel_GutMiniMapMaxRng                  WP_Boost
Intel_NoGutAllMapsZeroRng               XP_Boost
Jammers_Character                       YButton_Chaining
Jammers_Nest                            ZoneBoundary
Landmark                                ZoneInfo_Collectible
Landmark_Torvin                         ZoneInfo_FastTravel
LastKnownPosition                       ZoneInfo_FastTravel_CurrReg
LKP_Trap_Icon_PartB                     ZoneInfo_Fort
Locked                                  ZoneInfo_GoldenPath
LockedGate                              ZoneInfo_PowerStruggle
Log_Nemesis                             ZoneInfo_Side
LootDrop_1Sword_3_5Rare
```
