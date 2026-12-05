# Unreal Engine Source

Module: `EndOfWorld`  
Engine association: Unreal Engine 5.4  
Target: Windows PC

## Current code foundation

- `AOWPlayerCharacter`: third-person spring-arm camera, camera-relative movement, mouse look, sprint, hitscan fire, melee sphere sweep, directional dodge with cooldown, block damage reduction, and basic health.
- `AOWGameMode`: selects the player character as the default pawn.

## Input map

| Input | Action |
|---|---|
| W / A / S / D | Move |
| Mouse | Look |
| Left mouse | Fire |
| F | Melee |
| Space | Dodge |
| Right mouse (hold) | Block |
| Left Shift (hold) | Sprint |

## Build notes

Generate project files by right-clicking `END_OF_WORLD.uproject` and choosing **Generate Visual Studio project files**, then open the generated solution and build the Editor target. Open the project in Unreal Engine 5.4.

This source has been committed to GitHub but has not yet been compiled or tested in Unreal Editor. A playable level, character assets, animations, weapon meshes, enemy AI, HUD, cover, squad support, and mission content are still required.
