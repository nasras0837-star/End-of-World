# Chapter 7 — Brood Defeat and Sofia Rescue Progression

`AOWSofiaRescueProgression` owns the Chapter 7 encounter-to-rescue sequence.

## Campaign beat order correction

The boss fight must allow the four LETHAL support openings during combat before Brood's defeat. The Chapter 7 beat list therefore separates the boss encounter introduction from its defeat:

`TheArena` → `BroodTheBrute` → `LethalOpening` → `BroodDefeated` → `SofiaRescue` → `BattlefieldConversation` → `FullSquad`.

## Runtime contract

- `BeginBroodEncounterBeat` completes the encounter-introduction beat and broadcasts `OnBroodEncounterActivated` to start the authored boss fight.
- Four unique support actions are required during the fight: `AndreInterrupt`, `MarcelloExposesArmor`, `HankDisablesRestraints`, `NoraCountersTechnique`.
- `NotifyBroodDefeated` is rejected until the opening actions are complete and the exact defeat beat is active.
- `ConfirmSofiaFreed` cannot run until Brood is defeated. It immediately emits `OnSofiaFreed` for the authored rescue sequence and squad availability.
- Conversation and full-squad restoration are separately gated.

Brood is defeated, not captured. Sofia is freed immediately afterward. The four squad actions create Mike's opportunity; they do not automatically defeat the boss.

Static source review only; no UE5.4 compile/UHT/editor/boss/rescue/cinematic test.

## Checkpoint restoration

On BeginPlay, Brood encounter, defeat, Sofia rescue, conversation and full-squad flags are rebuilt from completed campaign beats. Brood's defeat gate checks that `LethalOpening` is in the director's completed-beat list, so a checkpoint at `BroodDefeated` does not require repeating the squad actions.

## Campaign director synchronization

This progression actor listens for the campaign director's `OnBeatStarted` event and rebuilds persistent state from completed beats. State reconciliation therefore also runs when a save is restored after the actor has already begun play.
