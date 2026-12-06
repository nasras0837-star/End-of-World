# Chapter 1 Mission Flow Integration

## Purpose

`AOWChapterOneMissionFlow` is the single Chapter 1 progression adapter between authored objective triggers, encounter actors, and the ten-chapter `AOWCampaignDirector`. It prevents each trigger and encounter from independently advancing the same campaign beat.

## Level setup

1. Add one `AOWCampaignDirector` actor to the Chapter 1 persistent level.
2. Add one `AOWChapterOneMissionFlow` actor and assign its Campaign Director reference.
3. Populate the flow's `Stages` array in exact campaign order. Each entry needs a BeatId and an `AOWMissionObjectiveTrigger` reference. Use the default Chapter 1 IDs below.
4. Optionally assign an `AOWEncounterDirector` for infantry waves, an `AOWInvasionCarrierBoss` for the Carrier boss stage, an `AOWCivilianRescueObjective` for civilian rescue, an `AOWLethalAssemblyObjective` for the LETHAL rally, or an `AOWHoldTheLineObjective` for the evacuation defense. Assign only one special handler per stage.
5. Do not assign CampaignDirector/CampaignBeatId on the stage's objective trigger or encounter director when they are controlled by this flow. The flow is the sole progression authority.
6. Call `StartChapterOne` from the level's authored start sequence (or a Blueprint begin-play gate after player possession and level readiness).
7. Implement the flow's Blueprint events for HUD objective text, cinematics, VO, squad commands, mission scripting and transition presentation.

## Stage order

| Index | BeatId | Suggested Chapter 1 content | Completion mode |
|---:|---|---|---|
| 0 | CityInvasion | Initial city attack and first combat | Encounter completion |
| 1 | CivilianRescue | Reach and secure civilian rescue zone | CivilianRescue objective completion |
| 2 | LethalAssembles | LETHAL squad assembly and introduction | SquadAssembly objective completion |
| 3 | HoldTheLine | Defend the evacuation corridor | Explicit: defense condition |
| 4 | ReachMarshall | Advance to Marshall's command position | Trigger overlap |
| 5 | HelicopterFireSupport | Helicopter support combat/set piece | Explicit: sequence complete |
| 6 | ArmoredConvoy | Convoy movement and ambush | Explicit: convoy sequence complete |
| 7 | CarrierApproach | Advance through the carrier approach | Trigger overlap |
| 8 | InvasionCarrierBoss | Invasion Carrier boss encounter | Encounter completion |
| 9 | ChapterAftermath | Final aftermath and chapter handoff | Explicit: aftermath complete |

Each stage must have its own placed trigger volume. For infantry combat stages, assign a configured Encounter Director. The trigger starts that encounter; the flow advances only when its completion event fires. For `CivilianRescue`, assign an `AOWCivilianRescueObjective` with the placed civilian actors and required rescue count; the flow waits for its completion event. For `LethalAssembles`, assign an `AOWLethalAssemblyObjective` with the required squad member actors and rally radius; the objective releases staged members and polls their positions until all four arrive. For `HoldTheLine`, assign an `AOWHoldTheLineObjective`; the flow starts its defense timer when the trigger is reached and waits for the objective's completion event. Register each spawned hostile that can contest the evacuation perimeter with RegisterThreat and call UnregisterThreat on defeat/despawn. Defense progress pauses while at least one registered hostile is inside the configured radius; progress resumes when the perimeter is clear. For `InvasionCarrierBoss`, assign the placed `AOWInvasionCarrierBoss` reference; the trigger starts its attack loop and the flow waits for the boss-defeated event. Set `bCompleteOnTrigger` false for stages whose gameplay condition must be met after entering the zone. For those stages, the level Blueprint calls `CompleteCurrentStage` only after the rescue, assembly, defense, vehicle sequence, or cinematic condition actually succeeds. Keep it true only for simple reach-this-location beats.

## Runtime behavior

- BeginPlay binds stage trigger and encounter completion delegates and disables all stage triggers.
- `StartChapterOne` validates stage references, starts campaign chapter 1, then enables only stage 0.
- Reaching the active trigger raises `OnMissionStageTriggered`. If the stage has an encounter, it starts and the flow waits for the encounter completion delegate.
- If a squad assembly objective is assigned, the flow starts it and waits until all four required LETHAL members arrive inside the rally radius.
- If a Hold the Line objective is assigned, the flow starts the defense clock and waits for its completion event. Registered hostiles inside the defense radius pause progress; they do not reset already-earned defense time.
- If a civilian rescue objective is assigned, the flow starts it and waits until the required number of civilians have been rescued.
- If a carrier boss is assigned, the flow starts the boss encounter and waits for its native defeated event.
- If no encounter or boss is assigned and `bCompleteOnTrigger` is true, the stage completes on overlap.
- If no encounter is assigned and `bCompleteOnTrigger` is false, the flow remains on that stage. Blueprint gameplay calls `CompleteCurrentStage` after its success condition. The flow rejects completion before the trigger has been reached.
- Completing a stage calls `AOWCampaignDirector::CompleteCurrentBeat` once, emits `OnMissionStageCompleted`, disables the old trigger and enables the next trigger.
- After the final stage, the flow emits `OnChapterOneFlowCompleted`; the campaign director has already emitted ChapterCompleted.
- Objective triggers expose `SetTriggerEnabled` and ignore overlaps while disabled.

## Blueprint responsibilities and limitations

The C++ layer now supplies sequencing and event handoffs, not finished content. Designers still need to place and size trigger volumes, author encounter wave arrays and spawn markers, create objective HUD/waypoints, implement enemy AI presentation, rescue interactions, helicopter/convoy gameplay, boss phases, VO/cinematics, and the level transition.

`AOWLethalAssemblyObjective` validates a configured roster of squad members, accepts each required member once when inside the rally radius, and completes after the required count is present. Call `RegisterMemberAtRallyPoint(Member)` from the member's Blueprint when it reaches the rendezvous point. This tracks arrival; it does not command squad AI to navigate to the point.

The encounter director spawns configured Supreme infantry and waits for spawned actors to be destroyed. `AOWCivilianRescueObjective` tracks a configured list of civilian actors, validates the player is within interaction range, accepts each civilian only once, and completes when the required count is reached. Call `RescueCivilian(CivilianActor)` from the civilian's Blueprint interaction after its rescue action succeeds. On successful rescue the actor is hidden and collision disabled; Blueprint should play the rescue/follow/extraction presentation before calling the function. The existing `AOWInvasionCarrierBoss` exposes explicit activation and a native defeat event, and the flow can use that event to complete the Carrier boss beat. The boss still needs its Blueprint presentation, collision/damageable target components, attack VFX/audio, reinforcement spawning, weak-point visuals, arena setup and tuning. Its `ReinforcementDrop` choice currently only raises a Blueprint event; actual reinforcement spawning must be authored. A stage without an encounter completes on trigger overlap only when `bCompleteOnTrigger` is true. For rescue/defense/assembly/vehicle/cinematic objectives, set it false and have Blueprint call `CompleteCurrentStage` only after success. This provides a progression gate; it does not implement civilian navigation, fear reactions, voice lines, escort pathfinding, extraction transport, squad navigation/formation commands, defense, vehicle or cinematic gameplay itself.

Do not place both the legacy `AOWChapterOneDirector` and this flow as progression authorities in the same level. Use the shared `AOWCampaignDirector` plus this flow for Chapter 1.

## Save/resume caution

The campaign director stores chapter/beat metadata through the save subsystem, but a fully authored world-state restore (destroyed props, enemy wave state, civilian rescue state, vehicle state, boss phase, level streaming and active objective state) is not implemented. Save restoration must re-enable the matching stage and restore its world state before claiming seamless resume.


## Verification status

The code has received source-level inspection only. It has not been compiled with UnrealBuildTool or Unreal Header Tool, opened in Unreal Editor 5.4, validated in Blueprint, or playtested. No playable build is claimed.


## Encounter authoring validation

Before an encounter starts, `AOWEncounterDirector::ValidateEncounter` checks that the wave list is not empty, every wave has a WaveId and at least one spawn entry, every spawn has a valid Supreme infantry class, and every fallback transform is finite. Invalid configuration prevents the encounter from starting and calls the Blueprint event `OnEncounterConfigurationInvalid(WaveId, SpawnIndex)` so the level can surface an authoring error. Configure every wave and spawn entry before play; a missing class is no longer silently skipped.

The director's existing reinforcement telegraph event remains the hook for warning cues. Blueprint should use each wave's threat-direction metadata and the arena marker locations to make front, rear, flank and elevated arrivals readable before the telegraph lead time expires.



## LETHAL squad support behavior

LETHAL is an AI-controlled support squad. The player controls Mike Fate; the player does not issue tactical commands, select squad orders, or manage individual teammates. Squad members should autonomously follow Mike, engage nearby threats, reposition to stay useful, and respond to Mike being downed by attempting a revive while the remaining members provide nearby protection. Their assistance should create openings without taking over the combat or completing encounters for the player.

Do not build a tactical command wheel or require the player to assign Suppress, Flank, Breach, PrecisionMark, Rescue, or Defend orders. The existing tactical-order functions and encounter opportunity event are optional internal/authoring hooks only; they are not part of the intended player-facing control scheme and do not need to be wired into the Chapter 1 encounter. Rescue objectives remain driven by their own objective logic, not by player-issued squad orders.

Future squad-AI work should focus on autonomous target selection, sensible follow spacing, threat-aware repositioning, self-preservation, revive/guard priorities, and context-sensitive teammate callouts. Keep the support behavior readable and dependable while Mike remains the primary combatant.


## Encounter spawn pacing and failure handling

The encounter director now staggers each wave's enemy arrivals using the configurable `SpawnInterval` (default 0.65 seconds) rather than spawning every member of a wave in one frame. The existing `MaxAliveEnemies` cap remains enforced; when the cap is reached, the next spawn waits and retries while the completion poll continues tracking living enemies. Spawn markers are validated before the encounter starts, so a named marker requires a valid `SpawnMarkerSource` and a matching marker name.

If an actor spawn fails or a marker cannot be resolved at runtime, the encounter stops instead of silently treating the missing enemy as defeated. Blueprint receives `OnEncounterSpawnFailed(WaveId, SpawnIndex)` and `OnEncounterAborted(WaveId, SpawnIndex)` for diagnostics and recovery UI. `ResetEncounter` clears wave, polling, and staggered-spawn timers and destroys any surviving encounter enemies. Tune SpawnInterval and the reinforcement telegraph lead time together so arrival cues precede each wave without making combat feel artificially paused.


## Autonomous LETHAL target selection update

LETHAL squad members now score valid Supreme infantry targets instead of always selecting the nearest enemy. Target priority considers proximity to Mike, proximity to the squad member, whether the enemy is telegraphing an attack, and whether the enemy is already badly wounded. Role preferences create differentiated support behavior: Andre leans toward melee attackers and Bulwarks; Marcello and Sofia prioritize ranged suppressors and flankers; Hank favors ranged suppressors and Bulwarks; Nora favors flankers. This is autonomous AI behavior and requires no player command or tactical-order input. Squad members retain their current valid target until it is defeated or invalid, avoiding rapid target swapping. The score is a first-pass heuristic and needs encounter playtesting for balance.


## Autonomous LETHAL combat positioning update

When engaging a valid target, squad members now move toward role-specific firing positions distributed around the target rather than converging on the same point. Andre prefers close breacher spacing; Marcello and Sofia hold longer precision lanes; Hank, Marshall and Nora use intermediate support distances. Each member's stable role slot rotates around the Mike-to-target direction, helping the squad spread across distinct approach angles. Members stop and fire once they reach their position tolerance and clear their fire timer while repositioning. The desired radius is clamped by each member's effective combat range. This is a first-pass positional heuristic: it relies on navigable floor space and still needs NavMesh, line-of-sight, cover and live encounter tuning.


## Autonomous LETHAL cover selection

LETHAL squad members can use designer-placed `AOWCoverPoint` actors during autonomous combat; the player does not issue cover orders. Place each cover point at a usable protected position and configure:

- `CoverHalfWidth` to approximate the usable lateral width of the obstacle.
- `bHighCover` for full-height cover (preferred slightly when scoring).
- `GetCoverFacingVector` / actor forward direction pointing toward the expected enemy threat.
- `PlayerOffset` to position the squad member on the protected side of the obstacle.
- A collision-enabled obstacle that blocks the Visibility trace between the threat and the protected position.
- A reachable NavMesh path to the protected position.

At runtime, a squad member checks whether the current target has a clear Visibility trace to its position. If exposed, it evaluates nearby cover points within 1,700 Unreal units, checks threat-facing alignment and verifies that the obstacle blocks the threat-to-cover trace. The lowest-scoring available point is claimed, then the member navigates to its protected offset. A cover point is exclusive to one occupant and is released when the member leaves combat, is removed, or must prioritize reviving Mike.

When settled, the member checks a lateral peek position on the side facing the threat. If that firing lane is clear, the normal weapon trace can fire from that peek offset; otherwise the member remains protected and requests the Blueprint peek presentation hook. Implement `OnSquadCoverStateChanged` for cover enter/exit animation and `OnSquadCoverPeekRequested` for authored lean/peek presentation. These hooks do not create animation assets automatically.

Cover points are optional level-authored actors. If none are available, are occupied, incorrectly oriented, lack blocking geometry, or are outside the search radius, squad members fall back to their role-based combat positions. Cover navigation depends on a valid AI controller and NavMesh. This is a first-pass heuristic: no dynamic destructible-cover awareness, multi-height capsule clearance, full path-cost optimization, animation root-motion alignment, or in-editor gameplay validation is claimed.

## Chapter 1 arena-generated autonomous cover

The greybox `AOWChapterOneCombatArena` now creates nine `AOWCoverPoint` child actors alongside its nine full-height collision cover blocks: three in each of the left, center, and right combat lanes. Each child actor is positioned at floor height, faces the initial front approach, and receives a protected-side offset, lane-appropriate half-width, and high-cover flag. The child actors are discoverable by the existing autonomous LETHAL cover query, so the greybox no longer depends on designers manually placing every initial cover marker.

When using a different enemy approach direction or replacing the greybox with production geometry, adjust the cover actor yaw and protected-side offset so the cover-facing vector points toward the threat and the offset lies behind collision geometry. Keep the obstacle on the Visibility trace channel and ensure the protected offset is reachable on the NavMesh. The generated points are authored anchors, not automatic geometry analysis; they do not infer cover from arbitrary world meshes. The elevated route and low crossing barriers are not automatically assigned cover points in this pass.


## Autonomous cover pressure, compromise and squad spacing

Cover points expose `SetCoverCompromised(bool)`. Destruction/impact Blueprints should call this when the physical obstacle no longer reliably protects the occupant; the point then becomes ineligible for new claims and emits `OnCoverCompromisedChanged`. Restore the flag only after the obstacle is repaired or replaced.

During combat, each LETHAL member rechecks the threat-to-protected-offset Visibility trace. If the trace is no longer blocked, the cover is considered unsafe and is abandoned. If the active threat closes inside the configurable `CoverPressureDistance` (default 520 Unreal units), the member also abandons the current position and searches for a different cover point; the just-abandoned point is excluded from that search so it cannot immediately reclaim the same exposed position. If no alternate point is available, the member falls back to its role-based combat positioning.

Cover scoring now adds penalties for positions too close to Mike and positions too close to the active threat. Exclusive cover occupancy continues to prevent multiple squad members claiming the same point. These rules encourage distributed support positions while keeping the squad's revive behavior as the higher priority. Tune `MinimumMikeSeparationAtCover` (default 480 units) and `CoverPressureDistance` for each arena scale.

This remains heuristic behavior. Cover compromise must be signaled by authored destruction/impact logic; it is not inferred from arbitrary mesh damage. The pressure trigger uses proximity to the currently selected target, not a full incoming-projectile or suppression simulation. Alternate positions depend on available authored cover and NavMesh reachability.


## Autonomous LETHAL leapfrog cover roles

Cover selection now considers whether another squad member is already settled at a nearby cover point (within the configurable `CoverSupportRadius`, default 2,200 units from the active threat). A settled teammate counts only when physically close to that cover point's protected offset; a teammate merely travelling to cover does not count.

Andre (Breacher) and Nora (Strategist, after joining LETHAL) are the forward-cover roles. Without a settled nearby cover teammate, their candidate scoring discourages overly aggressive positions. Once another member is established in cover, their scoring favors a closer covered lane, while still rejecting compromised, occupied, poorly oriented, unoccluded or excessively close-to-threat positions. Other roles retain a more conservative threat-distance preference, creating a support line while the breacher/strategist moves.

This is autonomous position scoring, not a synchronized squad-wide turn scheduler. It does not yet verify that the settled teammate has a clear firing lane or force a specific teammate to remain as rear guard. The existing Mike-down/revive branch still preempts combat movement. Tune `CoverSupportRadius` and `ForwardAdvanceBias` (default 0.35) against actual arena scale and NavMesh paths.


## Story-purpose fields and consequence handoff

Each `FOWChapterOneMissionStage` requires four narrative fields in addition to BeatId and trigger:
- `ObjectiveText`: concise player-facing instruction, written as an action and target.
- `StoryPurpose`: why the task is necessary at this moment in the story.
- `SuccessConsequence`: the specific change expected in the world, mission state, enemy capability, route or survivor situation.
- `FailureConsequence`: the credible cost at stake, including a recovery route where appropriate.

`StartChapterOne` rejects a stage list with any missing narrative field. This prevents unmotivated placeholder objectives from entering the Chapter 1 progression chain.

### New Blueprint presentation hooks

- `OnMissionStageStartedWithContext(StageIndex, BeatId, ObjectiveText, StoryPurpose, FailureConsequence)`: present the objective and concise reason/stakes. The legacy `OnMissionStageStarted` remains for compatibility.
- `OnMissionStageWorldStateChangeRequested(StageIndex, BeatId, SuccessConsequence)`: called after the configured completion condition succeeds and the campaign beat is accepted. Implement the concrete world response here: open the evacuation route, release survivors, stop a deployment, change enemy pressure, move the convoy, or reveal the next route.

The consequence event is an authoring handoff, not automatic world simulation. Blueprint must implement and validate the actual response. A text-only acknowledgement is not a substitute for a visible world change.

### Chapter 1 consequence examples

| Beat | Story purpose | Success consequence to implement |
|---|---|---|
| CityInvasion | Reach trapped residents before the street becomes untenable | Clear immediate threat and open route to the transit shelter |
| CivilianRescue | The station is the nearby shelter for people cut off by the impact | Identifiable civilians move to extraction and survivor state updates |
| LethalAssembles | Mike needs a functioning fireteam to hold the withdrawal route | Andre, Marcello, Hank and Sofia rally and squad support activates |
| HoldTheLine | Supreme troops are cutting off civilian withdrawal | Evacuation lane remains open and pressure visibly falls |
| ReachMarshall | Team needs a command picture and viable next operation | Marshall receives field status and briefs from credible reports |
| HelicopterFireSupport | Ground threats prevent air support covering evacuation | Threat to aircraft/convoy is removed and helicopter establishes cover |
| ArmoredConvoy | Survivors and wounded need transport out of the district | Convoy reaches destination or damage forces a justified dismount |
| CarrierApproach | Deployment patterns point to carrier as source of local pressure | Team reaches assault position and carrier deployment is observable |
| InvasionCarrierBoss | Carrier sustains troop deployments into district | Deployment capability visibly disrupted, without ending the invasion |
| ChapterAftermath | Team must confirm survivors and report what it can know | Survivor status recorded and limited intelligence motivates Chapter 2 |

Failure consequences are stakes, not arbitrary punishment. If rescue or defense can fail, author a fair recovery/alternate outcome and reflect it in campaign state. Never silently award success when the real condition failed.

## Verification boundary

Source and documentation inspection only. No UnrealBuildTool/UHT compile, Blueprint validation, level authoring or gameplay test has been run. New Blueprint events and required narrative fields still need wiring in the Chapter 1 level.


## First-contact Supreme encounter actor

`AOWChapterOneOpeningEncounter` is the Chapter 1 first-contact implementation built on the existing `AOWEncounterDirector`. The graybox map generator places it at world location `(12400, 0, 110)`, just before the transit/combat transition. Its player-only overlap volume starts the encounter once; it does not auto-start on level load.

The actor resolves the placed `AOWChapterOneCombatArena` and uses its named front spawn markers. The first wave is a three-enemy Supreme infantry push from left, center and right approach lanes, with a short reinforcement telegraph and staggered spawns. The inherited `OnEncounterCompletedNative` delegate can be assigned to the `CityInvasion` stage in `AOWChapterOneMissionFlow`; the mission flow remains the single campaign progression authority. Do not also set a CampaignDirector/CampaignBeatId on this encounter.

The actor uses the native `AOWSupremeInfantry` class by default. This is a gameplay/source prototype, not a finished visual encounter: enemy meshes, materials, animation, attack VFX/audio, squad response tuning, navmesh baking, objective HUD/VO and playtesting remain outstanding. The encounter is only placed when the editor map-generation script runs in UE5.4; no `.umap` is committed yet.


## Auto-starting opening CityInvasion stage

The first-contact encounter no longer owns a second overlap trigger. `AOWChapterOneOpeningEncounter` is now a mission-flow-controlled encounter director: it resolves the placed `AOWChapterOneCombatArena` as its spawn-marker source during `BeginPlay`, then waits for `AOWChapterOneMissionFlow` to call `StartEncounter`. This avoids two independent triggers racing to start the same wave.

`AOWMissionObjectiveTrigger::ConfigureObjective` assigns the one-shot `CityInvasion_Start` objective ID. `AOWChapterOneMissionFlow::ConfigureOpeningCityInvasion` builds the initial `CityInvasion` stage with narrative purpose, success consequence, failure/recovery consequence and a 150 XP reward, and marks the flow for automatic startup. On `BeginPlay`, the flow binds stage delegates, disables inactive triggers, starts Chapter 1 and activates the first objective. The graybox map-generation script now places the campaign director, mission flow, objective trigger and opening encounter and connects them through this configuration function.

The editor generator now appends CivilianRescue, LethalAssembles and HoldTheLine after the opening combat beat. The `.umap` must still be generated in UE5.4 and validated there; this source change is not a playtest result.


The generated graybox now configures the first four Chapter 1 beats: CityInvasion, CivilianRescue, LethalAssembles and HoldTheLine. When the configured stages are exhausted, the mission flow deliberately does **not** announce Chapter 1 completion unless the campaign director confirms the chapter is complete. Later beats still need their own authored stage configuration.


## Civilian rescue stage implementation

`AOWChapterOneCivilian` is a blockout rescue actor with a collision interaction radius. When Mike enters range, its Blueprint presentation hook can show the interaction prompt; pressing E calls the assigned `AOWCivilianRescueObjective`. The map generator creates three civilians and configures the objective to require all three. The mission flow appends `CivilianRescue` after `CityInvasion` and does not complete it until the rescue objective broadcasts completion. Use `OnPlayerCanRescue` and `OnCivilianRescued` on a Blueprint child for prompt, pose, audio and visible rescue feedback. The current blockout actor uses an engine cube mesh, not a human model.

## LETHAL assembly stage implementation

The generated map places four `AOWLethalSquadMember` actors for Andre, Marcello, Hank and Sofia, plus a rally trigger and `AOWLethalAssemblyObjective`. `ConfigureRequiredMembers` assigns the four combat roles in that order and puts each member into an awaiting-assembly hold state so they do not run toward Mike before the story reaches this beat. When the `LethalAssembles` stage activates, the objective releases them to follow Mike. The objective polls their positions and registers each member when they enter its 650-unit rally radius; it completes only after all four required operators have arrived. The mission flow appends this stage after `CivilianRescue`, with a 250 XP reward.

This is a first-pass staging and progression scaffold, not a cinematic squad entrance. The character actors still need production meshes, materials, skeletons, animation Blueprints, arrival dialogue, camera staging and authored presentation. Captain Marshall's command introduction is not included in this rally count and remains a separate scene/mission beat. Navigation must be baked and squad movement tuned in the editor.

## Current verification boundary

The editor script now creates the city invasion, first Supreme encounter, three civilian rescue interactions, four-member LETHAL rally stage, and HoldTheLine defense trigger/objective in sequence. These are source and generator changes only. The script has not been run in Unreal Engine 5.4, the generated `.umap` does not exist in source control, and no compile, editor validation, NavMesh build or gameplay playthrough has been performed.


## Hold the Line defense objective implementation

AOWHoldTheLineObjective is the first gameplay implementation of the evacuation-corridor defense beat. Its default defense duration is 90 seconds and its default contest radius is 1,800 Unreal units from the objective actor. When activated, it accumulates defense time only while no registered hostile actor is inside that radius. A contested perimeter pauses the clock; clearing the perimeter resumes progress rather than erasing time already earned. Progress and the current number of contesting hostiles are exposed to Blueprint every 0.25 seconds, with separate start, progress, and completion presentation events.

The generated graybox map now places a HoldTheLine trigger and objective after the LETHAL assembly stage. The level's enemy-spawn/defeat Blueprints must call RegisterThreat(Actor) when an eligible hostile enters the defense encounter and UnregisterThreat(Actor) when it is defeated or removed. The objective also removes invalid actor references during its checks. It does not spawn enemies, identify hostile classes automatically, build a HUD, or create escalating waves; those remain level/encounter authoring responsibilities. Use a dedicated encounter director or Blueprint wave controller to produce the changing pressure required by the chapter design.

This is a source-level objective and map-generator integration. The generator has not been run in Unreal Engine 5.4, the generated map is not committed, and no compile, editor validation, NavMesh build, or gameplay test has been performed.


## Reach Marshall — briefing sequence handoff

The Chapter 1 flow now supports a ReachMarshall stage through AOWChapterOneBriefingSequence. The objective trigger starts the sequence exactly once, and mission progression waits for the sequence's explicit CompleteBriefing() call. The Blueprint presentation event is the handoff point for the authored Marshall character, LETHAL staging, camera cuts, radio/face-to-face dialogue, subtitles, and any tactical map or briefing graphics. The sequence broadcasts completion only after the presentation Blueprint signals that the briefing has actually finished.

The native actor does not fabricate dialogue, spawn a Marshall character, create cinematic cameras, or claim that a cutscene is already authored. Those are presentation responsibilities for a level/actor Blueprint. The intended story purpose is to let Mike report what happened at the evacuation corridor, let Marshall establish the wider military situation, and give LETHAL its next operational direction without revealing Todd's private GENESIS plans.

The base graybox map generator now spawns the briefing actor and ReachMarshall trigger and calls ConfigureMarshallBriefingStage after ConfigureHoldTheLineStage. A separate Add-ChapterOneMarshallBriefing.py editor utility is also available for a map generated before this update; run it only when the base map lacks these actors. No Unreal Engine 5.4 compile, editor validation, cinematic capture, or playtest has been performed.

## Current Chapter 1 graybox configuration update

The editor map builder now configures all ten campaign beats in order:
1. CityInvasion
2. CivilianRescue
3. LethalAssembles
4. HoldTheLine
5. ReachMarshall
6. HelicopterFireSupport
7. ArmoredConvoy
8. CarrierApproach
9. InvasionCarrierBoss
10. ChapterAftermath

The map builder creates placeholder aerial targets for the helicopter objective, ground/air ambush threats and sequential route markers for the convoy, a separate carrier-approach arena/guard encounter with checkpoints, a carrier boss actor and an aftermath trigger. The objective classes now expose validated setup methods so the map script can bind these references before play begins.

The boss-defeat event advances to the aftermath stage. Entering the aftermath trigger calls `OnChapterOneAftermathTriggered`, allowing a Level Blueprint to play the final regroup/transition sequence before the campaign beat is completed.

This is editor-script source, not a generated level. The script has not been run in Unreal Editor. The placeholder carrier actor has no production carrier mesh; the helicopter/convoy vehicles, player transport, animations, VO, HUD, cinematic assets, navigation bake and playtest remain outstanding.

## Map-builder orchestration test

The CI suite now runs `Tools/Validation/test_chapter_one_map_builder.py` against a mocked Unreal Editor API. It confirms that the script requests `/Game/Maps/ChapterOneGraybox`, creates the required high-level actor set, assigns the carrier guard encounter to its separate arena, and calls the ten mission-stage configuration methods in campaign order. The current test run created 49 mocked actors and passed.

This is not an Unreal Editor execution. The stub cannot validate reflected UFUNCTION names, property editability, component construction, actor overlap, navmesh, level save integrity or gameplay. Run `Tools/Editor/Create-ChapterOneGrayboxMap.py` in the actual UE5.4 Editor after compiling the project, then inspect the saved map and perform the full mission playthrough.
