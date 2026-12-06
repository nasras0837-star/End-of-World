# Chapter 10 — Oblivion Three-Phase and Ending Progression Backend

`AOWOblivionCampaignProgression` connects the final encounter's authored phase outcomes and story ending to the exact Chapter 10 beat sequence.

## Approach and phase gates

- `ConfirmFinalOperationStarted` completes `FinalOperation` and triggers the final-operation presentation.
- Three unique command-ring nodes (`CommandRingNorth`, `CommandRingSouth`, `CommandRingCore`) must be disabled to complete `BreakCommandRing`.
- `ConfirmCitadelReached` completes `TheCitadel` and triggers the citadel-arrival presentation.
- `BeginOblivionEncounter` is rejected until the citadel has been reached.

## Phase gates

- `BeginOblivionEncounter` advances the encounter-introduction beat and starts the authored boss encounter.
- Dominion requires both `DominionAnchorNorth` and `DominionAnchorSouth`.
- Temporal Rupture requires `TemporalRouteStabilized` and `RealThreatIdentified`.
- The Last Command requires `SquadInterruption`, `GenesisSecured` and `MikeFinalSequence`.
- Each phase advances only after its exact action requirements are satisfied.

## Ending gates

- `NotifyOblivionEscaped` confirms Oblivion is defeated but escapes; do not mark him dead or captured.
- `ConfirmFirstOneRevealed` gates the First One revelation after Oblivion's escape.
- `ConfirmWarBeyondEarthEpilogue` completes the final campaign beat only after that revelation.

The First One remains the true ruler above the other Supreme rulers. Do not invent additional SHE biography or powers. No LETHAL member or Nora learns Todd's Project HUMAN EVOLUTION or secret GENESIS plans. The GENESIS betrayal/android plot remains after Part 3.

This actor does not implement Oblivion's health/damage/attack state machine, spatial/temporal effects, citadel, reinforcements, cinematics or dialogue assets. Boss phase events must call these progression methods only after actual gameplay criteria are met.

Static source review only; no UE5.4 compile/UHT/editor/boss/ending test.

## Checkpoint restoration

On BeginPlay, final-operation, command-ring, citadel, encounter, Dominion, Temporal Rupture, Last Command, escape, revelation and epilogue state is reconstructed from completed campaign beats. The final boss sequence can resume at the saved next beat without requiring completed approach or phase gates again.

## Campaign director synchronization

This progression actor listens for the campaign director's `OnBeatStarted` event and rebuilds persistent state from completed beats. State reconciliation therefore also runs when a save is restored after the actor has already begun play.
