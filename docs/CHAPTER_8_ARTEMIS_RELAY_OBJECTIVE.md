# Chapter 8 — Artemis Relay Network Objective

`AOWArtemisRelayObjective` owns Chapter 8's `RelayNetwork` beat and enforces three distinct relay interactions:

- `RelayControlRoom`: defended control-room objective.
- `RelayClimbNode`: exposed vertical traversal/climb objective.
- `RelayTimedNode`: timed traversal under pressure.

The objective starts only on Chapter 8 / `RelayNetwork`, rejects unknown or duplicate relay IDs, and completes the exact campaign beat only after all three distinct nodes are disabled. Blueprint hooks author the separate routes, combat, platform movement, timing, VFX and audio.

The objective does not implement the cliffside level, traversal physics, boss duel or relay-collapse set piece. Do not configure a second actor to complete `RelayNetwork`.

Static source review only; no UE5.4 compile/UHT/editor/traversal playtest.
