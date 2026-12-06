# Chapter 1 — Invasion Carrier Boss Graybox Integration

## Weapon-trace damage target

The carrier boss now owns a query-only box collision volume attached to its root. It blocks the Visibility channel used by Mike's current weapon traces, allowing the trace to resolve against the boss actor and route damage through its `TakeDamage` implementation.

The volume is a collision graybox only. It is not a carrier model, animated weak point, shield mesh, or authored damage surface. Replace and refine it when the carrier mesh and weak-point components are produced.

## Encounter activation and damage rules

- The boss remains inactive until the mission flow calls `StartBossEncounter`.
- Starting resets health and phase state, then begins the timed attack loop.
- Damage is ignored before activation and after defeat.
- Armored phase reduces incoming damage; the exposed weak-point window restores full damage.
- Health thresholds move the boss through the three existing phases.
- Defeat clears attack, windup, and weak-point timers and broadcasts the existing defeat events.

## Still required

Carrier mesh and silhouette, animated movement, weak-point visual and collision behavior, attack projectiles/area effects, reinforcement spawning, authored arena, cinematic staging, audio/VFX, difficulty tuning, and a full playthrough test remain outstanding. The box volume is deliberately a temporary graybox target, not production art.

## Verification boundary

Static source checks can confirm that the collision component is created, blocks Visibility traces, and that damage is gated by encounter activation. No Unreal Engine 5.4 compile, editor execution, or gameplay test has been run.
