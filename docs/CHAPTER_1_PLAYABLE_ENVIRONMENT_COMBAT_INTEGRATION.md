# END OF WORLD — Chapter 1 Playable Environment and Combat Integration

## Milestone objective

Turn the existing Chapter 1 foundation into a connected, playable vertical slice for **The Day Earth Fell**. This document defines integration order and acceptance gates; it does not claim that the map, art assets, or combat encounters are already complete.

## Player-facing sequence

1. **City Invasion** — hand control to Mike after the opening cinematic in a recognizable contemporary city block. Establish safe traversal, camera, movement, aim, fire, dodge, cover and melee.
2. **Civilian Rescue** — guide the player through a damaged street/building frontage. Civilians use readable evacuation routes and authored rescue triggers; avoid making them behave like combat enemies.
3. **LETHAL Assembles** — bring Andre, Marcello, Hank and Sofia into the active squad. Marshall remains a command/communications presence unless a specific authored scene requires him physically present.
4. **Hold the Line** — introduce a varied Supreme infantry force with rifleman, flanker, heavy and specialist roles. Teach cover, squad pressure, enemy telegraphs, melee response and tactical repositioning.
5. **Helicopter Fire Support** — keep Mike and the squad active as passengers/gunners; this is interactive shooting, not a passive cinematic.
6. **Armored Convoy** — drive the convoy sequence through an ambush/roadblock with player-controlled firing opportunities, then transition to an on-foot encounter.
7. **Carrier Approach** — move through a larger invasion-threat space with clear landmarks, changing combat geometry and authored destruction beats.
8. **Invasion Carrier Boss** — a multi-phase encounter with readable telegraphs, arena changes, squad callouts and a clear completion state.

## Environment construction order

- Greybox a connected street route first: road, sidewalks, building shells, alleys, an interior rescue space, cover lanes, vehicle route and carrier approach.
- Validate player scale, sightlines, traversal widths, cover spacing, combat distances and objective navigation before detailed art.
- Replace greybox pieces with modular contemporary North American city kits: facades, storefronts, residential entrances, street furniture, traffic signals, utility poles, road markings, vehicles and debris.
- Use physically based materials and consistent texel density. Keep the invasion readable through scale, lighting, smoke, distant silhouettes and environmental cause/effect rather than constant visual noise.
- Add destruction only to authored set pieces with explicit intact, impacted and collapsed states. Preserve safe navigation and objective readability after each transition.
- Use instancing for repeated static props; profile collision and draw calls before expanding density.

## Combat integration order

1. Bind the existing player input and animation-state bridge to the actual Chapter 1 character Blueprint.
2. Integrate cover entry/exit, corner peeking, aim, rifle/laser fire, melee, dodge and block/parry with animation notifies and camera feedback.
3. Add enemy perception, patrol/guard, suppressive fire, flank, rush, telegraph, stagger, damage and defeat behavior.
4. Add squad follow, formation spacing, target selection, suppressive support, revive/guard behavior and authored dialogue cues.
5. Connect encounter completion to the Chapter 1 progression director; reject out-of-order beat completion and update autosave progress only after objective success.
6. Add the helicopter and convoy as interactive gameplay modes with explicit enter/exit transitions and fail/retry behavior.
7. Integrate the carrier boss only after standard infantry, squad support, damage feedback and encounter pacing are stable.

## Permanent gameplay and canon constraints

- Mike and every LETHAL member have unlimited ammunition. Never require ammo pickups, ammo refills or ammo scarcity. Weapon cadence, recoil, reload animation, heat/cooldown and tactical positioning may balance combat.
- Supreme enemies have pale white skin and red eyes; their blood is green.
- Mike, LETHAL and human civilians have their established human appearances and red blood.
- All Supreme characters remain humanoid, not monster-like. Preserve individual character hair, physique, armor and role canon.
- Todd alone knows the secret Project HUMAN EVOLUTION and his secret GENESIS plans. Do not reveal this to Mike, Marshall, LETHAL or Nora during the campaign or ending.
- Opening sequence retains the three-year time jump and the audience-only knowledge of Todd's earlier encounter with the Supremes.
- Only Nora is captured among CHAOS commanders; Brood is responsible for Sofia's Chapter 3 kidnapping, and she is freed after Brood's Chapter 7 defeat.

## Required Blueprint/content interfaces

- Chapter director events: beat started, beat completed, chapter completed.
- Encounter director inputs: authored spawn groups, encounter budget, recent-pattern history, reinforcement telegraphs and completion criteria.
- Destruction set pieces: trigger, stage changed, completed and reset.
- Autosave integration: chapter ID, beat/objective ID and progress update after confirmed completion; do not save while Mike is downed or killed.
- Squad events: revive started, revive completed, guard position selected, support action and squad member unavailable/returned.
- Vehicle sections: enter vehicle, active weapon seat, objective update, exit vehicle and failure/retry.

## Acceptance gates

### Greybox gate
- Chapter 1 route is traversable end-to-end with no missing collision, blocked objectives or softlocks.
- Every encounter has readable cover, flanking routes, fallback space and a clear exit condition.
- Helicopter and convoy segments preserve player agency.

### Combat gate
- All core player actions work with keyboard/mouse and gamepad.
- Enemy roles are distinguishable through behavior, not only armor appearance.
- Repeated encounters do not reuse the same lineup and entry pattern back-to-back.
- Unlimited ammunition is verified for Mike and LETHAL.
- Supreme green blood and human red blood are verified in hit effects and decals.
- Revive, three-strike defeat, checkpoint recovery and autosave progression work together without losing valid progress.

### Art and performance gate
- Replace greybox assets with final-quality city art and lighting only after layout passes.
- Destruction never creates impassable debris or breaks navigation.
- Profile representative combat scenes on target Windows hardware.
- Test effects density, shadows, materials, animation budgets and streaming.

## Current status

The repository contains reusable C++ foundations for player movement/combat state, squad revive, campaign saving, Chapter 1 beat sequencing, modular city placement and staged destruction. These systems still require Blueprint/content wiring and an actual Unreal Engine 5.4 project session. The city generator is a layout helper, not a finished city map. No complete Chapter 1 level, final city art kit, finished enemy AI encounter, interactive helicopter/convoy sequence or carrier boss is claimed as implemented or tested. Unreal Engine 5.4 is not available in the current environment, so no editor, compile, gameplay or packaged-build test has been performed.


## Chapter 1 combat arena greybox generator

A new `AOWChapterOneCombatArena` actor creates a fast iteration blockout:
- Three staggered combat lanes with nine cover blocks and two low crossing barriers.
- Optional elevated flank platform and ramp blockouts.
- Front, rear and elevated approach arrow markers.
- Rescue-zone and defense-line objective markers.
- Editable arena dimensions, cover height/thickness and route toggles.

Place the actor in a Chapter 1 test map and tune its dimensions against the player capsule and camera. Build navigation after the geometry is generated. The arrow markers are designer references; copy their transforms into encounter spawn entries or create authored spawn actors. No automatic director binding, objective logic, destructible cover, final art, or playability is claimed yet.


## Arena spawn and squad-opportunity wiring

The arena marker system is now connected at source level to the encounter director. Assign the placed arena actor to the director's `SpawnMarkerSource`, then set each wave spawn's `SpawnMarkerName` to one of the generated marker component names (for example `Spawn_Front_Left`, `Spawn_Rear_Right`, or `Spawn_Elevated_Flank`). A valid named marker supplies the spawn transform; otherwise the spawn entry's manually authored transform is retained.

Each wave also broadcasts its `EOWEncounterSquadOpportunity` through `OnEncounterSquadOpportunity`. A Blueprint can use that event to coordinate squad support actions, but no autonomous tactical squad behavior is implied by the callback alone.

The existing `AOWMissionObjectiveTrigger` and `AOWCoverPoint` classes can be placed manually in the map and wired to mission/cover Blueprints. They are not automatically created by the arena actor. In particular, greybox cover collision is not yet a complete player cover mechanic; cover entry, edge transitions, vaulting, animation and AI cover selection remain separate work.
