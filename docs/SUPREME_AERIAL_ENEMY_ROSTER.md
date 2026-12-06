# Supreme Aerial Enemy Roster

## Design intent

Supreme forces use dedicated aerial robots and flying war machines to control the sky, attack exposed ground forces, and force Mike to fight vertically as well as horizontally. These enemies are separate from ground-based Supreme infantry, alien creatures and walking war machines.

## Aerial types

`AOWSupremeAerialEnemy` is a flying `ACharacter` base using CharacterMovement's Flying mode, zero gravity, AI possession and direct 3D movement input. Five selectable archetypes are included:

| Aerial unit | Role | Prototype profile |
|---|---|---|
| Scout Drone | Recon/harassment | Fast, high altitude, low durability, rapid low-damage attacks |
| Interceptor | Air superiority hunter | Very fast, lower altitude, circles and attacks from changing angles |
| Striker | Close air-assault craft | Medium-low altitude, stronger attacks and closer engagement |
| Bomber | Heavy attack aircraft | Slow, high altitude, durable, heavy telegraphed attack |
| Gunship | Heavy aerial weapons platform | Very durable, slow, high altitude, long-range high-damage attacks |

Aerial units choose an offset orbit around Mike at a configurable altitude and radius, use 3D flight movement, and make attack attempts only with line of sight. Attacks have a readable Blueprint telegraph and recheck visibility/range at resolution so moving behind cover or out of range can defeat an attack.

## Encounter use

The existing encounter director accepts `TSubclassOf<ACharacter>`. Create Blueprint children of `AOWSupremeAerialEnemy`, assign each aerial unit's mesh, collision, flight animations, weapon presentation and effects, then add those classes to encounter wave spawn entries. Aerial units can be mixed with Supreme infantry, alien creatures and ground war machines.

## Required authoring and limitations

- This is a flying AI/combat framework, not a finished aircraft asset. No meshes, rotors, thrusters, wings, flight animations, weapons, missiles, bombs, projectiles, explosions or sound assets are included.
- Attack resolution currently applies direct damage after a telegraph and line-of-sight/range recheck. Bomber/Gunship explosive splash damage is not implemented.
- Flight is direct 3D movement input toward an offset orbit, not advanced dogfighting, formation flight, obstacle avoidance, air traffic control or physics-based aircraft simulation.
- Aerial collision dimensions, altitude, acceleration, turn rate, animation and map ceiling clearance need Blueprint/Unreal tuning and playtesting.
- No Unreal Header Tool, UnrealBuildTool, UE5.4 Editor, flight obstacle validation or gameplay playtest has been run.
