# Chapter 1 — Armored Convoy Ambush Objective

## Implemented gameplay condition

The armored convoy beat is now a route-and-ambush objective, not a cinematic trigger.

### Level setup

1. Place an `AOWArmoredConvoyObjective`.
2. Assign `RouteCheckpoints` in travel order. Each entry is an actor placed at a meaningful point on the convoy route.
3. Assign all required ambush enemies to `RequiredGroundThreats` (`AOWSupremeWarMachine`) and `RequiredAirThreats` (`AOWSupremeAerialEnemy`).
4. After configuring the six preceding Chapter 1 stages through `HelicopterFireSupport`, call `ConfigureArmoredConvoyStage` before starting the flow.
5. On the convoy Blueprint, when the vehicle reaches its current route checkpoint, call `TryAdvanceAtCheckpoint` with the current checkpoint index.

### Progression rules

- The route starts only with at least one checkpoint.
- A checkpoint cannot be cleared out of order.
- Mike must be within the configured player radius of that checkpoint.
- All assigned ground and aerial ambush threats must be defeated before the convoy can advance.
- Defeated enemies are counted once; enemies already defeated when the route begins are reconciled.
- The final checkpoint broadcasts route completion and advances the Chapter 1 campaign beat.

Blueprint events expose route start, checkpoint clearance, and remaining ambush threat count. Use these to move the vehicle, play driver/radio dialogue, update the objective HUD, and stage roadblock destruction.

## Required Blueprint/content work

This objective does not create the armored vehicles, drive them, simulate vehicle health, or generate road geometry. Still author:
- Convoy vehicle meshes, suspension/wheel animation, engine/armor damage and destruction.
- Convoy spline/path movement and checkpoint arrival events.
- Roadblocks, wrecks, debris, traffic, civilian evacuation staging and combat cover.
- Ambush placement, enemy attack choreography, muzzle/impact effects, explosions and audio.
- Vehicle escort camera framing and transition back to on-foot carrier approach.

## Verification boundary

Static source inspection only. No Unreal Engine 5.4 compile, editor validation, level setup, vehicle simulation, or gameplay playtest has been performed.
