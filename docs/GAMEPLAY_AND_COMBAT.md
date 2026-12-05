# END OF WORLD — Gameplay and Combat Design

## Perspective and controls

The game is a third-person, over-the-shoulder action shooter. Windows PC is the first target. Exact key bindings and controller mapping remain to be implemented and tested; expose remappable input settings during production.

## Core player systems

### Movement
- Responsive third-person locomotion.
- Camera-relative movement and mouse/controller look.
- Sprint and combat movement appropriate to the encounter.
- Traversal through ruined urban spaces and battle arenas.
- Clear transitions between locomotion, aiming, firing, melee, dodge, block, and hit reactions.

### Ranged combat
- Aim and fire with clear weapon feedback.
- Reloading and ammunition management.
- Weapon switching.
- Hitscan or projectile behavior chosen per weapon.
- Distinct weapon handling, recoil, sound, impact, and visual feedback.
- Enemy hit reactions and weak-point responses.
- Damage, range, and weapon parameters should be data-driven.

### Melee combat
- Weighty, readable melee combinations.
- Distinct light/heavy attacks where supported by the final control design.
- Hit reactions, stagger, and opportunities to interrupt or punish enemies.
- Powerful finishing moves may be added after the core combat loop is reliable.
- Avoid copying animation or move sets from existing games.

### Dodge, block, and counter
- Directional dodge with a deliberate cooldown and responsive movement.
- Temporary dodge invulnerability frames may be used, tuned and validated through playtesting.
- Hold-to-block reduces incoming damage according to attack type and balance.
- Counterattacks reward correctly timed defensive play.
- Some heavy attacks may require dodging or environmental positioning rather than blocking.

### Cover and tactical positioning
- Cover movement and transitions between cover positions.
- Fire from cover and blind-fire only after those systems are properly implemented.
- Enemies should flank, suppress, advance, and force repositioning.
- Cover must be readable and destructible only where deliberately authored and tested.

## Squad gameplay — LETHAL

- Squad members follow Mike and maintain useful combat spacing.
- Squad AI provides combat support without replacing the player's role.
- Squadmates engage threats, react to danger, and communicate tactical information.
- Encounters should create opportunities for flanking and coordinated pressure.
- Squad commands and advanced formation behaviors are future implementation work, not currently verified features.
- Squad AI must recover from navigation failures and avoid blocking the player.

## Enemy combat

Supreme infantry should have readable archetypes and behaviors. Planned behavior families include:
- Advance and pressure the player.
- Hold positions and fire from cover.
- Flank or reposition.
- Suppress the player's position.
- Deploy from aerial craft or carrier systems.
- Coordinate with heavier units and environmental threats.

Specific enemy classes, weapons, health values, and behavior trees remain to be designed and balanced.

## Combat variety and encounter freshness

Combat variety is a core quality requirement. Consecutive encounters must not repeat the same enemy composition, entry pattern, arena geometry, and objective. Build fights around complementary enemy roles, changing threat directions, rescue/defense/push objectives, environmental hazards, elevation, destructible or shifting cover, squad opportunities, and distinct pacing. Enemies need readable telegraphs and counterplay. Difficulty should rise through new decisions and mechanics, not inflated health or endless identical waves. A future encounter director should track recent patterns, use authored spawn points, respect threat limits, and never spawn enemies unfairly behind the player. See `COMBAT_VARIETY_AND_ENCOUNTER_DIRECTOR.md` for the full design and Chapter 1 rhythm.

## Boss encounter principles

- Every mini-boss and CHAOS boss fight must provide at least 10 minutes of active gameplay after tuning.
- Oblivion's final boss fight must provide at least 15 minutes of active gameplay.
- Do not pad duration with repeated health-bar refills.
- Each phase must introduce new mechanics, attacks, escalating difficulty, cinematic transitions, environmental hazards, squad tactics, or counterattack opportunities.
- Telegraph major attacks clearly.
- Bosses must have distinct arenas and attack identities.
- Cinematics should establish stakes and transition cleanly into player control.

## Player feedback and HUD

Required systems:
- Player health.
- Weapon and ammunition display.
- Current objective and objective updates.
- Checkpoint feedback.
- Damage and combat feedback.
- Boss phase/health presentation where appropriate.
- Squad status and communication cues where they materially help the player.

The HUD should remain readable against dark and visually busy environments. UI style is original and consistent with the game's science-fiction visual identity.

## Mission flow and progression

- Mission objectives and completion states.
- Checkpoints at authored progression points.
- Save progress.
- Cinematic and dialogue transitions.
- Fail/retry behavior.
- Clear chapter completion and next-chapter transition.

## Difficulty and accessibility

Difficulty levels, remappable controls, subtitles, dialogue volume, camera sensitivity, aim sensitivity, and visual accessibility options should be evaluated during production. Final settings and behavior require implementation and testing.

## Combat implementation status

The separately created UE5 C++ starter prototype includes a basic third-person character scaffold, spring-arm camera, configurable hitscan firing, melee sphere sweep, directional dodge impulse with cooldown, hold-to-block damage reduction, and a basic pursuing enemy pawn with contact attacks. It has not been compiled or run in Unreal Engine. It does not yet establish a production-ready cover system, squad AI, animation system, HUD, complete weapons, or finished combat feel.


## Persistent LETHAL field squad and physical assistance

Andre Johnson, Marcello Sanchez, Hank Wilson, and Sofia Bella physically accompany Mike through all ten chapters after assembling in Chapter 1. They are active gameplay participants, not radio-only companions. They navigate the same mission spaces, fight enemies, use cover, reposition, communicate, assist civilians, perform contextual traversal, and contribute to boss mechanics. A teammate may temporarily separate for a clearly staged tactical task, but the game must show the reason and a credible rejoin route. No unexplained disappearance or long stretches of off-screen support.

Each member has a distinct support role: Andre anchors the frontline, draws pressure, breaches obstacles, and protects/extracts teammates; Marcello scouts, tracks, marks priority threats, and calls flank routes; Hank supplies suppressive heavy fire, ammunition/equipment support, and technical interaction; Sofia provides reconnaissance, precision fire, stealth support, and civilian protection. These roles create tactical openings for Mike without playing the mission for him.

Add contextual physical assistance: squadmates revive a downed Mike when reachable and when the area can be secured; Mike can help a wounded teammate to cover; Andre can shield or pull Mike from selected lethal telegraphs; teammates can help one another over obstacles, open jammed routes, operate field equipment, and escort/drag civilians during authored rescue beats. These actions require visible animations, gameplay states, cooldowns, interruption rules, and fair failure conditions.

Captain Marshall is physically present at the resistance command point and selected forward command scenes. When not in the frontline space, he directs operations over comms and appears at the next credible rendezvous. Nora becomes an allied field combatant only after she voluntarily joins LETHAL in Chapter 6; she does not assist in her own boss encounter retroactively.

See `LETHAL_DIALOGUE_AND_SQUAD_SUPPORT.md` for character voice direction, chapter-by-chapter dialogue drafts, reusable combat barks, physical assistance requirements, and implementation checklist. This is a design requirement; squad AI, animation, dialogue VO, and assistance mechanics remain unimplemented until built and tested.
