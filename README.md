# END OF WORLD

An original single-player, third-person science-fiction action shooter built with Unreal Engine 5.4. Windows PC is the first target platform.

## Campaign target

A complete ten-chapter single-player campaign. Chapter 1, **The Day Earth Fell**, is the first playable vertical slice; the remaining chapters are developed on the same reusable campaign framework. See the [Full Campaign Production Plan](docs/FULL_CAMPAIGN_PRODUCTION_PLAN.md) for the complete chapter scope, canon guardrails, shared systems, and release gates.

## Core experience

- Cinematic third-person science-fiction combat.
- Tactical squad firefights, cover, flanking, and coordinated support.
- Weighty melee, dodge, block, and counter mechanics.
- Varied enemy roles, dynamic encounter composition, and multi-phase boss battles.
- Photorealistic contemporary Earth environments transformed by an alien invasion.
- Story-driven single-player campaign.

## First playable milestone

1. Mike Fate movement and camera in a grayboxed ruined city.
2. Aiming, firing, reloading, weapon switching, and melee.
3. Dodge, block, counter, and cover traversal.
4. LETHAL squad follow and combat support.
5. Distinct Supreme infantry roles and fair, varied encounters.
6. Objectives, HUD, health/ammo, checkpoints, and save progress.
7. The Supreme Invasion Carrier multi-phase boss encounter.

## Project status

The repository contains an uncompiled UE5.4 C++ source foundation: player movement/combat, basic Supreme infantry, a mission objective trigger, and a modular city layout generator. No playable chapter or packaged Windows build has been verified. See [DEVELOPMENT_STATUS.md](DEVELOPMENT_STATUS.md), the [Full Campaign Production Plan](docs/FULL_CAMPAIGN_PRODUCTION_PLAN.md), and [Chapter 1 Mission Plan](docs/CHAPTER_1_PLAN.md).

## Canon

The official title is **END OF WORLD**. The game is an original intellectual property. Genre-level inspiration may guide broad gameplay feel, but characters, story, art, code, animations, audio, and presentation must be original. Todd Lightfeld alone knows the Project HUMAN EVOLUTION and secret GENESIS plans; the campaign must preserve the established knowledge boundaries.

## Design documentation

- [Full Campaign Production Plan](docs/FULL_CAMPAIGN_PRODUCTION_PLAN.md)
- [LETHAL Dialogue and Squad Support](docs/LETHAL_DIALOGUE_AND_SQUAD_SUPPORT.md)
- [Game Design Document](docs/GAME_DESIGN_DOCUMENT.md)
- [Story and 10-Chapter Campaign](docs/STORY_AND_CAMPAIGN.md)
- [Characters and Factions](docs/CHARACTERS_AND_FACTIONS.md)
- [Official Poster Character Model Reference](docs/POSTER_CHARACTER_MODEL_REFERENCE.md)
- [Gameplay and Combat Systems](docs/GAMEPLAY_AND_COMBAT.md)
- [Encounters and Boss Design](docs/ENCOUNTERS_AND_BOSSES.md)
- [Production Roadmap](docs/PRODUCTION_ROADMAP.md)
- [Chapter 1 Mission Plan](docs/CHAPTER_1_PLAN.md)
- [Core Canon Reference](docs/CANON.md)
- [Combat Variety and Encounter Director](docs/COMBAT_VARIETY_AND_ENCOUNTER_DIRECTOR.md)
- [Photorealistic Environment Art Direction](docs/PHOTOREALISTIC_ENVIRONMENT_ART_DIRECTION.md)
- [Development Status](DEVELOPMENT_STATUS.md)

## Unreal Engine project

The initial UE5.4 C++ foundation is on the `development/chapter-1-foundation` branch. See [Source/EndOfWorld/README.md](Source/EndOfWorld/README.md) for controls and build notes. The source is not yet compiled or editor-tested. The next gate is a local Unreal Engine 5.4 compile/editor-launch baseline and a graybox Chapter 1 test level.
