# END OF WORLD — Ten-Chapter Campaign Content Index

The campaign is designed as one connected 15–20 hour single-player story, with a target first-playthrough length of approximately 17h40m. Chapter 1 is the first playable production priority; the remaining chapters are now defined at mission-design level and will be produced in sequence after the Chapter 1 vertical slice is proven.

## Ten-chapter backend authoring

- [Ten-Chapter Backend Authoring Matrix](TEN_CHAPTER_BACKEND_AUTHORING_MATRIX.md) — canonical beat-by-beat backend acceptance requirements for all ten chapters, including squad/story continuity and progression ownership.

## Chapter design documents

1. [Chapter 1 — The Day Earth Fell](CHAPTER_1_PLAN.md)
2. [Chapter 2 — The Colossus](CHAPTER_2_THE_COLOSSUS.md)
   - [Chapter 2 Colossus gameplay implementation foundation](CHAPTER_2_COLOSSUS_GAMEPLAY_IMPLEMENTATION.md)
   - [Chapter 2 Broken Perimeter objective](CHAPTER_2_BROKEN_PERIMETER_OBJECTIVE.md)
   - [Chapter 2 Evacuation Route objective](CHAPTER_2_EVACUATION_ROUTE_OBJECTIVE.md)
   - [Chapter 2 First Sight objective](CHAPTER_2_FIRST_SIGHT_OBJECTIVE.md)
   - [Chapter 2 Study the Beast objective](CHAPTER_2_STUDY_THE_BEAST_OBJECTIVE.md)
   - [Chapter 2 Colossus support-network objective](CHAPTER_2_COLOSSUS_SUPPORT_OBJECTIVE.md)
   - [Chapter 2 Colossus defeat and artifact recovery integration](CHAPTER_2_COLOSSUS_COMPLETION_INTEGRATION.md)
3. [Chapter 3 — War Machine](CHAPTER_3_WAR_MACHINE.md)
   - [Chapter 3 War Machine boss progression integration](CHAPTER_3_WAR_MACHINE_PROGRESS_INTEGRATION.md)
4. [Chapter 4 — The Dreadnought](CHAPTER_4_THE_DREADNOUGHT.md)
   - [Chapter 4 deployment-grid objective](CHAPTER_4_DREADNOUGHT_GRID_OBJECTIVE.md)
5. [Chapter 5 — The Abomination](CHAPTER_5_THE_ABOMINATION.md)
   - [Chapter 5 adaptive combat backend](CHAPTER_5_ABOMINATION_ADAPTATION_BACKEND.md)
6. [Chapter 6 — The Queen](CHAPTER_6_THE_QUEEN.md)
   - [Chapter 6 Nora alliance progression backend](CHAPTER_6_NORA_ALLIANCE_BACKEND.md)
7. [Chapter 7 — The Brute](CHAPTER_7_THE_BRUTE.md)
   - [Chapter 7 Brood defeat and Sofia rescue backend](CHAPTER_7_SOFIA_RESCUE_BACKEND.md)
8. [Chapter 8 — The Warrior](CHAPTER_8_THE_WARRIOR.md)
   - [Chapter 8 Artemis relay network objective](CHAPTER_8_ARTEMIS_RELAY_OBJECTIVE.md)
9. [Chapter 9 — The Torturer and The Executioner](CHAPTER_9_THE_TORTURER_AND_THE_EXECUTIONER.md)
   - [Chapter 9 Hel/Cruel dual-operation backend](CHAPTER_9_CHAOS_DUAL_OPERATION_BACKEND.md)
10. [Chapter 10 — Oblivion](CHAPTER_10_OBLIVION.md)
   - [Chapter 10 Oblivion phase and ending progression](CHAPTER_10_OBLIVION_PROGRESS_BACKEND.md)

## Shared campaign backend

- [Reusable Campaign Beat Objective backend](CAMPAIGN_BEAT_OBJECTIVE_BACKEND.md) — strict-order objective node for encounter completion, target destruction and unique authored action requirements across Chapters 1–10.

## Chapter 1 production sheets

- [Chapter 1 Urban Invasion Graybox and Encounter Production Sheet](CHAPTER_1_URBAN_INVASION_GRAYBOX_AND_ENCOUNTER_SHEET.md) — connected zone layout, landmark anchors, graybox dimensions, ten encounter compositions, aerial enemy pacing, carrier staging, authoring checklist and acceptance tests.

## Campaign continuity checkpoints

- Chapter 3: Brood ambushes LETHAL and kidnaps Sofia. Sofia is absent from active squad gameplay until Chapter 7.
- Chapter 6: Nora is the only CHAOS commander captured. She later joins LETHAL voluntarily.
- Chapter 7: Brood is defeated but not captured. Sofia is freed immediately after his defeat.
- Chapters 8–9: Artemis, Hel and Cruel are defeated but not captured. Hel and Cruel have separate boss operations.
- Chapter 10: Oblivion is defeated but escapes. He is one of many Supreme rulers; the First One is revealed as the true ruler above them.
- Todd Lightfield alone knows Project HUMAN EVOLUTION and his secret GENESIS plans. Mike, Marshall, all LETHAL members and Nora remain unaware through the campaign and ending.
- GENESIS's betrayal and superhuman android are not revealed until after Part 3.
- Mike and every LETHAL member have unlimited ammunition. Combat challenge never depends on ammo scarcity.

## Chapter production gates

Every chapter must pass these gates before it can be called playable:
1. Mission flow and objective graph implemented.
2. Environment blockout, navigation and traversal validated.
3. Unique encounter compositions and boss mechanics implemented.
4. Squad behavior, dialogue triggers and character continuity verified.
5. Cinematics, music, sound, subtitles and accessibility integrated.
6. Checkpoints, saves, chapter transitions and failure recovery tested.
7. Unreal Engine 5.4 compile, editor validation, automated tests and hands-on playthrough.
8. Packaged Windows build tested and performance profiled.

A written chapter design is not a playable chapter. Do not mark content complete until the implementation and tests are recorded.

## Campaign-wide visual and enemy differentiation

See [Campaign Environment and Enemy Identity Bible](CAMPAIGN_ENVIRONMENT_AND_ENEMY_IDENTITY_BIBLE.md) for the ten-chapter environment/enemy matrix, distinct chapter combat identities, enemy reuse rules, anti-repetition approval gate and per-chapter art-production requirements. Each chapter design document also carries its own identity lock.

## Story-driven objective design

- [Story-Driven Objective Design Bible](STORY_DRIVEN_OBJECTIVE_DESIGN_BIBLE.md) — campaign-wide five-question approval test, causal objective chains for all ten chapters, optional objective consequences, reusable objective data contract and anti-padding/canon gates. Every objective needs a story reason and visible gameplay/world-state payoff.

## Player progression

- [Mike Fate — Class, Level and Skill Progression](MIKE_CLASS_AND_SKILL_PROGRESSION.md) — four combat specializations, XP/level curve, unlockable attacks/passives, skill slots, Chapter 1 objective rewards and checkpoint persistence.
- [Mike's Upgrade Menu and Safehouse Class Station](MIKE_UPGRADE_MENU_AND_SAFEHOUSE_STATION.md) — runtime class/skill UI, XP display, loadout slots, Tab/Escape controls and safehouse class-selection trigger.
