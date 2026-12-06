# END OF WORLD — Gore and Blood Presentation Standard

## Canonical blood colors

Blood color is faction/biology-specific and must remain consistent in gameplay, cinematics, character damage, decals, particles, and environmental storytelling.

- **Supreme enemies: green blood.** Every biologically Supreme enemy—including infantry roles, elites, and CHAOS commanders—bleeds green. Use a rich, dark green base with restrained variation under lighting; do not make it neon or glowing by default.
- **Mike Fate and LETHAL: red blood.** Human blood is deep natural red. This applies to Mike and every LETHAL member. Human civilians and other human characters also use red blood for biological consistency.
- Do not recolor blood based on armor, team allegiance, damage type, or scene lighting. Emissive energy effects are separate from blood.

## Combat presentation goals

END OF WORLD should communicate the impact and danger of combat through responsive, grounded, cinematic blood and damage effects. Gore should support the tone and readability of the story rather than obscure aiming, enemy telegraphs, or player control.

Presentation layers may include:
- Brief directional blood particle bursts on confirmed damaging hits.
- Green or red impact decals on nearby surfaces, characters, and appropriate props.
- Short-lived ground splashes and restrained trails where a wounded character moves.
- Bloodied damage states on character materials, with placement driven by hit location and damage direction.
- Stronger but brief effects for heavy impacts, melee finishers, and lethal defeats.
- Contextual environmental marks after major battles, with cleanup/fade behavior to preserve performance and visual clarity.
- Distinct armor damage, sparks, energy discharge, smoke, and debris; these must not be confused with biological blood.

## Damage and gore rules

1. Blood only appears when a biologically vulnerable character is actually injured; blocked shots, shield-only hits, armor sparks, and missed attacks must not produce blood.
2. Supreme blood is green; human blood is red. This remains true for Mike, all LETHAL members, human civilians, and human allies.
3. Hit location and direction should influence the effect. Avoid identical centered bursts on every hit.
4. Gore intensity should be restrained for ordinary hits and increase selectively for severe damage, finishers, and major story beats.
5. Dismemberment or other extreme gore is not a default consequence of ordinary gunfire. Use only where specifically authored, anatomically plausible for the character, and consistent with the game's content rating.
6. Brood's unarmed attacks and other melee impacts should use the same species-color rules. His attacks do not create green blood unless a Supreme target is actually injured.
7. Do not show blood from robots, machines, vehicles, or non-biological armor. Mechanical damage uses sparks, fluids only if explicitly designed, smoke, and debris.
8. Blood must never conceal incoming attack indicators, objectives, subtitles, interaction prompts, or the aiming reticle.
9. Multiplayer is not in scope for the current single-player campaign; effects should be deterministic enough for reliable authored sequences and save/retry behavior.

## Accessibility and player options

Provide a gore/blood presentation setting with clear choices:
- **Full:** intended cinematic blood and gore presentation.
- **Reduced:** lower particle counts, smaller/fewer decals, shorter persistence, and no optional extreme-gore finishers.
- **Off:** suppress blood and gore visuals while preserving hit reactions, damage feedback, armor damage, sparks, and gameplay functionality.

The setting must not change damage, enemy health, difficulty, rewards, story outcomes, or combat timing. Subtitles and critical combat cues remain fully readable at every setting. Where platform or rating requirements demand it, the game should default to the appropriate reduced setting and expose the choice clearly.

## Unreal Engine production requirements

- Build reusable Niagara systems for Supreme green blood and human red blood, with shared timing/quality controls but separate color/material parameters.
- Use pooled decals with bounded count, lifetime, fade, and distance culling. Avoid unbounded persistent decals.
- Add per-character biological blood-type data rather than deriving color from team affiliation or mesh material.
- Route hit events through one presentation component so weapon traces, melee, explosions, finishers, and scripted damage use consistent rules.
- Support material damage masks or layered materials for localized blood staining; validate skin, cloth, armor, and pale-white Supreme skin separately.
- Keep blood decals from changing collision, navigation, damage, or save state.
- Profile particle overdraw, decal count, transparency sorting, and worst-case combat scenes on target Windows hardware.
- Validate green blood against pale-white Supreme skin and dark/red armor under daylight, smoke, night, and emergency lighting. Validate human red blood under the same conditions.

## Acceptance tests

- A Supreme rifleman, heavy, flanker, specialist, Nora, Brood, Artemis, Hel, Cruel, and Oblivion all produce green blood when injured.
- Mike and each LETHAL teammate produce red blood when injured.
- Human civilians produce red blood when injured.
- Armor-only hits and misses produce no biological blood.
- Robots and mechanical targets produce no biological blood.
- Reduced and Off settings work in gameplay and cinematics without altering combat logic.
- Blood effects do not obscure combat cues, cause significant frame-time spikes, or persist indefinitely.
- The color remains identifiable under all Chapter 1 lighting and weather conditions.

## Current status

This document establishes the canon and production requirements. It does not claim that blood particle systems, decals, localized damage materials, dismemberment, gore settings, or Unreal Engine presentation assets have been implemented. Those require implementation, content-rating review, and in-engine validation.
