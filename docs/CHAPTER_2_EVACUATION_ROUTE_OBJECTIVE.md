# Chapter 2 — evacuation route and trapped-person recovery

## Implemented gameplay foundation

- `AOWChapterTwoEvacuationObjective` offers two mutually exclusive player-selected routes: `ExposedShortcut` and `ProtectedFlank`.
- The first route gate Mike enters becomes the committed route; the alternate gate is disabled.
- Route selection is accepted only during Chapter 2 / `EvacuationRoute`.
- The objective requires a non-empty set of valid rescue-point actors with unique IDs before it accepts a route.
- `AOWEvacuationRescuePoint` is a player-only overlap location representing trapped personnel. Each required point can be secured once.
- The objective reports rescue progress and completes `EvacuationRoute` only after every assigned rescue point is secured and the campaign director accepts the exact beat.

## Level authoring

Place the objective at the damaged interchange decision point. Arrange its exposed and protected route volumes at the two branch entrances, then position the required rescue-point actors along the route and at the rejoin area. Build the shortcut with dangerous open sightlines and the protected flank with cover, longer traversal and a distinct encounter rhythm. The chosen route event can drive different radio lines, enemy pressure and set dressing; route selection is permanent for this objective run.

Assign the campaign director and every required rescue-point actor. Give rescue-point Blueprint subclasses visible trapped-person staging, contextual dialogue, animation, interaction feedback and a safe extraction presentation. This C++ foundation marks a rescue point secured when Mike enters its volume; it does not yet implement a separate button prompt, civilian AI, carrying mechanics, escort pathfinding or route-specific enemy spawning.

Do not assign another actor to complete the `EvacuationRoute` beat. This objective is its single progression authority.

## Validation

Static source checks only. No Unreal Engine 5.4 compile, UHT, editor validation, map generation or gameplay test has been performed.
