# END OF WORLD — Complete Animation Production Bible

## Objective
Create a cohesive, high-quality third-person animation language for the full END OF WORLD campaign. Every playable action, enemy behavior, squad interaction, cinematic beat, weapon action, traversal action, and environmental reaction must have an authored animation or deliberately designed procedural/physics response.

Animation must communicate weight, intent, timing, vulnerability, personality, and gameplay readability. It must never make player control feel sluggish or hide an incoming threat.

**Production status:** This is the complete animation scope and implementation specification. It does not claim final skeletal animation assets, Animation Blueprints, motion-capture performances, or in-engine animation sequences have already been created.

## 1. Shared animation foundation
- Establish consistent humanoid base skeletons and naming for human characters; use compatible derived rigs for Supreme humanoids where anatomy permits. Use separate rig strategies for creatures, large bosses, androids, and machinery.
- Build Unreal Engine Animation Blueprints with locomotion state machines, cached poses, layered blends, additive aiming/recoil, and character-specific animation layers.
- Use montages for attacks, weapon handling, melee combos, executions, interactions, hit reactions, and scripted moments.
- Use Motion Warping for contextual takedowns, finishers, vaults, paired interactions, and cinematic alignment.
- Use IK for foot placement on slopes/stairs, weapon hand placement, hand-to-cover contact, and two-handed grips.
- Use animation notifies/notify states for damage windows, projectile release, muzzle flashes, footsteps, sound, camera shake, blade contact, combo windows, and recovery.
- Use root motion selectively for authored attacks, takedowns, and cinematics. Keep ordinary locomotion responsive and movement-driven.
- Define interruption rules and safe fallbacks when a montage is interrupted, a target disappears, or a character is blocked.

Quality rules: grounded starts/stops/pivots; anticipation, active action and recovery for attacks; varied idles/reactions; stable weapon grips; directional reactions; readable enemy telegraphs; clean return to locomotion; no animation lock that steals control unfairly.

## 2. Mike Fate — complete player animation set

### Locomotion and traversal
Idle variations (combat-ready, alert, relaxed, low-health tension, post-combat recovery); walk, jog, sprint, backward movement, strafing, diagonal movement, crouch and aim-walk; starts/stops, 90/180-degree pivots, quick turns, slopes, stairs, uneven ground and landing recovery; jump, fall, drop, hard landing, roll recovery, ledge/vault, mantle, low obstacle traversal, door breach and contextual climb; cover enter/exit, left/right cover movement, corner peek, cover-to-cover movement, vault over cover and low-cover transitions; directional dodge with start/travel/evade/recovery; sprint-to-aim/fire/melee transitions.

### Ranged combat
Every weapon needs equip, unequip, ready, relaxed carry, aim idle, aim locomotion, fire, recoil, recovery, inspection, weapon switch, hit interruption, stagger and return-to-combat coverage. Add standing/crouched/moving/cover variants where gameplay supports them.

- Nuke Thermal Assault Rifle: two-handed ready/aim, controlled and sustained fire, recoil, heat/vent response if used, transitions.
- Nuke Thermal Laser: precision aim, optional charge pose, shot/beam pose, energy recovery.
- Shotgun: close-ready stance, hip/aim fire, heavy recoil, pump/action cycle if selected, close-quarters transitions.
- Sniper Rifle: scoped aim, breath/steady pose, precise shot, strong recoil recovery, scope exit, bolt/reload cycle if applicable.
- Automatic Machine Gun: heavy carry, braced aim, sustained fire, recoil compensation, stance changes, heat handling if used.
- Missile Launcher: shoulder mount, aim, optional lock/target acquisition, launch, backblast reaction, recovery and carry.
- Grenades: select, prime, aim/throw, release notify, follow-through and return to weapon.

### Nuke Thermal Blade and melee
Draw, carry, ready, light attacks, heavy attacks, directional cuts, thrust, combo links, dodge attack, block, parry, counter, stagger strike, finisher, execution, recovery and stow. Build connected light chains, heavy attacks with clear wind-up/impact/recovery, firearm-to-melee transitions, timed parry/deflection, counterattacks, guard break, knockback, wall impact and ground follow-up. Contextual takedowns need left/right/forward/rear alignment and obstacle-aware Motion Warping.

Thermal Blade execution phases: approach/engage, alignment, blade activation, wind-up, blade-contact notify, authored split presentation, release, return to combat. Define interruption and invalid-target fallbacks. Bosses and protected story characters must not use standard infantry executions.

### Damage, status, death, interactions
Directional light/heavy hit reactions, armor impacts, explosive knockback, blast fall, stagger, stun, suppression, near-miss flinch, energy/burning reactions where appropriate, recovery, low-health posture, and multiple death/fall variants. Interaction set: open/force doors, consoles, mission objects, civilian rescue, help teammate, radio use, squad signals, vehicle boarding/exiting. Dialogue idles, listening, gestures, eye focus, breathing and emotional reactions.

## 3. LETHAL squad animation library
All five field members need shared core locomotion, weapon handling, hit reactions, cover, traversal, interaction and squad movement, with distinct body language and role overlays.

- Andre Johnson: planted heavy stance, shotgun breach, heavy weapon handling, protective gestures, forceful melee, recoil compensation.
- Marcello Sanchez: economical movement, precision aim, target marking, quick flank/side-step, scanning, controlled melee.
- Hank Wilson: heavy machine-gun and launcher handling, technical interaction, repair, explosive placement/throw, heavy melee follow-through.
- Sofia Bella: agile locomotion, stealth-ready movement, precision aim, fast close-quarters shotgun handling, evasive transitions, reconnaissance, rescue/reunion performance.
- Captain Marshall: command gestures, briefing, radio, tactical direction, urgent reactions.
- Nora after joining: Supreme-derived precision adapted to squad locomotion, distinctive guard/weapon handling, tactical gestures and battlefield analysis.

Squad actions: formation movement, stack-up, breach, cover advance, suppress, flank, regroup, hold, assist/revive if supported, acknowledge command, react to ally down, rescue, board/exit vehicles and synchronized cinematic blocking. AI attacks must respect range, line of sight and collision.

## 4. Supreme enemies, CHAOS and bosses

Standard Supreme infantry: patrol, idle, alert, investigate, communicate, pursue, strafe, cover, flank, suppress, retreat, coordinate; weapon aim/fire/recoil/cycle; melee wind-up/charge/heavy strike/dodge/guard; stagger, hit, knockback, recovery and death. Distinguish rifle pressure, suppressor, flanker, bulwark, skirmisher, disruptor, heavy gunner, commander and elite hunter.

Named commanders each need bespoke locomotion, combat idle, intro/outro, attacks, transitions, damage reactions, phase changes and defeat/escape performance:
- Nora — The Queen: precise, controlled Supreme combat techniques and readable telegraphs.
- Brood — The Brute: heavy footfalls, charges, grabs, throws, ground smashes, recovery, stagger and arena interactions; fists, no weapon animations.
- Artemis — The Warrior: disciplined weapon forms, rapid transitions, advanced ranged attacks, close combat, evasions and temporal relay interactions.
- Hel — The Torturer: deliberate threatening movement, precision attacks, technology interactions and distinct telegraphs.
- Cruel — The Executioner: aggressive weapon forms, feints, pursuit and distinctive recovery.
- Oblivion: unique scale-aware locomotion, command presence, three-stage boss attacks, readable devastation, stagger windows, phase transitions, defeat and escape. Never reuse standard infantry animation at boss scale.

Large enemies/machinery: Colossus locomotion, turns, attacks, weak-point exposure, stagger, collapse; Supreme War Machine movement, deployment, targeting, firing, cooling and damage states; Dreadnought/Carrier mechanical deployment, turret movement, charge, impacts and destruction; Abomination dedicated creature rig, locomotion, attacks, injury and defeat.

## 5. Civilians, allies and environment
Civilians: idle, walk, run, panic, hide, shelter, help others, evacuate, injury, rescue, gratitude, grief and non-graphic casualty reactions. Vary crowd movement. Military/emergency personnel: patrol, direct civilians, carry gear, fire, reload, cover, evacuate, assist casualties and react to destruction. Vehicle occupants brace, aim/fire from approved positions, react to impacts, board, dismount and evacuate. Use Chaos/physics for secondary debris motion and authored animation for readable hero moments.

## 6. Vehicles and set pieces
Helicopter crew/passengers: seated idle, brace, harness interaction, aim/fire from approved arcs, recoil, weapon handling, impact reaction, emergency dismount and extraction; pilot/crew performance and visible rotor/landing gear. Armored truck: driver steering/controls, passenger bracing, mounted/passenger firing, impact reactions, door opening, dismount and transition to on-foot combat. Respect seat sockets, firing arcs, camera obstruction and collision; blend occupant poses to vehicle movement.

## 7. Cinematics and dialogue
Author performance for GENESIS global reveal, Todd's private time-travel test, his return and public lie, the three-year montage and first Supreme arrival; LETHAL briefings, Sofia captivity, Nora alliance, squad conversations and boss introductions. Add facial animation, eye direction, gestures, breath, posture, fatigue, anger, fear, restraint and command authority. Preserve canon: opening must not reveal Todd's Project HUMAN EVOLUTION or give away GENESIS's later betrayal. Return control cleanly after cinematics.

## 8. Unreal Engine implementation pipeline
1. Rig audit: source meshes, skeletons, proportions, root orientation, retarget compatibility and extra bones.
2. Animation source: choose motion capture, hand-keyed work or licensed source clips; track provenance and usage rights.
3. Retarget: configure IK Rigs/Retargeters for compatible humanoids; separate creature and machinery pipelines.
4. Core locomotion: Mike's locomotion/aim state machine, starts/stops, strafing, sprint, crouch, dodge and cover.
5. Combat montages: weapon handling, firing, melee, parry, hit reactions and execution with gameplay notifies.
6. Squad/enemy layers: share reusable locomotion where suitable while retaining role-specific performance.
7. Boss/cinematics: bespoke sequences after rigs and timing stabilize.
8. Polish: IK, foot locking, Motion Warping, additive recoil/breathing, facial animation, audio notifies and interruption handling.
9. Validate at multiple frame rates, on slopes/steps, near walls, during rapid input, and when targets move/die.
10. Optimize with animation budgeting, update-rate optimization, LOD skeletons and crowd strategies.

Naming examples (guidance, not existing assets): AN_Mike_Loco_Run_Fwd; AN_Mike_Combat_NukeRifle_Fire; AM_Mike_Melee_ThermalBlade_Heavy_01; AM_Mike_Execution_ThermalBlade_StandardInfantry; ABP_Mike; ABP_LETHAL_Base; ABP_SupremeInfantry; ABP_Brood; ABP_Oblivion; CR_Mike_Facial_Dialogue.

## 9. Acceptance checklist
- [ ] All Mike actions have final animation coverage and interruption handling.
- [ ] All weapon classes have equip/aim/fire/recovery/transition coverage.
- [ ] Grenade and missile release notifies align with projectile spawn.
- [ ] Thermal Blade combo/parry/counter/finisher/execution windows align with gameplay.
- [ ] Every LETHAL member has distinct role performance and working squad locomotion.
- [ ] Supreme roles are visually and tactically distinguishable.
- [ ] Every named boss has bespoke animations and phase transitions.
- [ ] Civilian rescue, evacuation and non-graphic casualty performances are complete.
- [ ] Helicopter/truck occupant and crew animations are integrated.
- [ ] Cinematics preserve canon.
- [ ] No critical foot sliding, weapon hand drift, root-motion snapping, montage deadlocks or gameplay timing mismatches.
- [ ] Asset licenses/source provenance are verified.
- [ ] Chapter 1 and then all ten chapters pass Unreal Engine 5.4 animation/gameplay validation.

## Current implementation truth
The repository has gameplay source hooks and design requirements for some actions, but no verified production animation library, completed character rigs, Animation Blueprints, motion-capture assets or finished cinematic sequences. This bible is the production specification. Do not mark animations complete until assets are imported, integrated and tested in Unreal Engine 5.4.
## 2026-12-05 authored animation starter library

An original Blender procedural/keyframe generator has now been added at `Tools/Blender/generate_end_of_world_animations.py`, with workflow notes in `Tools/Blender/ANIMATION_GENERATOR_README.md`. It authors a first-pass set of locomotion, aiming/fire, melee, dodge, cover, weapon-switch, grenade-throw, parry, hit-reaction, downed/death and selected CHAOS boss signature takes on the project's humanoid skeleton. These are authored procedural/keyframe performances, not motion capture. They are intended as editable animation starting points and still require Blender execution, artist polish, rig/axis review, IK, facial animation, Unreal import, montage/notify setup and playtesting.
