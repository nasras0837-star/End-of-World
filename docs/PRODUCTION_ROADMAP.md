# END OF WORLD — Production Roadmap

## Platform and mode
- First target: Windows PC.
- Initial mode: single-player campaign.
- Engine: Unreal Engine 5.
- First milestone: complete playable Chapter 1, The Day Earth Fell.

## Milestone 0 — Foundation
1. Keep the repository as the authoritative project record.
2. Import the existing UE5 C++ starter scaffold.
3. Confirm the Unreal Engine version and required plugins.
4. Open the project in Unreal Editor.
5. Compile Development Editor target.
6. Fix compile and startup errors.
7. Establish source control rules for binary assets and Git LFS if needed.
8. Record exact build and launch instructions.
9. Create a minimal graybox test map and verify player spawn/input.

**Exit criteria:** project opens and compiles in the agreed UE version; a test map launches and the player can move and look around.

## Milestone 1 — Chapter 1 graybox vertical slice
- Graybox ruined-city environment and encounter spaces.
- Implement and test Mike's movement and camera.
- Implement aim, fire, reload, weapon switching, and melee.
- Implement dodge, block, and counter.
- Implement a reliable cover traversal and firing system.
- Add Supreme infantry archetypes and combat behaviors.
- Add LETHAL squad follow and combat support AI.
- Add objectives, HUD, health/ammo, checkpoints, and save progress.
- Build the Supreme Invasion Carrier multi-phase boss.

**Exit criteria:** a continuous graybox version of Chapter 1 can be completed from opening mission to chapter finale.

## Milestone 2 — Combat polish
- Animation state machine and locomotion transitions.
- Weapon animation, recoil, reload, and impact response.
- Melee combos, stagger, finishers, and enemy reactions.
- Dodge timing, defensive windows, block, and counter tuning.
- Damage types and weak-point behavior.
- VFX, sound, camera feedback, and hit confirmation.
- Input remapping and accessibility options.

**Exit criteria:** combat is consistent, responsive, readable, and validated by playtesting.

## Milestone 3 — Encounter framework
- Reusable multi-phase boss framework.
- Boss phase transitions and telegraphs.
- Arena hazards and scripted destruction.
- Squad-assisted mechanics.
- Encounter pacing and active-playtime validation.
- Save/checkpoint recovery around boss encounters.

**Exit criteria:** the carrier encounter works end-to-end and can be completed repeatedly without progression blockers.

## Milestone 4 — Narrative and campaign integration
- Opening and closing cinematics.
- Dialogue system and subtitles.
- Captain Marshall briefing flow.
- LETHAL squad banter and combat callouts.
- Mission objective sequencing.
- Nora capture and recurring conversation system in Chapter 6.
- Battlefield dialogue scenes for Brood, Artemis, Hel, and Cruel.
- Final Oblivion sequence and Nora's revelation.

**Exit criteria:** all narrative sequences preserve established canon and character knowledge boundaries.

## Milestone 5 — Production readiness
- Full chapter playthrough and regression testing.
- Windows packaging and clean-machine launch test.
- Performance profiling on declared baseline hardware.
- Graphics scalability and settings.
- Crash and progression-blocker fixes.
- Audio mix, subtitles, input/accessibility review.
- Build/version labeling and release checklist.

**Exit criteria:** verified Windows package can be played from start to finish through Chapter 1 without developer intervention.

## Performance goals

Target stable 60 FPS on supported baseline PC hardware. Higher refresh rates (90/120 FPS) may be supported on capable systems. These are goals, not guarantees. Profile actual builds. Use scalable rendering, LOD/HLOD, asset streaming, AI and effect budgets, and dynamic resolution/upscaling where appropriate. Evaluate Nanite, Lumen, and Virtual Shadow Maps based on platform support and measured performance.

## Production rules

- Separate concept, implementation, integration, and verification status.
- Do not mark work complete based only on documentation or placeholder assets.
- Keep all secrets and character knowledge boundaries consistent with the canon.
- Build original IP assets; do not copy protected characters, designs, animations, music, or code.
- Prefer small, reviewable commits and test each milestone.
- Preserve the private repository and do not add secrets, credentials, or private keys.
