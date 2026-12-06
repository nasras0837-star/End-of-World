# Chapter 1 — Helicopter Fire-Support Objective

## Implemented gameplay condition

The helicopter fire-support beat is now a real objective in the Chapter 1 mission-flow API, not a trigger-only completion.

- Place an `AOWHelicopterFireSupportObjective` in the level.
- Assign its `RequiredTargets` array to the specific `AOWSupremeAerialEnemy` aircraft that threaten the extraction route.
- Configure the mission flow with `ConfigureHelicopterFireSupportStage`, after the five existing stages and before `StartChapterOne`.
- The stage trigger starts the support run.
- Mike must shoot down every assigned target. Aerial enemy defeat is broadcast natively; the objective counts each required target once and completes only when none remain.
- The objective exposes `OnSupportRunStarted` and `OnSupportTargetDestroyed` Blueprint events for the in-helicopter HUD, dialogue, camera shake, radio callouts, and target markers.

Targets can be defeated before the objective starts; the objective reconciles already-destroyed targets when the run begins. An empty target list is rejected so the stage cannot silently auto-complete.

## Blueprint presentation still needed

Author the helicopter cabin/interior, Mike and LETHAL seated/standing positions, weapon firing positions, moving flight path, city skyline, distant aircraft silhouettes, glass/door presentation, HUD target markers, radio dialogue, rotor/weapon audio, muzzle flashes, impacts, and transition into the armored convoy route. This C++ objective does not create or animate a helicopter vehicle.

## Verification boundary

Static source review only. No Unreal Engine 5.4 compile, editor validation, map authoring, aircraft placement, or gameplay playtest has been performed.
