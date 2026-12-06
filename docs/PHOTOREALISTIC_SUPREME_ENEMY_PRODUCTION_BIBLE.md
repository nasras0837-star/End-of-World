# END OF WORLD — Photorealistic Supreme Enemy Character Production Bible

## Objective

Every enemy must look like a believable living being photographed on a real film set. The Supremes are an ancient humanoid civilization, not monsters. Their threat comes from extraordinary physical capability, intelligence, composure, advanced technology and disciplined violence—not exaggerated anatomy or cartoon styling.

The target is grounded live-action photorealism in gameplay, close-ups and cinematics. No anime, cartoon, comic-book, cel-shaded, toy-like or exaggerated animated appearance.

## 1. Shared Supreme biology and anatomy

- Human-readable humanoid anatomy and believable skeletal landmarks.
- Individualized faces, skull shapes, noses, lips, ears, jawlines, cheekbones and brow structure.
- Natural eye proportions and realistic wetness/corneal reflections; glowing red eyes are restrained and physically integrated, not oversized neon lamps.
- Skin with pores, fine lines, subtle asymmetry, varied roughness, subsurface scattering, micro blemishes and age-appropriate detail.
- Realistic hands, fingers, nails, tendons, knuckles and contact deformation.
- Believable neck, shoulder, clavicle, rib cage, pelvis, knees, elbows and feet.
- Distinct physiques based on character identity; avoid identical body meshes with only different armor colors.
- Supremes may be stronger and more durable than humans, but keep anatomy plausible within the established humanoid biology.
- Avoid monster mouths, random spikes on skin, oversized jaws, unnecessary horns, and grotesque mutation.

## 2. Armor and equipment

Supreme armor is advanced, ancient and purpose-built. It should feel manufactured from engineered materials rather than assembled from generic scrap.

- Layer armor around believable anatomy and joint articulation.
- Use realistic thickness, edge transitions, fasteners, seals, layered plates, flexible under-suit and contact wear.
- Use physically plausible metallic, ceramic, composite and fabric/rubber-like material response.
- Add micro-scratches, edge wear, dust, soot, impact scoring and heat discoloration only where justified.
- Red emissive elements should be restrained, embedded and motivated by a function.
- Keep silhouette, material language and equipment consistent within a faction while differentiating ranks and roles.
- Weapons must have believable grips, trigger placement, recoil/energy response, muzzle/beam effects and handling weight.
- No excessive glowing lines, floating plates without support, decorative clutter or oversized shoulder armor that breaks human proportions.

## 3. Enemy classes

### Supreme Infantry
- Several distinct face/body presets, not one duplicated soldier.
- Consistent faction armor language with role-based variations.
- Rifleman, heavy, flanker and specialist silhouettes must read clearly at gameplay distance.
- Natural weapon-ready posture, recoil control, tactical movement and team spacing.
- Damage and armor failure localized to the struck region.

### Heavy infantry
- Larger, heavier protective plates and support structures that plausibly distribute load.
- Weight visible in acceleration, stopping, turning and footfall.
- Weapon handling and recoil should reflect mass and training.
- No comically oversized body proportions.

### Ranged specialists
- Leaner or more technical silhouettes with precision equipment and sensor details.
- Deliberate aiming posture, stable sight picture and disciplined movement.
- Avoid glowing weak points unless they have a gameplay purpose and are clearly communicated.

## 4. CHAOS commander identities — preserve canon

### Nora — THE QUEEN
Athletic, muscular humanoid woman with very pale skin, dark blue hair and glowing red eyes. Dark armor with controlled red accents. Her design is regal, precise and intimidating without a crown-like cartoon silhouette. Her face must communicate intelligence, control and emotional depth. Preserve her established appearance and later alliance story.

### Brood — THE BRUTE
Very large, powerful humanoid male with short silver hair, pale skin and red eyes. Black/red heavy armor. No weapons: his combat identity is fists, grabs, charges and ground smashes. Show believable muscle, weight, joint mechanics and momentum. His size must remain physically credible.

### Artemis — THE WARRIOR
Medium-sized, muscular humanoid male with silver hair (not bald), pale skin and red eyes. Black/red armor. A mobile, technically skilled fighter with advanced alien weapons. Keep his silhouette distinct from Brood and other commanders.

### Hel — THE TORTURER
Pale humanoid male with glowing red eyes and dark gunmetal armor/red accents. Metallic pins are only on the top of his head. Preserve this exact placement; do not turn them into horns or full-head spikes. His appearance should feel clinical, composed and unsettling.

### Cruel — THE EXECUTIONER
Humanoid male with long green hair, pale skin and red eyes, wearing dark/red armor. Preserve the long green hair as a clear silhouette feature. His design communicates speed, menace and precision rather than brute mass.

### Oblivion
Towering humanoid ruler wearing obsidian/matte-black armor and a dark gunmetal/silver faceplate, with glowing red eyes and sharp metallic shoulder spikes. No cloak, cape, hood or trailing fabric. His size is approximately 130% of the standard humanoid reference, while preserving believable anatomy and movement. His armor should feel ceremonial and functional, with extraordinary craft and restrained surface detail.

## 5. Photorealistic material and texture pipeline

Each production character requires:
- High-resolution sculpt and clean production topology.
- Animation-friendly deformation topology and correct edge flow around shoulders, elbows, hips, knees, mouth and eyes.
- UVs with consistent texel density.
- PBR base color, roughness, normal and metallic maps; additional masks as needed.
- Skin-specific shader with controlled subsurface scattering and pore-scale detail.
- Groom-quality hair or carefully authored hair cards with realistic strand breakup.
- Separate armor, undersuit, fabric, rubber, glass and emissive material definitions.
- Realistic eye wetline, cornea, iris and sclera materials.
- Texture variation that holds up in close-ups without noisy over-detail.

Avoid relying on color alone to distinguish characters. Silhouette, face, hair, armor construction, movement and sound must all contribute.

## 6. Rigging, movement and reactions

- Shared humanoid skeleton where practical, with character-specific proportions and retargeting adjustments.
- Correct shoulder/scapula, clavicle, spine, pelvis, knee, ankle, wrist and finger deformation.
- Foot IK, foot locking, hand IK for weapon grips, recoil and contact alignment.
- Motion-driven weight shifts, acceleration, braking, turning and recovery.
- Layered locomotion for weapon-ready, injured, heavy, aiming and tactical states.
- Distinct hit reactions based on impact direction, body region, armor and attack force.
- Stagger and knockback must preserve balance and believable recovery.
- Death performances must respect gravity, collision, momentum and surface contact.
- Facial rigs must support subtle eye movement, breathing, jaw tension and dialogue performance.

Procedural/keyframed animation may be used as an original starting point because no mocap recordings are currently available. It must be refined and reviewed; do not describe it as motion capture.

## 7. Enemy damage and defeat presentation

- Localized impact response with matching sound, material effect and animation.
- Armor sparks only for metal/energy contact; dust, fabric movement and body response should match the hit.
- Avoid repetitive identical flinch animations.
- Use a library of directional and intensity-scaled reactions.
- Defeat should use varied, physically grounded falls and recovery failures.
- Avoid excessive gore; communicate combat impact through performance, armor damage, sound and environmental response.
- Ensure execution eligibility and boss immunity rules remain consistent with gameplay design.

## 8. Lighting and cinematic integration

Review characters under:
- Neutral studio lighting for anatomy/material evaluation.
- Daylight, overcast, night, firelight and alien-energy illumination.
- Smoke/dust backlighting and realistic shadow conditions.
- Close facial shots and normal third-person gameplay distance.

Maintain readable faces and enemy silhouettes. Avoid clipping emissives, crushed blacks, plastic skin, over-sharpening and excessive bloom.

## 9. Unreal Engine 5.4 implementation checklist

1. Establish final human/Supreme scale reference and shared skeleton.
2. Create one hero-quality Supreme infantry character as the visual benchmark.
3. Complete high/low models, topology, UVs, textures, hair and materials.
4. Rig, skin and validate deformation with representative movement and combat poses.
5. Import into UE5.4 and build material instances and physics assets.
6. Create Animation Blueprint, locomotion Blend Spaces and combat montages.
7. Integrate enemy AI states, telegraphs, hit reactions, execution and defeat.
8. Create distinct commander hero assets and validate each against canon.
9. Build LODs, Nanite strategy where appropriate, animation budgets and scalable effects.
10. Test lighting, shadows, skin, hair, armor and silhouette at gameplay/cinematic distances.
11. Profile representative combat encounters on target Windows hardware.

## 10. Acceptance gates

A character is approved only when:
- It reads as a real humanoid photographed in a physical environment.
- Its face, anatomy, hair, armor and materials hold up in close-up.
- Its silhouette is unique and recognizable at gameplay distance.
- It matches established character canon exactly.
- Its rig deforms naturally and movement has convincing weight.
- Weapon handling, hit reactions and defeat behavior are integrated with gameplay.
- It works under all intended lighting and does not become unreadable in combat.
- It meets performance targets without unacceptable visual loss.

## Current status

The repository already contains a photorealistic character art bible and an original character/enemy design standard, plus a procedural Blender base-mesh generator and a procedural/keyframe animation generator. The Blender generators have not been executed in this environment, and their output is not verified. No finished photorealistic Supreme enemy models, production textures, hair grooms, final rigs, Animation Blueprints or imported animation assets are claimed. No Unreal Engine 5.4 compilation, import or visual test has been performed.

The first production asset should be a hero-quality Supreme Infantry benchmark. Once its anatomy, materials, armor, rig and gameplay presentation pass review, use the validated pipeline for role variants and then CHAOS commanders.


## Canon-wide Supreme complexion and eye rule

Every Supreme character, without exception, has pale white skin and red eyes. This applies to Supreme Infantry and all role variants, Nora, Brood, Artemis, Hel, Cruel, Oblivion, First One and SHE. Do not vary Supreme skin tone by rank, role, age, gender or lighting; lighting may change how it photographs but not the underlying pale complexion. Red eyes should be clearly red and may have a restrained supernatural glow while retaining realistic eye anatomy. Human characters and civilians keep their own established natural skin and eye colors.
