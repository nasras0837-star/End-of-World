# END OF WORLD — Original Procedural Animation Library

## Production approach

No motion-capture recordings are available. The initial animation library is therefore authored from original procedural poses and keyed movement cycles on the project's shared humanoid skeleton. These assets are not motion capture and are not presented as final AAA performances.

Generator:
- `Tools/Blender/generate_end_of_world_animations.py`
- Usage and export notes: `Tools/Blender/ANIMATION_GENERATOR_README.md`

## First-pass animation coverage

### Mike Fate and human/supreme humanoids
- Combat idle, walk, run and sprint loops.
- Rifle aim and firing recoil.
- Light and heavy melee attacks.
- Left and right dodge.
- Front and rear hit reactions.
- Block hold, downed pose and death fall.
- Supreme attack anticipation, melee strike and hit reaction.

### Character-specific boss signatures
- Brood: heavy charge and two-arm ground smash.
- Nora: fast, controlled precision strike.
- Artemis: weapon lunge.
- Hel: heavy thrust.
- Cruel: execution-style strike.
- Oblivion: powerful, deliberate overwhelming strike.

### Roster
The generator processes the 19 humanoid roster entries produced by the existing character base-mesh generator. Each character gets a Blender source file and an FBX animation pack containing named takes, subject to the Blender run and validation steps.

## Unreal integration

Use the player animation bridge for Mike and the Supreme animation bridge for Supreme infantry. Import animation packs against the matching skeleton, validate bone orientation and scale, then author:
- locomotion Blend Spaces and state machines;
- weapon-specific layered poses and aim offsets;
- montages for fire, melee, dodge, block, hit reactions and boss attacks;
- notify windows for melee damage, blade contact, footsteps, weapon release and impact;
- IK and Motion Warping for foot placement, weapon grips, cover and contextual actions.

Gameplay code remains authoritative for movement and hit resolution until notify-driven timing has been explicitly integrated and tested. Animation must not cause unfair input lockout or damage outside the intended gameplay window.

## Quality gate

Before calling these production-ready, review every clip at real gameplay speed and slow motion. Correct joint axes, foot sliding, contact alignment, balance, anticipation, follow-through, overlap and recovery. Add per-character proportions and performance identity, then test transitions between locomotion, aiming, cover, attacks, dodges, damage, downed/revive and death.

**Status:** generator source authored and committed. Blender has not been available in the current environment, so the script has not been executed and no animation FBX/BLEND outputs have been verified. No Unreal Engine 5.4 import or gameplay test has been performed.
The authored roster also includes character-specific LETHAL performances: Mike's Nuke Thermal Blade execution, Andre's heavy breacher strike, Marcello's precision rifle aim, Hank's heavy-weapon brace, Sofia's agile evasive dodge, and Marshall's command gesture. Story/civilian characters are filtered to movement and reaction takes instead of generic weapon-combat actions.
