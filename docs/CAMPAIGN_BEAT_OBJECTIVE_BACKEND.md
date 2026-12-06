# Reusable Campaign Beat Objective — Backend Integration

## Purpose

`AOWCampaignBeatObjective` is a reusable progression node for Chapters 3–10 and for any Chapter 1/2 beat that is better completed by authored level interactions than by a dedicated C++ objective actor. It does not replace bespoke objectives where unique mechanics already exist.

## Requirements it can combine

- **Player start volume:** Mike enters a designer-placed box volume to begin the objective.
- **Encounter completion:** optionally starts an assigned `AOWEncounterDirector` and waits for its completion event.
- **Target destruction:** optionally waits for every unique assigned actor to be destroyed.
- **Authored action IDs:** optionally waits for each unique required action to be registered by Blueprint/C++ interaction logic using `RegisterObjectiveAction`.

All configured requirements are conjunctive. Duplicate or invalid target/action assignments reject startup. The objective only starts when the campaign director is on the exact configured chapter and beat, and it only advances that exact beat. The campaign director remains the single progression authority.

## Authoring pattern

1. Place one actor per beat in the chapter map (or create a Blueprint child).
2. Assign the shared campaign director, exact chapter number and exact beat ID from `OWCampaignDirector`.
3. Configure the player start volume.
4. Assign an encounter, target actors and/or action IDs as needed.
5. Bind presentation events for objective text, audio, markers, squad dialogue and world feedback.
6. From an authored interaction, call `RegisterObjectiveAction` with one of the configured IDs.
7. If no requirements are configured, player entry completes the beat. Avoid this for objectives that need actual gameplay; use action IDs or encounter/target requirements.

## Important boundaries

- This is a backend progression primitive, not a finished objective UI, interaction system, level, cinematic or encounter design.
- Target destruction is based on actor destruction. Use a dedicated gameplay event for targets that can be disabled without being destroyed.
- The assigned encounter should not independently complete the same campaign beat. Leave its own CampaignDirector/CampaignBeatId unassigned; this objective owns progression.
- Required target actors should remain alive until this objective starts. The current implementation does not infer targets already removed from the world before activation.
- A dedicated objective remains preferable for mechanics such as the Colossus telegraph study, route selection, timed boss weak points, rescue logic, and chapter-specific boss state machines.

## Validation status

Static source review only. No Unreal Engine 5.4 compile/UHT, editor placement, automation test, map validation or gameplay test has been run.
