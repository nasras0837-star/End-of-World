# Chapter 1 Mission Flow Integration

## Purpose

`AOWChapterOneMissionFlow` is the single Chapter 1 progression adapter between authored objective triggers, encounter actors, and the ten-chapter `AOWCampaignDirector`. It prevents each trigger and encounter from independently advancing the same campaign beat.

## Level setup

1. Add one `AOWCampaignDirector` actor to the Chapter 1 persistent level.
2. Add one `AOWChapterOneMissionFlow` actor and assign its Campaign Director reference.
3. Populate the flow's `Stages` array in exact campaign order. Each entry needs a BeatId and an `AOWMissionObjectiveTrigger` reference. Use the default Chapter 1 IDs below.
4. Optionally assign an `AOWEncounterDirector` for infantry waves, an `AOWInvasionCarrierBoss` for the Carrier boss stage, or an `AOWCivilianRescueObjective` for the civilian rescue stage, or an `AOWLethalAssemblyObjective` for the LETHAL rally stage. Assign only one special handler per stage.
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

Each stage must have its own placed trigger volume. For infantry combat stages, assign a configured Encounter Director. The trigger starts that encounter; the flow advances only when its completion event fires. For `CivilianRescue`, assign an `AOWCivilianRescueObjective` with the placed civilian actors and required rescue count; the flow waits for its completion event. For `LethalAssembles`, assign an `AOWLethalAssemblyObjective` with the required squad member actors and rally radius; have each member's Blueprint register at the rally point once it reaches the location. For `InvasionCarrierBoss`, assign the placed `AOWInvasionCarrierBoss` reference; the trigger starts its attack loop and the flow waits for the boss-defeated event. Set `bCompleteOnTrigger` false for stages whose gameplay condition must be met after entering the zone. For those stages, the level Blueprint calls `CompleteCurrentStage` only after the rescue, assembly, defense, vehicle sequence, or cinematic condition actually succeeds. Keep it true only for simple reach-this-location beats.

## Runtime behavior

- BeginPlay binds stage trigger and encounter completion delegates and disables all stage triggers.
- `StartChapterOne` validates stage references, starts campaign chapter 1, then enables only stage 0.
- Reaching the active trigger raises `OnMissionStageTriggered`. If the stage has an encounter, it starts and the flow waits for the encounter completion delegate.
- If a squad assembly objective is assigned, the flow starts it and waits until the required LETHAL members register inside the rally radius.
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



## LETHAL encounter tactical orders

`AOWLethalSquadMember::SetTacticalOrder` provides a direct Blueprint-callable response to the encounter director's `OnEncounterSquadOpportunity` event. The level's encounter Blueprint should translate the opportunity into orders for selected squad members:

- `Suppress`: assign a valid Supreme infantry target; the member fires a faster, lower-damage stream to maintain pressure.
- `Flank`: assign a valid infantry target; the member navigates to a lateral offset before engaging.
- `Breach`: assign a valid infantry target; the member closes to short range before firing.
- `PrecisionMark`: assign a valid infantry target; the member prioritizes it with slower, higher-damage shots.
- `Rescue`: assign the civilian/interaction actor; the member approaches and raises `OnSquadTacticalInteractionReached` once inside interaction range. Blueprint owns the actual rescue interaction/animation and should validate the objective before completing it.
- `Defend`: supply a world-space defense position; the member moves there and engages valid infantry inside weapon range.
- `None`: clear the temporary tactical order and return to the normal follow/engage behavior.

Use `ClearTacticalOrder` after the authored opportunity ends. Mike's downed/revive behavior takes priority over these temporary orders. Tactical target orders currently accept standard `AOWSupremeInfantry` enemies only; the Rescue order accepts an authored actor reference but does not itself rescue, escort, or change civilian state. Squad animation, cover selection, suppression accuracy effects on enemies, and line-of-sight-aware target prioritization remain separate production work.



## Encounter spawn pacing and failure handling

The encounter director now staggers each wave's enemy arrivals using the configurable `SpawnInterval` (default 0.65 seconds) rather than spawning every member of a wave in one frame. The existing `MaxAliveEnemies` cap remains enforced; when the cap is reached, the next spawn waits and retries while the completion poll continues tracking living enemies. Spawn markers are validated before the encounter starts, so a named marker requires a valid `SpawnMarkerSource` and a matching marker name.

If an actor spawn fails or a marker cannot be resolved at runtime, the encounter stops instead of silently treating the missing enemy as defeated. Blueprint receives `OnEncounterSpawnFailed(WaveId, SpawnIndex)` and `OnEncounterAborted(WaveId, SpawnIndex)` for diagnostics and recovery UI. `ResetEncounter` clears wave, polling, and staggered-spawn timers and destroys any surviving encounter enemies. Tune SpawnInterval and the reinforcement telegraph lead time together so arrival cues precede each wave without making combat feel artificially paused.
