# Supreme Robot and War-Machine Enemy Roster

## Design intent

The Supreme Empire fields autonomous robotic weapons alongside its humanoid soldiers and controlled alien creatures. These machines are unmistakably manufactured: hard-surface armor, mechanical joints, weapon housings, sensor arrays, articulated limbs, and engineered power systems. They are not biological creatures or disguised humanoid soldiers.

## New machine archetypes

The new `AOWSupremeWarMachine` character base exposes five selectable types:

| Machine | Battlefield role | Prototype behavior |
|---|---|---|
| Sentry Drone | Fast robotic hunter | Fast movement, lighter health, rapid ranged attacks; circles/maintains distance |
| Hunter Mech | Mobile combat mech | Faster close-range pursuit with balanced armor and attack strength |
| Siege Walker | Heavy ranged weapons platform | Very high health, slow movement, long-range attacks, long readable windup |
| Juggernaut | Armored breakthrough machine | Massive durability, slow advance and powerful close-range strikes |
| Artillery Platform | Super-heavy ranged siege unit | Highest durability, very slow movement, longest engagement range and attack windup |

All types use configurable health, damage, attack range, preferred range, windup, cooldown and detection distance. They have AI pursuit/standoff behavior, line-of-sight checks, a second visibility/range check at attack resolution, and Blueprint events for telegraph, attack resolution, damage, defeat and movement mode.

## Encounter integration

The encounter director accepts `TSubclassOf<ACharacter>` and tracks all spawned character-based enemies. Create Blueprint children of `AOWSupremeWarMachine`, assign appropriate mechanical meshes, scale, collision, animation, audio and effects, then add them to encounter wave spawn entries. They can appear alongside Supreme infantry and alien-creature Blueprint children.

## Production and gameplay boundaries

- This pass implements a first-pass AI/combat base and tuning profiles, not completed robot assets.
- Attack resolution currently applies direct damage after a telegraph and visibility/range recheck. It does not create actual bullets, energy bolts, missiles, artillery shells, explosions, splash damage or persistent hazards.
- The Sentry Drone currently uses character navigation; it does not fly or hover. A flying movement controller is future work.
- Siege Walker and Artillery Platform are character-based nav agents; multi-legged procedural locomotion, terrain traversal, turret articulation, and vehicle physics are not implemented.
- Juggernaut does not yet have a charge, shield, armor plates, destructible components or weak points.
- No boss phase system, squad targeting, attacks against LETHAL, or coordinated machine formations are included.
- Large-machine scale, capsule dimensions, nav-agent radius/height, collision, animation rigs and movement speeds must be authored and tested in Blueprint/Unreal.
- No Unreal Header Tool, UnrealBuildTool, UE5.4 Editor, NavMesh validation or gameplay playtest has been run.
