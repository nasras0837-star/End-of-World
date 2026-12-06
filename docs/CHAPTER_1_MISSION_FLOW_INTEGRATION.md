# Chapter 1 Mission Flow Integration

## Purpose

`AOWChapterOneMissionFlow` is the single Chapter 1 progression adapter between authored objective triggers, encounter actors, and the ten-chapter `AOWCampaignDirector`. It prevents each trigger and encounter from independently advancing the same campaign beat.

## Level setup

1. Add one `AOWCampaignDirector` actor to the Chapter 1 persistent level.
2. Add one `AOWChapterOneMissionFlow` actor and assign its Campaign Director reference.
3. Populate the flow's `Stages` array in exact campaign order. Each entry needs a BeatId and an `AOWMissionObjectiveTrigger` reference. Use the default Chapter 1 IDs below.
4. Optionally assign an `AOWEncounterDirector` for infantry waves, or an `AOWInvasionCarrierBoss` for the Carrier boss stage. Do not assign both to the same stage.
5. Do not assign CampaignDirector/CampaignBeatId on the stage's objective trigger or encounter director when they are controlled by this flow. The flow is the sole progression authority.
6. Call `StartChapterOne` from the level's authored start sequence (or a Blueprint begin-play gate after player possession and level readiness).
7. Implement the flow's Blueprint events for HUD objective text, cinematics, VO, squad commands, mission scripting and transition presentation.

## Stage order

| Index | BeatId | Suggested Chapter 1 content | Completion mode |
|---:|---|---|---|
| 0 | CityInvasion | Initial city attack and first combat | Encounter completion |
| 1 | CivilianRescue | Reach and secure civilian rescue zone | Explicit: rescue success condition |
| 2 | LethalAssembles | LETHAL squad assembly and introduction | Explicit: squad assembled |
| 3 | HoldTheLine | Defend the evacuation corridor | Explicit: defense condition |
| 4 | ReachMarshall | Advance to Marshall's command position | Trigger overlap |
| 5 | HelicopterFireSupport | Helicopter support combat/set piece | Explicit: sequence complete |
| 6 | ArmoredConvoy | Convoy movement and ambush | Explicit: convoy sequence complete |
| 7 | CarrierApproach | Advance through the carrier approach | Trigger overlap |
| 8 | InvasionCarrierBoss | Invasion Carrier boss encounter | Encounter completion |
| 9 | ChapterAftermath | Final aftermath and chapter handoff | Explicit: aftermath complete |

Each stage must have its own placed trigger volume. For infantry combat stages, assign a configured Encounter Director. The trigger starts that encounter; the flow advances only when its completion event fires. For `InvasionCarrierBoss`, assign the placed `AOWInvasionCarrierBoss` reference; the trigger starts its attack loop and the flow waits for the boss-defeated event. Set `bCompleteOnTrigger` false for stages whose gameplay condition must be met after entering the zone. For those stages, the level Blueprint calls `CompleteCurrentStage` only after the rescue, assembly, defense, vehicle sequence, or cinematic condition actually succeeds. Keep it true only for simple reach-this-location beats.

## Runtime behavior

- BeginPlay binds stage trigger and encounter completion delegates and disables all stage triggers.
- `StartChapterOne` validates stage references, starts campaign chapter 1, then enables only stage 0.
- Reaching the active trigger raises `OnMissionStageTriggered`. If the stage has an encounter, it starts and the flow waits for the encounter completion delegate.
- If a carrier boss is assigned, the flow starts the boss encounter and waits for its native defeated event.
- If no encounter or boss is assigned and `bCompleteOnTrigger` is true, the stage completes on overlap.
- If no encounter is assigned and `bCompleteOnTrigger` is false, the flow remains on that stage. Blueprint gameplay calls `CompleteCurrentStage` after its success condition. The flow rejects completion before the trigger has been reached.
- Completing a stage calls `AOWCampaignDirector::CompleteCurrentBeat` once, emits `OnMissionStageCompleted`, disables the old trigger and enables the next trigger.
- After the final stage, the flow emits `OnChapterOneFlowCompleted`; the campaign director has already emitted ChapterCompleted.
- Objective triggers expose `SetTriggerEnabled` and ignore overlaps while disabled.

## Blueprint responsibilities and limitations

The C++ layer now supplies sequencing and event handoffs, not finished content. Designers still need to place and size trigger volumes, author encounter wave arrays and spawn markers, create objective HUD/waypoints, implement enemy AI presentation, rescue interactions, helicopter/convoy gameplay, boss phases, VO/cinematics, and the level transition.

The encounter director spawns configured Supreme infantry and waits for spawned actors to be destroyed. The existing `AOWInvasionCarrierBoss` now exposes explicit activation and a native defeat event, and the flow can use that event to complete the Carrier boss beat. The boss still needs its Blueprint presentation, collision/damageable target components, attack VFX/audio, reinforcement spawning, weak-point visuals, arena setup and tuning. Its `ReinforcementDrop` choice currently only raises a Blueprint event; actual reinforcement spawning must be authored. A stage without an encounter completes on trigger overlap only when `bCompleteOnTrigger` is true. For rescue/defense/assembly/vehicle/cinematic objectives, set it false and have Blueprint call `CompleteCurrentStage` only after success. This provides a progression gate; it does not implement the rescue, defense, squad assembly, vehicle or cinematic gameplay itself.

Do not place both the legacy `AOWChapterOneDirector` and this flow as progression authorities in the same level. Use the shared `AOWCampaignDirector` plus this flow for Chapter 1.

## Save/resume caution

The campaign director stores chapter/beat metadata through the save subsystem, but a fully authored world-state restore (destroyed props, enemy wave state, civilian rescue state, vehicle state, boss phase, level streaming and active objective state) is not implemented. Save restoration must re-enable the matching stage and restore its world state before claiming seamless resume.


## Verification status

The code has received source-level inspection only. It has not been compiled with UnrealBuildTool or Unreal Header Tool, opened in Unreal Editor 5.4, validated in Blueprint, or playtested. No playable build is claimed.
