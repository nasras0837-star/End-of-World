# END OF WORLD — Audio and Voice Production Bible

## Production goal

Audio must make the world feel physical, dangerous, inhabited, and emotionally credible. Enemy sounds, weapons, impacts, movement, environmental destruction, squad communications, and dialogue must belong to one coherent acoustic world. Avoid generic stock sci-fi sounds, exaggerated cartoon effects, constant noise, and obvious repetition.

This document is a production standard for the full campaign. It is a design specification; it does not mean finished recordings, sound assets, voice casting, implementation, or Unreal Engine testing have been completed.

## Enemy sound design

### Supreme infantry

Supreme enemies should sound like physical, technologically advanced humanoid combatants—not robots by default and not monsters. Their audio identity combines believable human-like exertion with unfamiliar alien equipment.

- Movement: weight-appropriate boot impacts, armor articulation, fabric/undersuit movement, gear contact, and surface-specific footsteps. Footsteps change on concrete, glass, metal, rubble, water, and interior flooring.
- Breathing and exertion: controlled breathing at rest, heavier exertion after sprinting or damage, pain reactions, and effort sounds during melee. Avoid giving every enemy the same breath loop.
- Combat communication: short, purposeful alien-language calls, squad acknowledgements, warnings, target confirmations, and command responses. Create a consistent phonetic language identity and performance direction; do not use random gibberish.
- Weapons: distinct mechanical/energy charge-up, discharge, projectile travel, impact, cooling, and power-down layers. Weapon sounds must communicate weapon class and threat clearly.
- Attacks: readable audio telegraphs for heavy strikes, charges, area attacks, ranged volleys, and boss abilities. Give the player enough warning to react; critical telegraphs must remain distinguishable in a busy mix.
- Damage: varied armor hits, glancing impacts, stagger reactions, pain, loss of balance, and recovery. Match the sound to hit location, armor coverage, attack material, and damage severity.
- Death: distinct but restrained defeat sounds, final breath/effort, armor or equipment settling, and any supernatural/energy shutdown appropriate to the enemy. Do not use one identical death sound for every type.
- Detection and search: enemies communicate suspicion, confirmed detection, lost visual contact, regrouping, and investigation without revealing information the AI does not possess.

### Enemy classes and bosses

- Standard infantry: disciplined, coordinated, individually varied voices and equipment.
- Flankers: quick footwork, lateral movement, short squad calls, and audible approach cues that are fair rather than omniscient.
- Heavy/Bulwark units: slower, weightier steps; dense armor movement; powerful weapon handling; clear heavy-attack windups.
- Supreme elites: more controlled, confident vocal delivery and distinctive advanced equipment.
- Brood: powerful organic exertion, heavy impacts, grabs, charges, roars, and recovery sounds. His identity is physical strength, not robotic machinery.
- Artemis: disciplined warrior; precise weapon handling, fast movement, controlled exertion, and confident combat calls.
- Hel: restrained, unsettling, deliberate delivery and distinctive restraint/trap mechanisms. Avoid cheap horror stingers.
- Cruel: aggressive executioner presence with a unique vocal texture and weapon signature.
- Nora: clear, intelligent, composed Supreme voice. Her sound should evolve subtly after joining LETHAL without losing her identity.
- Oblivion: commanding, controlled, intimidating presence. Use scale, resonance, and restraint rather than constant shouting or excessive monster processing.
- Large creatures and bosses: sell mass through low-frequency movement, structural response, breath, friction, and environmental interaction. Preserve mix headroom so low-end effects do not mask gameplay cues.

## Character dialogue and voice acting

Dialogue must sound performed by believable people responding to immediate circumstances. It should not sound like actors reading isolated lines without context.

- Record full conversational exchanges where possible, including interruptions, overlaps, breaths, reactions, and natural pauses.
- Direct actors with the scene's physical action, emotional stakes, relationship history, and what each character knows at that exact point in the story.
- Use natural contractions, varied sentence lengths, imperfect phrasing, and character-specific vocabulary. Avoid exposition that characters would not naturally say to one another.
- Preserve the established mature military sci-fi tone and character-specific profanity guidance in docs/LETHAL_DIALOGUE_AND_SQUAD_SUPPORT.md. Profanity should be emotionally earned, not inserted into every line.
- Record multiple emotional intensities for important barks: calm, alert, strained, injured, angry, frightened, grieving, relieved, and determined.
- Characters should react to what is actually happening. Never play a line claiming an enemy is dead, a teammate is safe, a route is clear, or an objective is complete unless the game state confirms it.
- Combat barks should be concise and spatially clear. Keep urgent tactical information separate from banter.
- Squadmates should acknowledge one another naturally. Use varied call-and-response exchanges rather than isolated repeated one-liners.
- Use distinct microphone perspective and processing for radio/comms, while keeping every word intelligible.
- Preserve continuity of accent, vocal age, emotional progression, injuries, fatigue, and relationships across chapters.
- Keep Todd's secret canon intact: Todd alone knows Project HUMAN EVOLUTION and his secret GENESIS plans. Mike, Marshall, LETHAL, and Nora must not reveal or discuss information they do not know.
- GENESIS should sound intelligent, composed, articulate, and cooperative in the opening. Do not foreshadow its eventual betrayal too obviously.

## Character voice identities

- Mike Fate: grounded, controlled field leader; concise orders; protective concern; selective profanity; strain becomes audible when teammates or civilians are threatened.
- Captain Marshall: mature, authoritative, measured military command voice; precise comms; rarely loses composure.
- Andre Johnson: forceful, blunt, physically expressive; strongest profanity use in the squad; protective humor without becoming a caricature.
- Marcello Sanchez: observant, economical, quietly confident; accurate threat descriptions and restrained reactions.
- Hank Wilson: practical technical specialist; energetic under pressure; dry humor and occasional technical frustration.
- Sofia Bella: focused, direct, confident; empathy toward civilians and teammates; intensity without losing discipline.
- Nora: formal, controlled, intelligent, and initially emotionally guarded; gradually more open after her voluntary alliance.
- Todd Lightfield: articulate public scientific communicator; privately intense and careful. His public presentation must not sound villainous.
- GENESIS: clear, calm, highly capable, with subtle non-human precision but no sinister filter in the opening.
- Supremes/CHAOS: distinct identities and performance rhythms; never make every antagonist sound alike.

## Environmental and combat soundscape

- Build layered city ambience: traffic, distant voices, alarms, emergency services, ventilation, electrical systems, weather, structural creaks, and distant combat.
- Destruction must have scale and material specificity: glass, concrete, steel, masonry, vehicles, power lines, fires, dust, and debris each need distinct sound layers and believable decay.
- Use distant, mid-distance, and close perspectives to create a convincing sense of geography. Distant combat should be filtered and less transient than nearby impacts.
- Weapons must be distinguishable by cadence, transient, body, tail, and spatial position. Avoid making every futuristic weapon a generic bass-heavy laser.
- Include weapon handling: safety/selector actions, charging, mechanical movement, grip shifts, reload animations even though ammunition is unlimited, heat/cooldown cues, and equipment movement.
- Mike and all LETHAL members retain unlimited ammunition. Audio may communicate firing cadence, heat, cooldown, recoil, and reload animation, but must never imply ammunition depletion or require ammo pickups.
- Nuke Thermal weapons should have a coherent family identity while retaining clear differences between rifle, laser, blade, shotgun, sniper, machine gun, grenades, and missiles.
- The Nuke Thermal Blade needs a distinct activation/charge, movement pass, contact, impact, and shutdown signature. Avoid a single exaggerated sound masking the physical action.
- Helicopter and armored convoy sequences need authentic engine, rotor, drivetrain, suspension, wind, radio, weapon mount, and environmental acoustics. Dialogue must remain intelligible without making vehicles sound unnaturally quiet.

## Interactive audio behavior

- Use state-driven layers and parameter changes for distance, occlusion, interior/exterior spaces, material, damage, speed, alertness, and combat intensity.
- Use spatial audio and attenuation so enemy direction and distance can be understood without relying only on HUD markers.
- Apply obstruction/occlusion and appropriate reverberation when sounds pass through walls, doorways, vehicles, and enclosed spaces.
- Prioritize gameplay-critical cues: incoming heavy attacks, flanks, boss weak-point windows, revive interruption threats, objective changes, and squad danger.
- Use concurrency and voice budgets to prevent dozens of enemies from shouting simultaneously.
- Implement per-speaker and per-event cooldowns, recent-line tracking, contextual variation, and priority interruption rules to prevent repetitive barks.
- Avoid dialogue overlap with key cinematic lines and critical instructions. Allow natural overlap for combat chatter only when intelligibility remains high.
- Duck ambience and noncritical combat layers subtly under important dialogue; do not flatten the entire mix every time anyone speaks.
- Support subtitles with speaker labels, timing, and optional sound-direction cues where useful.

## Recording and asset pipeline

1. Lock scripts, character knowledge, pronunciations, and scene context before recording.
2. Create a voice bible and casting brief for every recurring character.
3. Record clean dialogue at consistent technical quality, with room tone and alternate takes.
4. Capture efforts, breaths, grunts, pain, exertion, and traversal separately from dialogue where useful.
5. Build enemy vocal libraries by class, state, and intensity; vary takes and playback pitch subtly only where natural.
6. Record/produce weapon and creature layers as editable stems rather than a single flattened file.
7. Name assets consistently by character/class, action, variation, and mix state.
8. Implement in Unreal Engine using the project's selected audio architecture (for example, MetaSounds, Sound Cues, attenuation, concurrency, and submix routing as appropriate to the final UE5.4 setup).
9. Tune spatialization, occlusion, reverb, dynamic range, and dialogue intelligibility in representative combat spaces.
10. Validate on headphones, stereo speakers, TV speakers, and lower-volume playback.

## Mix and accessibility requirements

- Separate master, dialogue, music, ambience, weapons/combat, and effects volume controls.
- Provide subtitles for all story dialogue and gameplay-critical spoken information.
- Maintain intelligibility at low volume and on small speakers; do not rely on sub-bass alone to communicate threats.
- Keep sudden peaks controlled while preserving cinematic impact and dynamic contrast.
- Ensure mono compatibility and avoid essential cues disappearing in stereo downmix.
- Test dialogue clarity during dense firefights, boss attacks, destruction sequences, helicopter travel, and convoy combat.
- Provide options for subtitle size, speaker identification, and subtitle background/contrast.

## Acceptance criteria

Audio is not production-ready until:
- Every major enemy class has recognizable movement, attack, damage, and defeat sound families.
- Major enemy telegraphs are distinguishable in real combat mixes.
- Enemy vocalizations sound intentional, coordinated, and individually varied.
- Every recurring character has a consistent, recognizable performance and natural dialogue delivery.
- No high-frequency repeated bark or identical sound effect becomes irritating during extended play.
- Dialogue remains intelligible during the loudest representative encounters and vehicle sequences.
- Spatial audio gives useful directional information without unfairly revealing hidden enemies.
- Unlimited-ammunition rules are respected by both dialogue and sound design.
- Subtitles and audio settings work correctly.
- All audio has been integrated and tested in Unreal Engine 5.4 across representative hardware.

## Current implementation status

This bible establishes requirements only. The repository's existing Blueprint events provide future integration points for weapon fire, enemy actions, squad behavior, revives, and cinematic dialogue, but final audio assets, voice casting/recording, MetaSounds/Sound Cue graphs, dialogue runtime, spatial mix, subtitles, and in-engine validation have not been completed. No Unreal Engine 5.4 build or audio playtest has been performed.


## Original score and interactive music direction

The campaign-wide original soundtrack specification is in `docs/ORIGINAL_SCORE_AND_INTERACTIVE_MUSIC_DIRECTION.md`. It defines a cinematic military science-fiction war identity: hybrid orchestra, aggressive war percussion, original electronic/alien textures, memorable LETHAL and humanity motifs, distinct Supreme/CHAOS themes, chapter-specific score identities, adaptive combat states, synchronized music stems, Chapter 1 cue list, mix priorities and acceptance criteria.

The score must be newly composed and must not imitate or copy existing game/film music. The opening GENESIS sequence remains hopeful and cooperative, with no musical foreshadowing of its later betrayal. Music must support unlimited-ammunition combat without implying ammo depletion and must never mask enemy telegraphs, dialogue or objective cues.

This is a creative/technical production specification only. No original compositions, recordings, stems, Unreal music manager, MetaSounds, Blueprint bindings or audio playtests have been completed.
