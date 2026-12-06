# Chapter 6 — Nora Alliance Progression Backend

`AOWNoraAllianceProgression` enforces the canonical sequence around Nora's defeat, capture, conversations, voluntary alliance and squad integration.

## Strict sequence

1. `NotifyNoraDefeated` completes `NoraTheQueen` only after the boss duel has actually been won.
2. `ConfirmNoraCaptured` completes `TheTurningPoint`; this is the one CHAOS commander capture in the campaign.
3. Four unique conversation milestones must be registered on `TheConversations`: Supreme history, witnessed future timeline, Pinnacle, and the anti-GENESIS threat.
4. `ConfirmVoluntaryAlliance` completes `VoluntaryChoice` only after the capture and all conversation milestones.
5. `ConfirmNewFormation` completes `NewFormation` and emits the event for Blueprint squad integration.

The alliance is explicitly voluntary. The backend does not use mind control, coercion or an automatic squad assignment before the alliance event. It does not grant Nora knowledge of Todd's Project HUMAN EVOLUTION or his secret GENESIS plans.

Bind `OnNoraVoluntaryAllianceAccepted` to the authored alliance presentation and `OnNoraIntegratedIntoSquad` to squad roster/loadout activation. Other CHAOS commanders must not use this capture progression.

Static source review only; no UE5.4 compile/UHT/editor/cinematic/squad playtest.

## Checkpoint restoration

On BeginPlay, Nora's defeated, captured, allied and integrated flags are reconstructed from completed campaign beats. A checkpoint resuming at `VoluntaryChoice` or `NewFormation` recognizes earlier requirements rather than forcing the player to repeat completed story beats. In-progress conversation milestones can be repeated if the checkpoint was saved before the conversation beat completed.

## Campaign director synchronization

This progression actor listens for the campaign director's `OnBeatStarted` event and rebuilds persistent state from completed beats. State reconciliation therefore also runs when a save is restored after the actor has already begun play.
