# END OF WORLD — Procedural Animation Generator

This project does not have motion-capture recordings. The animation pack is authored procedurally in Blender using original keyed poses and movement cycles on the project's humanoid skeleton. It is not represented as motion capture.

## Generate character rigs first

From the `Tools/Blender` directory, run:

```bash
blender --background --python generate_end_of_world_characters.py
```

This creates `END_OF_WORLD_Character_Assets/*.fbx`.

## Generate the animation takes

Run the second script from the same working directory:

```bash
blender --background --python generate_end_of_world_animations.py
```

It imports each of the 19 generated character FBX rigs and authors original animation takes. Output is written to `END_OF_WORLD_Animation_Assets/<Character>/`:
- `<Character>_AnimationSource.blend` — editable Blender source with named NLA takes.
- `<Character>_AnimationPack.fbx` — skeletal mesh and animation take pack for Unreal import.

The initial authored library includes combat idle, walk, run, sprint, rifle aim/fire, light/heavy melee, left/right dodge, front/back hit reactions, block, downed, death, Supreme telegraph/strike reactions, and distinct boss actions for Brood, Nora, Artemis, Hel, Cruel and Oblivion.

## Important limitations

- The clips are original procedural/keyframed starting performances, not recorded motion capture.
- They are first-pass blocking. They need artist review, pose correction, timing polish, foot locking, foot/hand IK, weapon grip alignment, root-motion decisions, additive layers, facial animation and per-character refinement.
- The existing generator's shared humanoid skeleton is a base rig. Detailed deformation and character-specific rigging still need production work.
- The export script relies on Blender's FBX importer/exporter add-ons. Check the Blender console for warnings and verify all NLA takes in Blender before importing into Unreal Engine 5.4.
- In Unreal, import the animation pack using the matching skeleton, inspect each take, create Animation Sequences/Blend Spaces/Montages, add gameplay notifies, and connect them to the player/enemy animation interfaces.
- No generated .blend/.fbx outputs are claimed until the scripts have actually been run in Blender. Blender is not installed in the current development environment, and Unreal Engine 5.4 is not available here for import/build/playtesting.

## Animation principles

Keep locomotion movement-driven and responsive. Use keyed clips for starts, stops, pivots, attacks, dodges, hit reactions, weapon handling and boss signatures. Preserve clear attack anticipation, active contact and recovery. Do not let animation timing override fair gameplay windows. Mike and LETHAL keep unlimited ammunition; the animations must not imply ammunition depletion.
Character-specific takes also include Mike's Nuke Thermal Blade execution, Andre's heavy breacher strike, Marcello's precision rifle aim, Hank's heavy-weapon brace, Sofia's agile evasive dodge, and Marshall's command gesture. Story/civilian characters receive movement/reaction clips rather than generic weapon-combat actions.
