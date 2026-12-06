# Chapter 2 — First Sight: Colossus reveal and survival

## Implemented gameplay foundation

- `AOWColossusFirstSightObjective` starts only when the campaign director is on Chapter 2 / `FirstSight`.
- Mike entering the authored reveal volume starts the Colossus encounter and invokes a Blueprint cinematic/presentation event.
- The reveal is presented once; if Mike is downed during the survival phase, the phase fails without replaying the reveal.
- After the reveal, the objective tracks a configurable survival window (45 seconds by default).
- The survival window fails if Mike is missing, downed or killed; if the Colossus is defeated or its encounter stops; or if campaign progression leaves the exact required beat.
- On successful survival, the objective asks the campaign director to complete exactly `FirstSight`. It does not damage or defeat the Colossus.

## Level and Blueprint authoring

Place the reveal volume at the first clear sightline into the Colossus arena. Assign the campaign director, Colossus boss actor and Mike player actor (or allow the player overlap to populate Mike). Use `PlayColossusRevealSequence` for the Colossus emergence, environmental scale cues, camera framing and audio; return camera/input control promptly so the player fights and survives rather than watching a long cutscene. Use the survival events to drive HUD objective text, encounter music and failure feedback.

The Colossus actor must have its own Blueprint-authored attack behavior and arena setup. This objective only starts its encounter state and monitors survival; it does not create attack animations, damage volumes, projectiles, destruction, camera sequences or UI. Configure the boss so its attacks create pressure while its weak point remains closed for this observation beat. Do not configure another actor to complete `FirstSight`.

The timer is a survival duration, not an enemy-wave clear. The encounter should remain active until the survival interval completes. If Mike is downed, revive him and re-enter the start volume or call `BeginFirstSight` from the recovery flow to retry the survival phase; the reveal presentation is not replayed.

## Validation

Static source checks only. No Unreal Engine 5.4 compile, UHT, editor validation, map generation or gameplay test has been performed.
