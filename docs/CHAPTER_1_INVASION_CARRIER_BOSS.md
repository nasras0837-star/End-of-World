# Chapter 1: Invasion Carrier Boss Foundation

## Three-phase encounter

The C++ boss actor provides the gameplay state machine for the Chapter 1 Invasion Carrier. The cinematic scale, model, animations, weapons, attack VFX, audio, and arena remain authored Blueprint/Sequencer content.

### Phase 1 — Armored Approach
- Carrier is heavily protected.
- Incoming player damage is reduced by the armored damage multiplier.
- The boss alternates between energy salvos and ground shockwaves.
- The player learns attack windups and uses arena cover/traversal.

### Phase 2 — Weapons Unleashed
- Triggered at 65% health.
- Core beam and reinforcement-drop attacks join the attack pool.
- The weak point opens after the phase transition and after resolved attacks.
- The player attacks the exposed weak point to deal full damage.

### Phase 3 — Exposed Core
- Triggered at 30% health.
- Core remains the focus of the final assault.
- Damage and attack presentation should escalate through Blueprint events.
- Defeat broadcasts a Blueprint event for the authored destruction/collapse finale.

## Runtime API

`AOWInvasionCarrierBoss` exposes:
- Health fraction, current phase, and weak-point state.
- `ForceExposeWeakPoint(Duration)` for authored player actions/objective events.
- Blueprint events for phase changes, attack telegraphs, attack resolution, weak-point state, and defeat.

The base class currently applies prototype player damage for line-of-sight energy salvo/core beam attacks and a distance-based ground shockwave. ReinforcementDrop is a presentation/event hook and needs a Blueprint-authored reinforcement sequence.

## Unreal Editor integration

1. Create a Blueprint child of `AOWInvasionCarrierBoss`.
2. Add the Carrier skeletal/static mesh, collision, materials, and weak-point component(s).
3. Ensure the mesh collision receives player weapon traces and routes damage to the boss actor.
4. Implement telegraph and attack events with authored VFX/audio/animation and clear player-readable warning time.
5. Implement weak-point visuals/material state and hit feedback.
6. Implement reinforcement drops through the reinforcement event; avoid spawning enemies inside player view without warning.
7. Implement defeat event with the authored multi-stage destruction set piece and Chapter 1 completion trigger.
8. Build a large readable arena with multiple safe positions, traversal routes, and authored destruction transitions.

## Current limitations

- This is a boss combat state foundation, not a finished Carrier model or encounter.
- No mesh, animation, Niagara, sound, projectile actors, weak-point collision, arena, boss HUD, or Sequencer content is included.
- Boss damage requires Blueprint mesh collision to route hit damage to this actor.
- Energy attacks are prototype line traces; shockwave is a simple radius check; they do not yet have projectile travel, environmental destruction, or advanced telegraph timing.
- No boss-specific cover destruction, target lock, adaptive phases, multiplayer, or save-state persistence.
- The three phase thresholds and damage values require playtesting and balancing.

**Verification:** Not compiled or tested in Unreal Engine 5.4.
