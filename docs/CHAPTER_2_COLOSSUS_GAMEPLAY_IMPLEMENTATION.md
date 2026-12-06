# Chapter 2 — The Colossus: gameplay implementation foundation

## Implemented in C++

`AOWColossusBoss` is a chapter-specific living-siege boss actor.

- Encounter activation is explicit; the boss ignores damage before activation.
- The creature is armored by default. Damage is accepted only while its weak point is exposed.
- Weak-point exposure has a configurable timed window and closes automatically.
- Each accepted hit closes the window, requiring the player to wait for another authored opening.
- Damage is capped at 1,800 per opening by default against 9,000 health, so support-network shutdown cannot instantly defeat the boss.
- Three health phases are reported as health crosses configured percentage bands. Each phase now selects from its own configurable attack list: Phase 1 (GroundSlam, SiegePulse, ForwardCharge, DebrisSweep), Phase 2 (DoubleGroundSlam, RakingSweep, SiegePulseOverload, CrushingCharge), and Phase 3 (CataclysmSlam, CrossArenaRake, OverloadSurge, RuinousCharge).
- After each non-lethal opening closes—whether by a successful hit or timeout—the actor schedules another attack cycle.
- The next attack is randomly selected from configurable pattern IDs. The selector avoids choosing the immediately previous pattern when another valid pattern is available.
- The actor broadcasts the attack telegraph and invokes the Blueprint event `OnColossusAttackExecutionRequested(AttackId, CombatPhase)` so the authored attack animation/logic can run.
- The attack Blueprint or animation notify must call `CompleteAttackRecovery` after the attack and recovery are finished. This opens the next short weak-point window. The next attack cycle is not advanced until that notify arrives. Phase 1/2/3 exposure windows default to 3.5/2.75/2.0 seconds; telegraph times default to 1.6/1.25/0.95 seconds respectively. These are tuning defaults, not tested difficulty values.
- If the boss is defeated, its pending attack timer is cleared, movement is disabled, collision is disabled, and the defeat delegate is broadcast.

## Intended Chapter 2 combat loop

1. Mike and LETHAL disable the support emitters, earning the first weak-point opening.
2. Mike attacks the exposed biological structure. A successful hit closes the opening immediately; unused time also closes it.
3. The Colossus pauses, selects a different attack pattern, and broadcasts a readable telegraph.
4. The Blueprint attack implementation plays the appropriate attack (for example, GroundSlam, SiegePulse, ForwardCharge or DebrisSweep), including its hit window and recovery.
5. At the end of the authored recovery, an animation notify calls `CompleteAttackRecovery`.
6. The weak point opens for a short configurable window. Mike must reposition and deal damage before it closes.
7. The loop continues with different attack patterns until the Colossus is defeated. Phase 2 and Phase 3 use separate attack families and shorter telegraphs/exposure windows. Bind the existing phase-change delegate to distinct arena destruction, route closures, new cover/safe lanes and stronger attack presentation.

The C++ boss actor coordinates attack-cycle timing, pattern selection, telegraphs, recovery notification and weak-point windows. The separate arena phase controller listens to health-phase events and applies authored arena state changes. It does not itself animate limbs, apply area damage, spawn debris, build safe lanes, destroy arena geometry or author audiovisual effects. Those are Blueprint/level responsibilities.

## Level-authoring requirements

- Create a very large original biological creature mesh and animation rig; do not reuse a machine/carrier silhouette.
- Create Blueprint implementations for each configured attack ID. Each must have clear anticipation, a gameplay hit window, damage/avoidance logic, and recovery.
- Connect `OnColossusAttackExecutionRequested` to the matching attack animation/logic.
- Call `CompleteAttackRecovery` from the appropriate animation notify or Blueprint completion point; failing to call it intentionally leaves the boss in its attack/recovery state with no new opening.
- Connect attack IDs to attack animations, collision windows, Niagara/audio cues and safe-zone indicators.
- Create a weak-point material/mesh state and connect it to `OnColossusWeakPointStateChanged`.
- Use `AOWColossusArenaPhaseController` to bind phase changes to deterministic arena destruction set pieces, route closures and new traversal routes. Its Phase 2/3 arrays switch actor visibility/collision and trigger assigned `AOWCityDestructionSetPiece` actors. See `docs/CHAPTER_2_COLOSSUS_ARENA_PHASE_INTEGRATION.md` for level setup. Phase 2 should visibly alter the arena and introduce the second attack family; Phase 3 should change traversal/safe zones again and use the final attack family. Keep safe lanes readable even as the pressure increases.
- Bind `OnColossusDefeated` to the campaign beat completion only after the encounter's final state is presented.
- Add Supreme infantry sparingly as pressure, not as repeated waves.

## Validation status

Static source assertions only. No Unreal Engine 5.4 compile, UHT pass, editor launch, Blueprint implementation, animation integration, map authoring, or gameplay test has been performed.
