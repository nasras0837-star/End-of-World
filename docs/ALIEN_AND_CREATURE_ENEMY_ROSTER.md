# Alien and Creature Enemy Roster

## Design rules

The Supreme Empire deploys both its own humanoid military and non-human species/creatures it has subjugated or controls. Supreme soldiers remain ancient humanoids with pale white skin and red eyes. Alien creatures must have clearly distinct silhouettes, anatomy, movement and attack tells; they are not simply recolored Supreme infantry.

Supreme control applies to susceptible alien species and creatures. Humans are not mind-controlled by the Supremes. The current `AOWAlienCreature` prototype is an alien-only class with a default Supreme-controlled state and a Blueprint control-state event; it does not implement a mind-control mechanic or any human-control path.

## New Supreme infantry types

The existing `AOWSupremeInfantry` now supports three additional roles alongside Melee Assault, Ranged Suppressor, Flanker and Bulwark:

- **Shock Trooper:** rapid close-range assault specialist. Faster movement, extended melee reach and a heavy, readable charge strike with a longer windup.
- **Sentinel:** long-range precision/energy-fire specialist. Slower movement, longer preferred engagement distance and the ranged cover/peek behavior.
- **Warden:** heavily armored frontline enforcer. Slow movement, very high health, strong close-range damage and a deliberate attack windup.

These are role profiles on the existing Blueprintable infantry class, not finished character assets. Meshes, weapons, shields, VFX, sound, animation and balanced Blueprint subclasses remain to be authored.

## Alien and creature classes

`AOWAlienCreature` is a new Blueprintable-ready C++ character base with five selectable creature types:

| Creature | Battlefield identity | Prototype behavior |
|---|---|---|
| Stalker | Ambush hunter | Fast movement; approaches from offset angles before striking |
| Pouncer | Leaping assault beast | Very fast approach; stronger close-range hit with a longer readable windup |
| Spitter | Acid/biological ranged attacker | Maintains distance, shifts laterally when its lane is blocked, and attacks at range |
| Ravager | Heavy brute creature | High health, slow approach and heavy close-range damage |
| Swarmer | Small pack creature | Low health and damage per unit, high movement speed and short attack cooldown; intended to be dangerous in groups |

Each creature supports health/damage, a behavior timer, attack telegraph/resolution events, damage/defeat events, and a Supreme-control state event for Blueprint presentation. Creature behavior currently targets Mike only. The Swarmer has individual fast/light tuning but no pack director or group bonus yet.

## Encounter integration

`FOWEncounterSpawn::EnemyClass` now accepts `TSubclassOf<ACharacter>` rather than only Supreme infantry. The encounter director spawns and tracks character-based enemies generically, allowing the same staggered waves, maximum-alive cap, spawn markers, validation and completion polling to include Supreme soldiers and alien creatures.

Author a Blueprint child for each type, assign its mesh/materials/animation and attack presentation, then add that class to the appropriate wave spawn entries. The encounter director does not automatically choose enemy types or generate their art.

## Implementation boundaries

- Alien creature attacks are first-pass direct damage after a visible attack windup; Spitter acid projectiles, poison/slow fields, pounce launch physics, grabs, dismemberment and creature-specific traversal are not implemented.
- Enemy AI currently attacks Mike only. It does not yet attack LETHAL members or coordinate with Supreme squads.
- The control-state flag/event is an authoring hook, not a functional mind-control system.
- No production models, rigs, animation clips, sounds, VFX, creature nests, eggs, environmental traces or spawn cinematics are included.
- Navigation requires a valid AI controller and NavMesh.
- No Unreal Header Tool, UnrealBuildTool, UE5.4 Editor, NavMesh validation or gameplay playtest has been run.
