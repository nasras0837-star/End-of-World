# Ten-Chapter Backend Authoring Matrix

This matrix connects the ten canonical campaign sequences to the C++ progression backend. The campaign director already defines the canonical ordered beat IDs. Dedicated objective actors own mechanics where they exist; `AOWCampaignBeatObjective` is the shared strict-order gate for authored interactions, encounter completion and destroyed targets.

## Ownership rules

- One progression owner per beat. Never let an encounter director and an objective actor both call `CompleteCurrentBeat` for the same beat.
- Every beat must begin only when the campaign director reports its exact chapter and beat.
- A boss defeat, story reveal, rescue, or intel recovery should be a verified gameplay/story event—not a timer that silently skips content.
- All story presentation is allowed to be Blueprint-authored, but progression acceptance remains in C++.
- The matrix is an authoring contract, not evidence that maps, assets, animations, dialogue or every objective are already implemented.

## Chapter 1 — The Day Earth Fell

Canonical beats: `CityInvasion`, `CivilianRescue`, `LethalAssembles`, `HoldTheLine`, `ReachMarshall`, `HelicopterFireSupport`, `ArmoredConvoy`, `CarrierApproach`, `InvasionCarrierBoss`, `ChapterAftermath`.

| Beat | Backend owner / acceptance condition |
|---|---|
| CityInvasion | Chapter One mission flow and configured opening encounter; clear the opening defense objective. |
| CivilianRescue | Existing rescue objective; every required civilian/rescue point secured. |
| LethalAssembles | Mission flow; required squad members reach assembly triggers. |
| HoldTheLine | Encounter completion objective; all configured defense waves cleared. |
| ReachMarshall | Player reaches Marshall's command/meeting trigger. |
| HelicopterFireSupport | Existing helicopter objective; all assigned aerial threats defeated. |
| ArmoredConvoy | Existing convoy objective; ordered route checkpoints and ambush threats cleared. |
| CarrierApproach | Existing carrier approach objective; ordered checkpoints and forward guard cleared. |
| InvasionCarrierBoss | Carrier boss defeat event accepted by its chapter progression owner. |
| ChapterAftermath | Authored aftermath/interact action; explicit final beat completion. |

## Chapter 2 — The Colossus

Canonical beats: `BrokenPerimeter`, `EvacuationRoute`, `FirstSight`, `StudyTheBeast`, `BreakTheArmor`, `TheLastStand`, `WhatTheyCameFor`.

| Beat | Backend owner / acceptance condition |
|---|---|
| BrokenPerimeter | Existing perimeter objective; defense encounter fully cleared. |
| EvacuationRoute | Existing route/rescue objective; all assigned rescue points secured on the selected route. |
| FirstSight | Existing reveal/survival objective; survive the configured observation window. |
| StudyTheBeast | Existing study objective; unique boss attack signatures observed and support network scanned. |
| BreakTheArmor | Existing support objective; all required emitters disabled, exact beat accepted, weak point exposed. |
| TheLastStand | Existing Colossus chapter objective; boss defeat event accepted. |
| WhatTheyCameFor | Existing artifact pickup; player recovers the artifact on the exact final beat. |

## Chapter 3 — War Machine

Canonical beats: `ServiceBreach`, `SilentAlarms`, `AssemblyLine`, `WarMachineBoss`, `SearchDirective`, `BroodsAmbush`, `SofiaTaken`, `Captive`.

| Beat | Required backend signals |
|---|---|
| ServiceBreach | Register `MainAccessOpened` OR `MaintenanceRouteOpened`; both paths converge to the same beat. Implement the choice as one accepted route action, not two required actions. |
| SilentAlarms | Encounter clear plus `RelayAlphaDisabled`, `RelayBetaDisabled` and `PowerLinkInterrupted`. |
| AssemblyLine | `ProductionControlDisabled`, `UpperPlatformCrossed`, `AssemblyExitReached`; timed hazards are gameplay, not auto-complete timers. |
| WarMachineBoss | `AOWWarMachineChapterObjective`; boss defeat event is the sole progression owner. |
| SearchDirective | `CommandDataRecovered`; show only the persistent search directive, never Todd's secret. |
| BroodsAmbush | Authored ambush sequence reaches its playable survival/extraction outcome; Brood is not captured. |
| SofiaTaken | Story event confirms Brood escapes with Sofia; set Sofia unavailable to active squad support. |
| Captive | Authored captive scene establishes Sofia's refusal and Oblivion's order to keep her alive; no secret knowledge is disclosed. |

## Chapter 4 — The Dreadnought

Canonical beats: `CounterstrikeBriefing`, `UnderTheFlightPath`, `BoardingRun`, `HangarWar`, `TheShipMoves`, `CommandSpine`, `BreakDeploymentGrid`, `EscapeVector`, `CommandTrail`.

| Beat | Required backend signals |
|---|---|
| CounterstrikeBriefing | `BriefingAcknowledged`; unlock the forward assault route. |
| UnderTheFlightPath | Encounter clear and `LaunchTeamsSuppressed`; player reaches insertion staging area. |
| BoardingRun | `BoardingClampSecured`, `HullEntryReached`; traversal failure returns to a safe checkpoint. |
| HangarWar | Hangar encounter cleared and `DeploymentMachineryDisabled`. |
| TheShipMoves | `DeckShiftSurvived`, `NewCoverRouteReached`; movement cues precede deck/cover changes. |
| CommandSpine | `HankInterfaceCompleted` while defense encounter is cleared; squad members support but do not replace Mike. |
| BreakDeploymentGrid | `AOWDreadnoughtGridObjective`; unique `GridNodeA`, `GridNodeB`, `GridNodeC` disable signals across three distinct spaces. |
| EscapeVector | `EscapeRouteReached` after the extraction encounter; fail/retry must not skip the escape. |
| CommandTrail | `NavigationDataRecovered`; unlock Chapter 5 lead. |

## Chapter 5 — The Abomination

Canonical beats: `DeadSignal`, `QuarantineLine`, `TheRecords`, `ContainmentFailure`, `TheHuntBegins`, `Adaptation`, `ContainTheAbomination`, `WhatTheExperimentsMean`.

| Beat | Required backend signals |
|---|---|
| DeadSignal | `OutpostSignalLocated`; transition from Chapter 4 intelligence. |
| QuarantineLine | Survivor rescue requirements plus quarantine checkpoint encounter cleared. |
| TheRecords | `ResearchArchiveRecovered`; reveal Supreme experimentation, not Todd's private project. |
| ContainmentFailure | `PowerControlRestored` and `ContainmentRouteOpened`; hazards change according to authored order. |
| TheHuntBegins | `CreatureTrailConfirmed`; start the pursuit state. |
| Adaptation | `AOWAbominationAdaptationDirector`; repeated ranged, melee and explosive tactics trigger distinct readable counter-adaptations without damage immunity. |
| ContainTheAbomination | Dedicated creature boss defeat/containment event; do not rely on actor destruction alone. |
| WhatTheExperimentsMean | `ResearchEvidenceSecured`; unlock Chapter 6 signal. |

## Chapter 6 — The Queen

Canonical beats: `TheQueensSignal`, `OuterCourt`, `SilentGallery`, `NoraTheQueen`, `TheTurningPoint`, `TheConversations`, `VoluntaryChoice`, `NewFormation`.

| Beat | Required backend signals |
|---|---|
| TheQueensSignal | `NoraSignalTriangulated`; trace the Chapter 5 archive. |
| OuterCourt | Outer-court encounter cleared. |
| SilentGallery | `GalleryRouteCompleted` and authored lore triggers viewed; no lore trigger may reveal Todd's secret. |
| NoraTheQueen | `AOWNoraAllianceProgression::NotifyNoraDefeated`; duel defeat must be real. |
| TheTurningPoint | `AOWNoraAllianceProgression::ConfirmNoraCaptured`; only Nora is captured among CHAOS commanders. |
| TheConversations | Four unique milestones enforced by `AOWNoraAllianceProgression`: `SupremeHistoryDiscussed`, `FutureTimelineDiscussed`, `PinnacleDiscussed`, `AntiGenesisThreatDiscussed`. |
| VoluntaryChoice | `AOWNoraAllianceProgression::ConfirmVoluntaryAlliance`; requires capture and all conversation milestones. |
| NewFormation | `AOWNoraAllianceProgression::ConfirmNewFormation`; Nora becomes available only after voluntary alliance. |

## Chapter 7 — The Brute

Canonical beats: `TheTrail`, `TheStronghold`, `SignsOfSofia`, `TheArena`, `BroodTheBrute`, `LethalOpening`, `BroodDefeated`, `SofiaRescue`, `BattlefieldConversation`, `FullSquad`.

| Beat | Required backend signals |
|---|---|
| TheTrail | `BroodRouteLocated` using Nora's limited interpretation plus Marshall's planning. |
| TheStronghold | Stronghold encounter cleared and fortification route action accepted. |
| SignsOfSofia | `SofiaAliveEvidenceFound`. |
| TheArena | `SofiaHoldingAreaLocated`; start the boss/rescue encounter. |
| BroodTheBrute | `AOWSofiaRescueProgression::BeginBroodEncounterBeat`; starts the boss fight. |
| LethalOpening | `AOWSofiaRescueProgression` requires `AndreInterrupt`, `MarcelloExposesArmor`, `HankDisablesRestraints`, `NoraCountersTechnique`. |
| BroodDefeated | `AOWSofiaRescueProgression::NotifyBroodDefeated`; Brood is defeated, not captured. |\n| SofiaRescue | `AOWSofiaRescueProgression::ConfirmSofiaFreed` immediately after defeat; restore her active squad eligibility. |
| BattlefieldConversation | `BroodConversationCompleted`; Brood may withhold/deceive, but no invented omniscience. |
| FullSquad | `FullSquadReassembled`; unlock Chapter 8. |

## Chapter 8 — The Warrior

Canonical beats: `RelayIntercept`, `AcrossTheDivide`, `RelayNetwork`, `ArtemisAppears`, `TheWarriorsTrial`, `RelayCollapse`, `LimitedTruth`, `NextThreat`.

| Beat | Required backend signals |
|---|---|
| RelayIntercept | `ArtemisTransmissionLocated`. |
| AcrossTheDivide | Traversal checkpoints `BridgeCrossed`, `MovingPlatformCrossed`, `RavineExitReached`. |
| RelayNetwork | `AOWArtemisRelayObjective`; defended `RelayControlRoom`, exposed `RelayClimbNode`, timed `RelayTimedNode`. |
| ArtemisAppears | Scripted challenge/withdrawal event; do not activate full boss defeat progression early. |
| TheWarriorsTrial | Dedicated Artemis duel defeat event with ranged, mobility and melee phases. |
| RelayCollapse | `CollapseRouteEscaped`; arena transition remains readable and survivable. |
| LimitedTruth | `ArtemisIntelligenceRecovered`; only approved strategy/relay/Pinnacle clues. |
| NextThreat | `HelAndCruelOperationsLocated`; maintain two separate Chapter 9 operations. |

## Chapter 9 — The Torturer and The Executioner

Canonical beats: `SilenceFacility`, `ControlTheField`, `HelChamber`, `HelDefeated`, `InterOperationRegroup`, `ExecutionYard`, `BreakTheFormation`, `CruelsChallenge`, `CruelDefeated`, `FinalRoute`.

| Beat | Required backend signals |
|---|---|
| SilenceFacility | `SuppressionFacilityEntered`; start Hel operation. |
| ControlTheField | `AOWChaosDualOperationProgression`; three Hel restraint emitters disabled. |
| HelChamber | `AOWChaosDualOperationProgression::BeginHelChamber`; start Hel boss encounter after emitters are disabled. |
| HelDefeated | `AOWChaosDualOperationProgression::NotifyHelDefeated`; Hel is defeated, not captured. |
| InterOperationRegroup | `RegroupBriefingAcknowledged`; separate map/arena and recovery window. |
| ExecutionYard | `ExecutionDeploymentInterrupted`; start Cruel operation in a distinct environment. |
| BreakTheFormation | `AOWChaosDualOperationProgression`; north and south deployment lanes disabled. |
| CruelsChallenge | `AOWChaosDualOperationProgression::BeginCruelChallenge`; starts Cruel encounter after both lanes are disabled. |
| CruelDefeated | `AOWChaosDualOperationProgression::NotifyCruelDefeated`; Cruel is defeated, not captured. |
| FinalRoute | `OblivionRouteIntelCombined`; combine both operation fragments. |

## Chapter 10 — Oblivion

Canonical beats: `FinalOperation`, `BreakCommandRing`, `TheCitadel`, `OblivionEncounter`, `Dominion`, `TemporalRupture`, `TheLastCommand`, `OblivionEscapes`, `FirstOneRevealed`, `TheWarBeyondEarth`.

| Beat | Required backend signals |
|---|---|
| FinalOperation | `FinalBriefingAcknowledged`; all available LETHAL including Sofia and Nora are eligible. |
| BreakCommandRing | Command relay actions `CommandRelayAlphaDisabled`, `CommandRelayBetaDisabled`, `CommandRelayGammaDisabled` and elite encounter cleared. |
| TheCitadel | `FoldedSpaceRouteCompleted`; navigation landmarks remain readable. |
| OblivionEncounter | `AOWOblivionCampaignProgression::BeginOblivionEncounter`; activates the boss encounter. |
| Dominion | `AOWOblivionCampaignProgression` requires north and south Dominion anchors. |
| TemporalRupture | Requires `TemporalRouteStabilized` and `RealThreatIdentified`; no arbitrary health reset. |
| TheLastCommand | Requires `SquadInterruption`, `GenesisSecured`, `MikeFinalSequence`. |
| OblivionEscapes | `AOWOblivionCampaignProgression::NotifyOblivionEscaped`; defeated but escapes. |
| FirstOneRevealed | `ConfirmFirstOneRevealed`; First One is above the other rulers; SHE details remain limited to established canon. |
| TheWarBeyondEarth | `ConfirmWarBeyondEarthEpilogue`; final campaign beat only after the First One revelation. |

## Validation and production status

- Campaign director contains all ten chapter beat lists.
- Reusable strict-order objective supports encounter, target-destruction and authored-action requirements.
- Chapter 3 War Machine defeat has a dedicated campaign progression bridge.
- Chapter 1 and 2 have multiple bespoke objective implementations.
- Other rows are authoring requirements until corresponding level actors, boss-specific systems, Blueprint bindings and content are created and tested.
- Run `python Tools/Validation/validate_campaign_backend.py` for repository-level static consistency checks.
- Unreal Engine 5.4 compile/UHT, map validation, automation tests and full playthrough remain mandatory before declaring the campaign backend complete.
