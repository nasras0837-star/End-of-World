# Chapter 2 — The Colossus: gameplay implementation foundation

## Implemented in C++

`AOWColossusBoss` is a chapter-specific living-siege boss actor.

- Encounter activation is explicit; the boss ignores damage before activation.
- The creature is armored by default. Damage is accepted only while its weak point is exposed.
- Weak-point exposure has a configurable timed window and closes automatically.
- Each accepted hit closes the window, requiring the player to wait for another authored opening.
- Health thresholds report three distinct combat phases.
- Defeat disables movement and collision and broadcasts a native progression event.
- Blueprint presentation hooks report attack telegraphs and weak-point state changes.

## Intended Chapter 2 combat loop

1. The Colossus telegraphs a stomp, sweeping limb, debris throw, or line attack.
2. Mike moves to a readable safe lane and avoids the attack.
3. A scripted creature recovery, squad action, or disabled support emitter creates a weak-point opening.
4. Mike damages the exposed biological structure during the short window.
5. The boss changes behavior and the arena's authored destruction state as it crosses phase thresholds.
6. The final phase creates a brief coordinated squad opening; Mike must still land the decisive damage.

The boss does not automatically create attacks, weak-point animations, arena destruction, infantry support, squad actions, or objective markers. Those are Blueprint/level responsibilities and must be authored. The current implementation is a real damage-gated boss foundation, not a complete playable boss fight.

## Level-authoring requirements

- Create a very large original biological creature mesh and animation rig; do not reuse a machine/carrier silhouette.
- Author stomp, sweep, debris throw and line-attack animations with clear anticipation and recovery.
- Create a weak-point material/mesh state and connect it to `OnColossusWeakPointStateChanged`.
- Connect attack IDs to attack animations, collision windows, Niagara/audio cues and safe-zone indicators.
- Bind phase changes to arena destruction set pieces and new traversal routes.
- Bind `OnColossusDefeated` to the campaign beat completion only after the encounter's final state is presented.
- Add Supreme infantry sparingly as pressure, not as repeated waves.

## Validation status

Source-level review only. No Unreal Engine 5.4 compile, UHT pass, editor launch, animation integration, map authoring, or gameplay test has been performed.
