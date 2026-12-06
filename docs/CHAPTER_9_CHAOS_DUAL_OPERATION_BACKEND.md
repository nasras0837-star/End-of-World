# Chapter 9 — Hel and Cruel Dual-Operation Backend

`AOWChaosDualOperationProgression` enforces two separate boss operations and the regroup between them.

## Hel operation
- `ConfirmSilenceFacilityEntered` completes the initial facility-entry beat and triggers the authored infiltration presentation.
- Three unique restraint emitters: `HelEmitterOne`, `HelEmitterTwo`, `HelEmitterThree`.
- All three must be disabled during `ControlTheField`.
- `BeginHelChamber` starts the Hel boss beat only after the field is controlled and broadcasts `OnBossEncounterStarted` plus `OnHelBossEncounterStarted`.
- `NotifyHelDefeated` completes Hel's defeat beat; Hel is defeated, not captured.

## Inter-operation and Cruel
- Regroup and entry into the execution yard are separate progression beats.
- Two deployment lanes (`DeploymentLaneNorth`, `DeploymentLaneSouth`) must be disabled during `BreakTheFormation`.
- `BeginCruelChallenge` starts the Cruel boss beat only after both lanes are disrupted and broadcasts `OnBossEncounterStarted` plus `OnCruelBossEncounterStarted`.
- `NotifyCruelDefeated` completes Cruel's defeat beat; Cruel is defeated, not captured.
- `ConfirmFinalRouteIntel` completes the final route intelligence beat only after Cruel's defeat.

This progression actor does not implement Hel's temporal traps, Cruel's aggressive boss AI, either level, or the separate operation's visuals/audio. Keep Hel's cold suppression facility and Cruel's industrial execution yard distinct.

Static source review only; no UE5.4 compile/UHT/editor/boss/level-transition test.

## Checkpoint restoration

On BeginPlay, completed Hel and Cruel defeat states and previously completed emitter/lane sets are reconstructed from the campaign director's completed beats. A checkpoint after either operation preserves the correct handoff prerequisites.

## Campaign director synchronization

This progression actor listens for the campaign director's `OnBeatStarted` event and rebuilds persistent state from completed beats. State reconciliation therefore also runs when a save is restored after the actor has already begun play.
