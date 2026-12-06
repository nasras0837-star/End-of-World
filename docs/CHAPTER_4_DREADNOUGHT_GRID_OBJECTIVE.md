# Chapter 4 — Dreadnought Deployment Grid Objective

`AOWDreadnoughtGridObjective` owns the Chapter 4 `BreakDeploymentGrid` beat.

- It only activates when the campaign is on Chapter 4 / `BreakDeploymentGrid`.
- It requires exactly three unique node IDs, defaulting to `GridNodeA`, `GridNodeB`, and `GridNodeC`.
- Authored node interactions call `RegisterGridNodeDisabled` with the matching ID.
- Duplicate, unknown or out-of-order node signals are rejected.
- The campaign beat advances only when all three nodes have been disabled and the campaign director accepts the exact beat.
- Blueprint presentation events can drive separate spaces, defended sabotage, traversal, timed escape staging, HUD updates and squad barks.

The actor does not implement the actual interaction terminals, ship geometry, moving-deck hazards, encounter waves or timed escape. Those remain level/Blueprint content. Do not configure another objective/encounter to complete `BreakDeploymentGrid`.

Static source review only; no UE5.4 compile/UHT/editor/map/playtest.
