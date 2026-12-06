# Chapter 2 — Colossus arena phase integration

## Runtime controller

`AOWColossusArenaPhaseController` listens to `AOWColossusBoss::OnColossusPhaseChanged` and applies each arena transition once. Assign the Colossus boss in the controller's instance properties. The controller binds at BeginPlay, initializes phase-gated actor visibility/collision, and synchronizes to the boss's current phase so late binding does not miss a transition.

### Phase 1 — baseline arena

- Keep initial combat lanes, cover, traversal routes and safe zones enabled.
- Configure Phase 2 and Phase 3 alternate route/cover actors to start disabled; the controller also enforces this at BeginPlay.
- Keep Phase 2/3 route-disable actors enabled until their respective transition.

### Phase 2 — structural collapse

Assign:
- `PhaseTwoDestructionSetPieces`: authored `AOWCityDestructionSetPiece` actors that should transition from intact to impacted to collapsed.
- `PhaseTwoDisableActors`: cover blocks, bridges, doors or route segments that become unusable.
- `PhaseTwoEnableActors`: alternate flank routes, new cover, traversal ramps or newly exposed safe lanes.

On phase transition, each assigned set piece receives `TriggerDestruction(GetActorLocation())`; route actors are hidden and collision-disabled/enabled as configured. Destruction variants, debris, Niagara, sound and navigation rebuild remain authored by the level team.

### Phase 3 — final arena break

Assign the equivalent Phase 3 arrays. Use them to:
- Collapse or disable another authored section.
- Close an overused safe route while opening a clear alternate route.
- Expose a final traversal lane and meaningful cover positions.
- Change the arena's visual state and hazard presentation for the Cataclysm attack family.

Do not remove every safe position. Keep at least one clearly readable, reachable avoidance route for each attack's authored damage footprint. Phase changes should create new tactical decisions rather than simply making the arena smaller.

## Blueprint presentation hook

Override `OnArenaPhaseApplied(PreviousPhase, NewPhase)` on a Blueprint subclass to drive camera shake, lighting changes, dust/debris ambience, warning subtitles, music intensity, boss roar and HUD phase labels. Keep gameplay-critical route collision and destruction assignment in the controller arrays so the transition remains deterministic.

## Setup and validation checklist

1. Place one `AOWColossusArenaPhaseController` in the Chapter 2 boss arena.
2. Assign the active `AOWColossusBoss`.
3. Assign unique destruction set pieces to the phase arrays; avoid reusing a piece across phases unless intentionally testing idempotent one-shot behavior.
4. Assign phase-gated actor arrays and ensure no actor is listed in conflicting enable/disable arrays for the same transition.
5. Confirm each alternate route connects to valid navigable ground and does not trap Mike or LETHAL.
6. Confirm collapsed variants have correct collision and navigation handling; this controller does not rebuild navmesh.
7. Confirm the boss's phase-change delegate fires at the configured health thresholds.
8. Test transitions when health drops across both thresholds in one damage event; the controller applies phase 2 then phase 3 in order.
9. Verify the destruction sequence, cover safety, route readability, AI pathing, attack telegraphs and squad movement in Unreal Editor.

## Validation status

C++ source and documentation added. Static source assertions are pending. No Unreal Engine 5.4 compile/UHT pass, editor validation, level placement, Blueprint presentation, navigation rebuild or gameplay test has been performed.
