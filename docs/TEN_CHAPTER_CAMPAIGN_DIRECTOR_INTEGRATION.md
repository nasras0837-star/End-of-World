# Ten-Chapter Campaign Director — Integration Guide

## Purpose
`AOWCampaignDirector` is the reusable, data-driven progression controller for the ten-chapter single-player campaign. It provides a common progression API so each chapter does not need a separate progression implementation.

## Source
- `Source/EndOfWorld/Public/OWCampaignDirector.h`
- `Source/EndOfWorld/Private/OWCampaignDirector.cpp`

## Default chapter beats
1. **The Day Earth Fell:** CityInvasion, CivilianRescue, LethalAssembles, HoldTheLine, ReachMarshall, HelicopterFireSupport, ArmoredConvoy, CarrierApproach, InvasionCarrierBoss, ChapterAftermath.
2. **The Colossus:** BrokenPerimeter, EvacuationRoute, FirstSight, StudyTheBeast, BreakTheArmor, TheLastStand, WhatTheyCameFor.
3. **War Machine:** ServiceBreach, SilentAlarms, AssemblyLine, WarMachineBoss, SearchDirective, BroodsAmbush, SofiaTaken, Captive.
4. **The Dreadnought:** CounterstrikeBriefing, UnderTheFlightPath, BoardingRun, HangarWar, TheShipMoves, CommandSpine, BreakDeploymentGrid, EscapeVector, CommandTrail.
5. **The Abomination:** DeadSignal, QuarantineLine, TheRecords, ContainmentFailure, TheHuntBegins, Adaptation, ContainTheAbomination, WhatTheExperimentsMean.
6. **The Queen:** TheQueensSignal, OuterCourt, SilentGallery, NoraTheQueen, TheTurningPoint, TheConversations, VoluntaryChoice, NewFormation.
7. **The Brute:** TheTrail, TheStronghold, SignsOfSofia, TheArena, BroodTheBrute, LethalOpening, SofiaRescue, BattlefieldConversation, FullSquad.
8. **The Warrior:** RelayIntercept, AcrossTheDivide, RelayNetwork, ArtemisAppears, TheWarriorsTrial, RelayCollapse, LimitedTruth, NextThreat.
9. **The Torturer and The Executioner:** SilenceFacility, ControlTheField, HelChamber, HelDefeated, InterOperationRegroup, ExecutionYard, BreakTheFormation, CruelsChallenge, CruelDefeated, FinalRoute.
10. **Oblivion:** FinalOperation, BreakCommandRing, TheCitadel, OblivionEncounter, Dominion, TemporalRupture, TheLastCommand, OblivionEscapes, FirstOneRevealed, TheWarBeyondEarth.

## Blueprint integration
1. Place one `AOWCampaignDirector` in the persistent campaign level or a dedicated persistent gameplay framework.
2. Bind `OnChapterStarted` to chapter title/briefing, map/level streaming orchestration and chapter-specific setup.
3. Bind `OnBeatStarted` to activate the authored objective, encounter, cinematic or set piece associated with that beat ID.
4. Bind `OnBeatCompleted` for HUD updates, objective cleanup and any beat-completion presentation.
5. Bind `OnChapterCompleted` to chapter-end presentation, reward/unlock logic and the authored transition.
6. Call `StartNextChapter` only after the player completes the chapter-end transition and the next chapter content is ready.
7. Bind `OnCampaignCompleted` to the campaign-ending flow after Chapter 10.

## Progression API
- `StartCampaign(1)` starts the campaign at Chapter 1 by default.
- `StartChapter(ChapterNumber)` starts a configured chapter and its first beat.
- `CompleteCurrentBeat(BeatId)` accepts only the currently active beat. Wrong or out-of-order IDs are rejected.
- `StartNextChapter()` advances only after the current chapter is complete and will not advance past Chapter 10.
- Getter functions expose current chapter, chapter ID, beat ID/index, completion state and completed beat IDs.
- Chapter definitions are editable on the actor defaults; the built-in defaults contain all ten chapter sequences.

## Direct objective and encounter bindings

Two existing gameplay actors can now complete campaign beats without a custom Blueprint call:

- **Mission trigger:** assign its optional `CampaignDirector` reference and `CampaignBeatId`. When the player overlaps the trigger, it asks the campaign director to complete that exact active beat. The one-shot trigger is consumed only if progression accepts the beat. The existing `OnObjectiveTriggered` event still broadcasts after acceptance. Leave the campaign reference or beat ID unset when the trigger is not responsible for campaign progression.
- **Encounter director:** assign its optional `CampaignDirector` reference and `CampaignBeatId`. When every configured wave has spawned and all spawned enemies are gone, it asks the campaign director to complete the bound beat. Its existing `OnEncounterCompleted` Blueprint event still fires. Leave the binding unset for encounters that are optional or do not end a campaign beat.

For both actors, bind only the beat that is active when the trigger/encounter completes. A rejected or mistimed beat ID is not silently advanced. Boss actors and bespoke objectives should call `CompleteCurrentBeat` only after their actual success condition is met; do not use a simple overlap to fake a boss defeat.

## Save integration
When a chapter starts and when a beat completes, the director updates `UOWCampaignSaveSubsystem::SetAutoSaveProgress` with the current chapter, next beat (or chapter-complete marker), and completed beat IDs. This updates the autosave progress metadata. It does not itself write a save file immediately; the existing autosave timer or an explicit save action performs the write.

After `LoadLatestCheckpoint` succeeds, pass its returned `OutChapterIndex`, `OutCheckpointId` and `OutCompletedObjectives` to `AOWCampaignDirector::RestoreProgress` when the checkpoint ID represents the director's next-beat ID. This restores the current beat and emits the corresponding chapter/beat-start event so Blueprint can reactivate the correct content. The director also recognizes its `CHAPTER_XX_COMPLETE` marker and restores a completed chapter. If a manually authored checkpoint uses a different ID, the game must map that checkpoint to the correct chapter/beat before calling `RestoreProgress`; an unrelated checkpoint ID is rejected rather than guessed.

## Important boundaries
- The director does not create or load maps, run objective logic, drive vehicles, implement boss AI, play cinematics, or author dialogue. The encounter director can spawn configured infantry waves, and mission triggers/encounters can optionally signal campaign beat completion, but designers must still author and connect the content.
- Blueprint/level content must bind each beat ID to real game content and call `CompleteCurrentBeat` only after the objective has genuinely succeeded.
- Use either `AOWCampaignDirector` for the campaign-wide flow or the legacy `AOWChapterOneDirector` for a Chapter 1-only prototype level. Do not run both as competing progression authorities in the same level.
- The Chapter 1 default beat list here includes the full expanded production sequence. Its order differs from the earlier eight-beat Chapter 1 prototype director; migrate the level Blueprint to this list when adopting the shared director.
- Chapter transitions, checkpoint restoration, resuming the exact beat after loading, arbitrary world-state persistence, and multi-slot/manual-save design remain separate work.
- Mike and every LETHAL member retain unlimited ammunition. This framework does not add ammo pickups or scarcity.

## Verification status
The source and configuration can be statically inspected, but this class has not been compiled by Unreal Header Tool or UnrealBuildTool and has not been exercised in an Unreal Editor session. Treat it as an implementation scaffold pending UE5.4 compilation and Blueprint integration.
