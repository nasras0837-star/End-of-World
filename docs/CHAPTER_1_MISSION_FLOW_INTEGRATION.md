# Chapter 1 Mission Flow Integration

## Purpose

`AOWChapterOneMissionFlow` is the single Chapter 1 progression adapter between authored objective triggers, encounter actors, and the ten-chapter `AOWCampaignDirector`. It prevents each trigger and encounter from independently advancing the same campaign beat.

## Level setup

1. Add one `AOWCampaignDirector` actor to the Chapter 1 persistent level.
2. Add one `AOWChapterOneMissionFlow` actor and assign its Campaign Director reference.
3. Populate the flow's `Stages` array in exact campaign order. Each entry needs a BeatId and an `AOWMissionObjectiveTrigger` reference. Use the default Chapter 1 IDs below.
4. Optionally assign an `AOWEncounterDirector` to a stage that should start a combat encounter when its trigger is reached.
5. Do not assign CampaignDirector/CampaignBeatId on the stage's objective trigger or encounter director when they are controlled by this flow. The flow is the sole progression authority.
6. Call `StartChapterOne` from the level's authored start sequence (or a Blueprint begin-play gate after player possession and level readiness).
7. Implement the flow's Blueprint events for HUD objective text, cinematics, VO, squad commands, mission scripting and transition presentation.

## Stage order

| Index | BeatId | Suggested Chapter 1 content |
|---:|---|---|
| 0 | CityInvasion | Initial city attack and first combat |
| 1 | CivilianRescue | Reach and secure civilian rescue zone |
| 2 | LethalAssembles | LETHAL squad assembly and introduction |
| 3 | HoldTheLine | Defend the evacuation corridor |
| 4 | ReachMarshall | Advance to Marshall's command position |
| 5 | HelicopterFireSupport | Helicopter support combat/set piece |
| 6 | ArmoredConvoy | Convoy movement and ambush |
| 7 | CarrierApproach | Advance through the carrier approach |
| 8 | InvasionCarrierBoss | Invasion Carrier boss encounter |
| 9 | ChapterAftermath | Final aftermath and chapter handoff |

Each stage must have its own placed trigger volume. For combat stages, assign a configured Encounter Director. The trigger starts that encounter; the flow advances only when its completion event fires. Non-combat stages advance when the player overlaps the trigger.

## Runtime behavior

- BeginPlay binds stage trigger and encounter completion delegates and disables all stage triggers.
- `StartChapterOne` validates stage references, starts campaign chapter 1, then enables only stage 0.
- Reaching the active trigger raises `OnMissionStageTriggered`. If the stage has an encounter, it starts and the flow waits for the encounter completion delegate. Otherwise the stage completes immediately.
- Completing a stage calls `AOWCampaignDirector::CompleteCurrentBeat` once, emits `OnMissionStageCompleted`, disables the old trigger and enables the next trigger.
- After the final stage, the flow emits `OnChapterOneFlowCompleted`; the campaign director has already emitted ChapterCompleted.
- Objective triggers expose `SetTriggerEnabled` and ignore overlaps while disabled.

## Blueprint responsibilities and limitations

The C++ layer now supplies sequencing and event handoffs, not finished content. Designers still need to place and size trigger volumes, author encounter wave arrays and spawn markers, create objective HUD/waypoints, implement enemy AI presentation, rescue interactions, helicopter/convoy gameplay, boss phases, VO/cinematics, and the level transition.

The current encounter director spawns the configured Supreme infantry class and waits for spawned actors to be destroyed. A dedicated Invasion Carrier boss actor and its mechanics are not implemented by this adapter. A stage without an encounter simply completes on trigger overlap; use a Blueprint interaction or extend the flow before treating complex multi-step objectives as finished.

Do not place both the legacy `AOWChapterOneDirector` and this flow as progression authorities in the same level. Use the shared `AOWCampaignDirector` plus this flow for Chapter 1.

## Save/resume caution

The campaign director stores chapter/beat metadata through the save subsystem, but a fully authored world-state restore (destroyed props, enemy wave state, civilian rescue state, vehicle state, boss phase, level streaming and active objective state) is not implemented. Save restoration must re-enable the matching stage and restore its world state before claiming seamless resume.


## Verification status

The code has received source-level inspection only. It has not been compiled with UnrealBuildTool or Unreal Header Tool, opened in Unreal Editor 5.4, validated in Blueprint, or playtested. No playable build is claimed.
