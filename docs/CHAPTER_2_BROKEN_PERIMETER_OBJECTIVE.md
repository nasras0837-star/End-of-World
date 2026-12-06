# Chapter 2 — Broken Perimeter objective

## Implemented gameplay

- `AOWColossusPerimeterObjective` owns a player-only overlap volume at the defensive line.
- Mike entering the volume attempts to start the assigned `AOWEncounterDirector`.
- Startup is accepted only when the campaign director is on Chapter 2 and the exact current beat is `BrokenPerimeter`.
- The objective subscribes to the encounter's native completion delegate before starting it, so a fast encounter cannot finish before the objective is listening.
- The beat completes only after every configured encounter wave has cleared and the campaign director accepts `BrokenPerimeter`.
- The trigger disables after successful completion. Invalid references, wrong campaign order, an already-active encounter or a rejected encounter start do not advance the campaign.

## Level authoring

Place the objective at the forward edge of the Chapter 2 defensive line. Assign the campaign director and a dedicated encounter director. Configure the encounter with a varied mix of Supreme infantry roles and distinct approach lanes; use authored spawn markers and telegraph presentation. Do not configure the encounter director's own CampaignDirector/CampaignBeatId fields for this objective: this objective is the single authority for completing `BrokenPerimeter`.

The Blueprint should present the defense-line radio call, soldier withdrawal cues, objective HUD and perimeter-secured feedback through the exposed events.

## Validation

Static source checks only. The actor, encounter waves and map placement have not been run in Unreal Engine 5.4. No UHT, UnrealBuildTool, editor validation or gameplay test has been performed.
