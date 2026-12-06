# END OF WORLD — Character Base Mesh Generator

Run this script inside Blender 3.6+ (Blender 4.x recommended). It creates a Blender scene and one skeletal FBX per roster entry under `END_OF_WORLD_Character_Assets/`.

```bash
blender --background --python generate_end_of_world_characters.py
```

Included: Mike Fate, Captain Marshall, Andre Johnson, Marcello Sanchez, Hank Wilson, Sofia Bella, Nora, Todd Lightfield, Brood, Artemis, Hel, Cruel, Oblivion, First One, SHE, Supreme Infantry, male/female civilian archetypes, and a GENESIS avatar.

**Production status:** these are procedural rigged base meshes/blockouts with material assignments and a shared humanoid bone naming convention. They are not finished AAA sculpts. They still require anatomy/face sculpting, topology and retopology review, UVs, texture maps, groom/hair refinement, detailed clothing/armor, facial rigs, corrective deformation, animation validation, LODs, collision setup, and Unreal Engine 5.4 import testing. Blender is not installed in the current development environment, so the generator has not yet been run here and no generated .blend/.fbx outputs are claimed as validated.


## Supreme infantry visual benchmark variants

The roster generator now creates four distinct Supreme infantry base-mesh entries: rifleman, heavy infantry, flanker and specialist. They share the humanoid foundation and faction material language, but receive role-specific armor geometry: chest rig/pouches for rifleman; reinforced collar, shoulder shells, forearm and thigh guards plus rear reactor housing for heavy; slimmer shoulder armor and forearm ridges for flanker; and a sensor backpack/antenna for specialist. These are still procedural blockout details, not finished production armor, weapons or photorealistic models. Run the generator in Blender and inspect proportions, mesh intersections, weights, pivots and FBX exports before using the assets.


## Procedural material foundation

The generator now builds distinct procedural material node setups for skin, armor, hair and eyes. Skin uses a restrained subsurface-scattering setting and fine noise-driven bump; armor uses a higher metallic response with subtle surface breakup; hair receives anisotropic response where the Blender Principled BSDF version exposes that socket; eyes use a glossy coat and restrained emissive response. The material helper checks alternate Principled BSDF socket names for Blender 3.6/4.x compatibility.

These are starter procedural shaders, not final scanned PBR texture sets. Artists must still author/paint production base-color, roughness, normal, metallic and mask maps, tune scale under final lighting, and validate the exact Blender version. The generator has not been executed in this environment.

The face blockout now separates the eye into sclera, iris and pupil meshes. Supreme iris color remains restrained red; human/non-Supreme iris color uses a subdued blue starter value. This is geometry/material blocking only: production eyelids, tear lines, corneal depth, realistic iris texture, eye rigging and gaze behavior remain artist tasks.
