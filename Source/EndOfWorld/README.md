# Unreal Engine Source

Module: `EndOfWorld`  
Engine association: Unreal Engine 5.4  
Target: Windows PC

## Current code foundation

- `AOWPlayerCharacter`: third-person spring-arm camera, camera-relative movement, mouse look, sprint, hitscan fire, melee sphere sweep, directional dodge with cooldown, block damage reduction, health, unlimited ammunition with no magazine depletion or reload requirement, and two configurable weapon damage/range profiles.
- `AOWGameMode`: selects the player character as the default pawn.
- `AOWSupremeInfantry`: navigation pursuit with two selectable combat roles. Melee Assault closes distance and performs a telegraphed close attack; Ranged Suppressor attempts to hold a configurable firing distance and uses a line trace after a telegraphed windup. Blueprint events expose attack telegraph and hit/miss results for animation, audio, and VFX integration.
- `AOWMissionObjectiveTrigger`: one-shot objective trigger that broadcasts a designer-assigned objective identifier.
- `AOWCityEnvironmentGenerator`: editor-time modular street layout helper using designer-supplied meshes.
- `AOWBroodBoss` and `AOWSofiaRescueObjective`: early Chapter 7 defeat/rescue event scaffolding; not a playable boss encounter.

The infantry pursuit behavior uses Unreal navigation. Add a Nav Mesh Bounds Volume covering the test arena and build navigation data in the editor before expecting enemies to path toward the player.

## Enemy role setup

Create separate Blueprint children or placed instances of `OWSupremeInfantry` and set `CombatRole`:

- `Melee Assault`: advances to close range and telegraphs before attempting a melee hit.
- `Ranged Suppressor`: attempts to maintain `PreferredCombatRange`, telegraphs, then checks line of sight with a visibility trace before applying damage.

Implement `OnAttackTelegraph` and `OnAttackResolved` in the enemy Blueprint to play a readable attack tell, weapon animation, sound, muzzle/impact effects, and hit/miss feedback. The C++ class does not supply those assets. Tune windup, cooldown, damage, health, and range per enemy instance so encounters do not feel identical.

## Input map

| Input | Action |
|---|---|
| W / A / S / D | Move |
| Mouse | Look |
| Left mouse | Fire |
| R | Reload |
| Q | Switch weapon profile (prototype) |
| F | Melee |
| Space | Dodge |
| Right mouse (hold) | Block |
| Left Shift (hold) | Sprint |

## City generator setup

1. Compile the project in Unreal Engine 5.4.
2. Create a Blueprint child of `OWCityEnvironmentGenerator`.
3. Assign modular meshes for the road, sidewalk, building, rubble, wrecked vehicle, and optional alien landing structure.
4. Use mesh pivots at the center of the ground plane; the generator treats assigned meshes as authored modules and does not resize them to fit tile dimensions.
5. Place the Blueprint in a graybox level and tune street length, width, building depth, building count, rubble chance, and vehicle chance.
6. Verify collision and navigation; add a Nav Mesh Bounds Volume and check that generated streets remain traversable.

This is a repeatable layout tool, not a finished photorealistic city. Final art assets, damage variants, lighting, sky, smoke, debris effects, distant invasion craft, and set dressing still need to be authored and integrated.

## Build notes

Generate project files by right-clicking `END_OF_WORLD.uproject` and choosing **Generate Visual Studio project files**, then open the generated solution and build the Editor target. Open the project in Unreal Engine 5.4.

This source has been committed to GitHub but has not yet been compiled or tested in Unreal Editor. A playable level, character assets, animations, weapon meshes, full enemy archetypes, HUD, cover, squad support, and mission content are still required.

## Brood defeat and Sofia rescue source foundation

New C++ classes:
- `AOWBroodBoss`: damageable character with configurable health. When health reaches zero, it disables movement/collision and broadcasts `OnBroodDefeated` exactly once.
- `AOWSofiaRescueObjective`: listens for the assigned Brood boss defeat event, then allows Mike to activate the rescue trigger. It exposes Blueprint events for the rescue-ready state, rescue animation/cinematic start, and completed rescue. The authored Blueprint sequence must call `CompleteRescueSequence` at its end; only then is Sofia marked rescued and her actor collision re-enabled.

These classes are source scaffolding only. Brood AI, attacks, phases, animations, Sofia's captive pose and restraint visuals, the rescue Level Sequence, dialogue, and return-to-squad behavior remain to be authored and tested in Unreal Editor.

## Starting Nuke Thermal loadout

Mike's starting weapon profiles are the Nuke Thermal Assault Rifle and Nuke Thermal Laser. Q switches between them; neither is a later unlock. `OnNukeThermalWeaponFired` is a Blueprint event for weapon-specific muzzle/beam/impact effects and audio. In this prototype both profiles currently use a line trace with separate damage/range tuning. A true continuous laser/beam presentation, weapon meshes, animations, heat/energy behavior, and squadmate weapon logic still need to be implemented and tested.


## Unlimited ammunition

Mike has unlimited ammunition: firing never decrements a magazine, there is no reload requirement, and no ammunition pickups/refills exist. Reload input is retained as a harmless compatibility action only. Implement squad AI with the same unlimited-ammunition rule; teammates must never stop firing due to ammunition depletion.


## Upgrade menu validation map

After compiling the Editor target, generate a basic UE5.4 test map with:

```powershell
.\Tools\Build\Build-UE54.ps1 -CreateUpgradeTestMap
```

The script uses the Unreal Editor Python API to create `/Game/Maps/UpgradeMenuTest` with a collision-enabled floor, perimeter walls, cover blocks, directional/sky lighting, a PlayerStart, and a NavMesh bounds volume. The map uses the project's `AOWGameMode`, which selects `AOWPlayerCharacter`. This is a graybox test environment, not a finished Chapter 1 level. Open it in the editor, build navigation, verify the pawn/input/UI and save the map before treating it as usable.


## Chapter 1 integrated graybox map

After compiling the Editor target in UE5.4, generate a connected Chapter 1 graybox level with:

```powershell
.\\Tools\\Build\\Build-UE54.ps1 -CreateChapterOneGrayboxMap
```

This creates `/Game/Maps/ChapterOneGraybox`, placing the existing street/impact/transit graybox actor, a combat-arena blockout, Mike's opening PlayerStart, directional and sky lights, and NavMesh bounds in one level. The combat arena is staged beyond the transit exit for combat-layout iteration. The map is not a finished mission: objective stages, enemy/civilian actors, vehicles, cinematic sequences and navigation build still require authoring and playtesting.
