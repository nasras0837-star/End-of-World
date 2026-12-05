# Unreal Engine Source

Module: `EndOfWorld`  
Engine association: Unreal Engine 5.4  
Target: Windows PC

## Current code foundation

- `AOWPlayerCharacter`: third-person spring-arm camera, camera-relative movement, mouse look, sprint, hitscan fire, melee sphere sweep, directional dodge with cooldown, block damage reduction, and basic health.
- `AOWGameMode`: selects the player character as the default pawn.

The infantry pursuit behavior uses Unreal navigation. Add a Nav Mesh Bounds Volume covering the test arena and build navigation data in the editor before expecting enemies to path toward the player.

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

This source has been committed to GitHub but has not yet been compiled or tested in Unreal Editor. A playable level, character assets, animations, weapon meshes, enemy AI, HUD, cover, squad support, and mission content are still required.


## Brood defeat and Sofia rescue source foundation

New C++ classes:
- `AOWBroodBoss`: damageable character with configurable health. When health reaches zero, it disables movement/collision and broadcasts `OnBroodDefeated` exactly once.
- `AOWSofiaRescueObjective`: listens for the assigned Brood boss defeat, then allows Mike to activate the rescue trigger. It exposes Blueprint events for the rescue-ready state, rescue animation/cinematic start, and completed rescue. The authored Blueprint sequence must call `CompleteRescueSequence` at its end; only then is Sofia marked rescued and her actor collision re-enabled.

### Unreal Editor wiring

1. Compile the C++ project and create a Blueprint child of `OWBroodBoss`. Assign Brood's skeletal mesh, animation blueprint, capsule dimensions, and boss presentation.
2. Implement Brood's actual movement, attacks, telegraphs, phase logic, hit reactions, and defeat animation in the Blueprint/AI layer. The C++ base currently supplies health and the defeat event only; it is not a complete boss AI.
3. Place the Brood Blueprint in the Chapter 7 arena.
4. Place an `OWSofiaRescueObjective` actor in the rescue area. Assign its `BroodBoss` reference to that placed boss and its `SofiaActor` reference to the captive Sofia actor.
5. Keep Sofia visible in her captive pose while restrained, but disable her movement and gameplay collision in the level/Blueprint until the rescue sequence finishes.
6. Implement `On Sofia Rescue Became Available` to communicate the unlocked rescue state; implement `On Sofia Rescue Sequence Started` to play the Mike/Sofia rescue animation or Level Sequence; call `CompleteRescueSequence` from the end of that sequence.
7. Implement `On Sofia Rescue Completed` to return Sofia to the active squad, restore her movement/AI and follow behavior, and trigger the reunion dialogue.
8. Test both cases: Mike enters the trigger after Brood is defeated, and Mike is already inside the trigger when Brood is defeated.

The rescue actor deliberately does not invent character meshes, animations, dialogue audio, or squad AI. Those are Blueprint/content tasks still required in Unreal Editor.
