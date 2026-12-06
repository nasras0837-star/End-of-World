# Chapter 1 — Carrier Approach Objective

## Gameplay implementation

The carrier approach is a combined advance-and-clear objective. It begins a configured forward-guard encounter while Mike and LETHAL move through a sequence of authored approach checkpoints toward the invasion carrier.

### Level setup

1. Place an `AOWCarrierApproachObjective`.
2. Assign `ApproachCheckpoints` in route order. Use actor markers for the exposed approach, breached perimeter, and final assault position as appropriate to the level layout.
3. Assign a configured `AOWEncounterDirector` to `CarrierGuardEncounter`. Author its waves and spawn markers in the level.
4. After configuring the seven preceding Chapter 1 stages through `ArmoredConvoy`, call `ConfigureCarrierApproachStage` before starting the mission flow.
5. On the objective/level Blueprint, call `TryAdvanceAtCheckpoint` with the current index when Mike reaches the corresponding marker.

### Completion rules

- The objective requires at least one checkpoint and a valid guard encounter.
- Starting the objective starts the authored encounter.
- Mike must reach checkpoints in order and within the configured radius.
- The final checkpoint is locked until the forward-guard encounter reports completion.
- The mission beat completes only after the final checkpoint is cleared.

Blueprint events expose approach start, checkpoint advancement, and guard-force clearance. Use them to drive squad radio chatter, HUD objective updates, carrier exterior/assault staging, and transition presentation.

## Still required from level/content production

The code does not create the carrier exterior, terrain, cover, traversal route, enemy wave composition, enemy placement, squad movement, carrier movement, cinematic camera, or presentation assets. The encounter must be authored and checkpoint actors placed in the actual level. The subsequent Invasion Carrier boss stage and Chapter Aftermath remain separate beats.

## Verification boundary

Static source checks only. No Unreal Engine 5.4 compile, editor validation, level setup, or gameplay playtest has been performed.
