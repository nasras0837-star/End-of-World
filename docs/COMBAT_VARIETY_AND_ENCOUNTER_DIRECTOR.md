# END OF WORLD — Combat Variety and Encounter Director

## Creative mandate

Combat must feel exciting, energetic, readable, and constantly evolving. The player should rarely solve two consecutive encounters in exactly the same way. Variety must come from meaningful changes in enemy composition, battlefield geometry, objectives, hazards, pacing, squad opportunities, and enemy tactics—not merely larger health pools or more enemies.

The player fantasy is a capable frontline commander in a desperate science-fiction war: Mike Fate can shoot, reposition, use close combat, defend, exploit openings, and coordinate with LETHAL. Combat should reward aggression, awareness, smart positioning, and improvisation.

## The anti-repetition rules

1. Do not repeat the same enemy lineup, entry pattern, arena shape, and objective in back-to-back combat encounters.
2. Avoid long waves of identical enemies standing in the open and trading shots.
3. Every substantial encounter needs a tactical identity: a reason to move, prioritize a target, protect something, exploit terrain, or change approach.
4. Enemy archetypes must have distinct silhouettes, weapons, movement, telegraphs, vulnerabilities, and battlefield roles.
5. Reuse core enemies only when their role changes through combinations, terrain, pressure, or a new objective.
6. Escalate through new decisions and mechanics—not inflated health, unavoidable damage, or endless reinforcements.
7. Give players recovery and mastery moments between intense sequences: traversal, brief dialogue, discovery, rescue, or a changed combat rhythm.
8. Keep attacks readable and fair. Telegraph heavy attacks, flanks, grenades, missiles, and area hazards with sound, animation, and visual cues.
9. Allow multiple viable solutions: aggressive close-range pressure, precision targeting, defensive counterplay, flanking, and squad-supported tactics.
10. Playtest encounter pacing and tune enemy count, damage, accuracy, reaction time, and reinforcement timing for fun rather than raw difficulty.

## Enemy role families

These are design roles, not final locked character names or final art. They should be implemented as data-driven archetypes that can be combined into encounter compositions.

- **Rifle pressure unit:** advances in short bursts, fires controlled volleys, and forces the player to respect open ground.
- **Suppressor:** pins the player's current position with sustained fire; its firing lane is clearly telegraphed and can be broken by flanking, cover changes, or disabling the unit.
- **Flanker:** uses side routes and cover to attack exposed angles. It should announce its reposition with squad callouts or readable movement.
- **Bulwark:** carries frontal protection and advances slowly. The player can flank it, stagger it with melee, target exposed joints, or use a heavy weapon.
- **Skirmisher:** moves quickly between positions, uses short attacks, and punishes tunnel vision. It is vulnerable during recovery.
- **Disruptor:** uses area denial, temporary energy fields, or equipment disruption to make the player relocate. Effects must be short, readable, and counterable.
- **Heavy gunner:** anchors a firing lane with a powerful weapon, but has a visible wind-up and vulnerable recovery.
- **Commander/support unit:** improves nearby coordination or calls reinforcements. Prioritizing it changes the encounter's pressure.
- **Beast/engineered creature:** uses charges, leaps, grabs, and environmental destruction rather than firearm exchanges.
- **Elite hunter:** a scarce, high-skill opponent that reads predictable player behavior and forces a change in rhythm. Never make it omniscient or unfair.

The first Chapter 1 implementation should start with a small, polished subset. More archetypes are added only after their behaviors are reliable and clearly distinguishable.

## Encounter variation toolkit

Build encounters from a mix of these ingredients. Do not use every ingredient every time.

- **Composition:** combine two or three complementary enemy roles; introduce a new role with a clear first-use moment.
- **Geometry:** alternate open streets, narrow interiors, multi-level ruins, broken transit areas, rooftops, courtyards, and defensive positions.
- **Objective pressure:** rescue civilians, escort evacuees, hold a breach, disable a beacon, protect an engineer, destroy a deployment device, or reach an extraction point.
- **Threat direction:** front assault, crossfire, elevated fire, side flanks, rear pressure, or enemies arriving from a carrier drop.
- **Environmental interaction:** collapsing facades, burning vehicles, electrical hazards, unstable platforms, destructible cover, moving wreckage, or temporary safe zones.
- **Timing:** short ambushes, sustained defense, mobile pushes, elite duels, quiet traversal, and multi-stage set pieces.
- **Player choice:** alternate routes, optional high-risk weapon caches, a choice of which threat to neutralize first, or a route opened by destroying a target.
- **Squad play:** Andre draws heavy attention, Marcello identifies or pressures priority targets, Hank provides sustained support, and Sofia uses precision/flanking opportunities. These roles are intended design goals; squad AI is not yet implemented.
- **Combat rewards:** expose weak points, interrupt an enemy wind-up, break a shield, stagger a heavy, or create a temporary team-fire opportunity.

## Dynamic encounter director

A future encounter director should select from authored encounter patterns using controlled variation. It must not randomly overwhelm the player or spawn enemies behind the camera without warning.

The director should consider:
- Current mission beat and intended dramatic pacing.
- Recent enemy roles and patterns, to avoid immediate repetition.
- Player health and ammunition as broad pacing signals, not as a reason to secretly invalidate skill.
- Current squad availability and squad health.
- Arena lanes, cover, traversal routes, and valid spawn locations.
- Active objective state and civilians or allies that need protection.
- Difficulty setting and playtest data.

Director rules:
- Use authored spawn points, entrances, dropships, doors, and breach locations.
- Never spawn an enemy inside the player's immediate view or inside blocking geometry.
- Telegraph reinforcements through audio, lights, dropship approach, or visible arrival.
- Set limits on simultaneous threats and off-screen attackers.
- Provide a clear counterplay route for every high-pressure situation.
- Avoid repeating the same encounter template within a short stretch.
- Use hand-authored set pieces for major story moments; use controlled variation for supporting skirmishes.
- Make randomization deterministic within a save/checkpoint when needed so retries remain learnable and fair.

## Chapter 1 encounter rhythm

Chapter 1, **The Day Earth Fell**, should use a deliberate action rhythm:

1. **The Invasion Begins — shock and immediate survival.** A short, intense opening fight introduces basic movement and shooting amid a sudden attack. Use a small, readable enemy group and environmental chaos; do not bury new players under every mechanic at once.
2. **Rally the Survivors — moving rescue encounter.** The player advances through connected streets and interiors, rescues civilians, and faces a changing mix of rifle pressure and flankers. Protecting civilians changes the route or available resources.
3. **LETHAL Assembles — coordinated squad firefight.** The first full squad encounter introduces complementary enemy positions and lets each teammate demonstrate a clear combat role. The player remains the decisive combatant.
4. **Hold the Line — objective defense with evolving lanes.** Enemies attack from multiple clearly signaled directions. A suppressor pins one lane, flankers use side routes, and a heavier unit threatens the barricade. The player can reposition, interrupt deployment, or use squad support. Change the battlefield during the defense rather than repeating identical waves.
5. **Reach Marshall — mobile push and interruption.** The squad pushes through a changing urban route, with brief close-quarters fights, an elevated threat, and a short traversal or rescue beat. Let the player regain resources before the boss.
6. **The Invasion Carrier — multi-stage spectacle.** The carrier changes the battlefield through missile danger zones, shield windows, exposed systems, troop drops, and environmental destruction. Each phase changes the player's task and creates a new tactical problem. Squad-assisted opportunities should be earned through play, not automatic damage.
7. **Chapter Finale — release and reveal.** End the action with a clear victory condition and a cinematic reveal. Do not append an unnecessary final wave after the carrier objective is complete.

## Boss and elite combat variety

Every boss should have a unique combat grammar:
- Distinct attack cadence and telegraphs.
- A reason to move and reposition.
- At least one player skill test beyond dealing damage.
- Phase changes that add a mechanic or alter the arena.
- Clear punish windows for successful defense or target prioritization.
- No artificial health-bar refill to extend duration.

Boss-specific identities remain governed by the campaign and boss design documents. The Carrier should feel like a huge mobile weapons platform, not a humanoid boss with a large health bar. CHAOS commanders must retain their individual combat identities.

## Feedback and feel requirements

- Strong but responsive weapon impact, enemy hit reactions, stagger, and readable weak-point feedback.
- Distinct audio signatures for enemy roles and major threats.
- Camera effects used selectively; never obscure aiming or incoming attack cues.
- Clear hit confirmation without excessive screen clutter.
- Melee should feel weighty and useful, with meaningful interruption and counter opportunities.
- Dodge and block should have distinct tactical purposes; some heavy attacks must be avoided rather than blocked.
- Keep control response immediate. Avoid animation locks that remove agency except for deliberate, brief cinematic finishers.
- Use varied enemy barks and squad callouts without repeating the same line constantly.

## Implementation and test plan

1. Build a small enemy archetype framework with data-driven health, movement, attack range, damage, cooldown, role, and behavior configuration.
2. Implement and test three initial enemy roles: rifle pressure, flanker, and bulwark. Add suppressor only after the first three are readable and reliable.
3. Build one graybox arena that supports multiple routes, elevations, and cover positions.
4. Author three encounters in the same test space with different objectives and enemy compositions; verify they require different tactics.
5. Add squad combat support and callouts after basic enemy navigation and player combat are stable.
6. Prototype a lightweight encounter director with authored spawn points, role composition limits, and anti-repeat tracking.
7. Playtest with new and returning players. Track deaths, time spent stationary, time-to-kill, ammo starvation, unused mechanics, repeated attack patterns, and objective clarity.
8. Tune for excitement and clarity. A challenging encounter is successful when players understand why they won or lost and want to try again.

## Current implementation status

The repository currently contains a basic player combat foundation, a simple pursuing Supreme infantry class, and a one-shot objective trigger on the development branch. It does not yet contain the archetype framework, cover, squad AI, encounter director, enemy animation sets, finished weapons, or authored Chapter 1 arenas. The design above is a production target, not a claim that these systems are already playable.


## LETHAL starting Nuke Thermal weapons

LETHAL is armed from the opening playable sequence. Mike starts with a Nuke Thermal Assault Rifle and selectable Nuke Thermal Laser; teammates carry role-specific Nuke Thermal heavy, precision, support, or sidearm variants. The opening story establishes Captain Marshall's authorization for lethal force against confirmed Supreme invasion forces. Do not gate the first usable firearm behind a pickup. The laser must have a visibly distinct beam, impact, audio, and energy/heat feedback; the starting player prototype currently exposes a Blueprint firing event but still needs authored assets and a true beam implementation. Squad weapons must become functional through squad AI integration, not merely appear as props.


## Unlimited ammunition for LETHAL

Mike and all LETHAL squad members have unlimited ammunition throughout the campaign. Do not add ammo pickups, ammo-refill stations, reserve-ammo scarcity, or resupply objectives. Magazine reloads may remain as a combat rhythm mechanic, but they do not consume reserve ammunition. Squad AI can continue fighting without ammo depletion. Balance weapons through firing cadence, reload timing, heat/energy recovery, recoil, cooldowns, positioning, and enemy pressure.


## Vehicle-based combat and traversal variation

Vehicle sequences are a deliberate way to break up foot combat, not a replacement for it. Chapter 1 should include two distinct beats:

1. **Helicopter fire support:** LETHAL rides aboard a military helicopter while Mike actively fires from a side-door/designated seat at distant Supreme forces, dropships, and threats attacking the route. The player prioritizes targets and supports the aircraft/ground column. Use moving landmarks, altitude, smoke layers, collapsing structures, evasive maneuvers, and changing target distances to make this encounter unlike a normal street firefight. Keep it interactive and concise; avoid a long passive shooting gallery.
2. **Armored convoy through the city:** LETHAL rides in armored trucks through a contested urban route. The player fires from a passenger/mounted position where appropriate, handles ambushes and roadblocks, then dismounts when the route is blocked or a vehicle is disabled. Shift to on-foot combat and objective play so the sequence has a clear beginning, escalation, and resolution.

Later chapters may reuse helicopters and armored vehicles only with a different objective and tactical structure (e.g., extraction under pressure, convoy escort, pursuit, or rescue). Vary route geometry, target placement, squad roles, vehicle damage, and player agency. Vehicle transitions must preserve squad continuity and never trap the player in an unresponsive scripted sequence.

## Weapon discovery as campaign progression

Keep Mike's starting Nuke Thermal Assault Rifle and selectable Nuke Thermal Laser from the opening. Add new weapons through authored discoveries, captured enemy technology, resistance armories, and mission rewards. Discoveries expand the persistent selectable arsenal; they are not ammunition rewards. Mike and LETHAL retain unlimited ammunition for every acquired weapon. Balance each weapon through role, cadence, recoil, reload rhythm if used, heat/energy recovery, cooldown, range, and situational effectiveness. Avoid random loot clutter or upgrades that make earlier weapons obsolete. A new weapon should create a new tactical option, not simply higher damage.


## Combat feel: tactical cover shooting fused with visceral close-quarters action

The requested feel is a deliberate blend of two broad genre strengths: tense squad-based third-person firefights with meaningful cover and flanking, combined with intimate, weighty melee combat where every strike, block, dodge, and weapon impact feels physical. The game must remain original in its characters, animation language, arenas, UI, weapons, camera work, and encounter choreography; do not reproduce signature scenes, moves, assets, sounds, or proprietary designs from other games.

### Ranged combat and cover

- Use a responsive over-the-shoulder camera with clear aiming, shoulder swap, readable reticle, controlled recoil, and strong hit feedback.
- Build contextual cover around believable city and alien architecture: waist-high barriers, vehicle wrecks, concrete corners, pillars, damaged walls, and temporary deployable protection.
- Cover should support snap-to-cover or context-sensitive entry/exit, blind/aimed fire where appropriate, corner peeking, vaulting, quick repositioning, and deliberate flanking. Never glue Mike to cover or remove control for long periods.
- Enemies coordinate pressure: suppressors pin a position, flankers move to side lanes, melee attackers force the player out, and disruptors deny safe zones. Telegraph flanks and heavy attacks fairly.
- Make cover destructible or degradable in selected encounters. A collapsing barrier changes the tactical problem; it should not randomly kill the player without warning.
- Squadmates use complementary firing lanes and cover positions. Andre anchors/breaches, Marcello scouts and marks targets, Hank lays heavy support fire, Sofia uses precision/flanking, and Nora later provides Supreme tactical insight. Squad AI is not yet implemented.

### Close melee and weapon integration

- Seamlessly transition from ranged fire into close combat when enemies rush, the player closes distance, or a tactical opening appears. No forced mode switch.
- Core verbs: light/heavy attacks, directional or contextual combos, dodge, timed block/parry, counter, stagger, launcher/knockback, contextual finisher, and disengage back to firearms.
- Melee must work with the equipped weapon where appropriate: rifle-butt strikes, weapon-assisted heavy blows, energy-blade/thermal edge variants if authored, and close-range firearm follow-ups. Keep moves original and readable.
- Give each weapon class its own melee handling and weight. A heavy cannon should feel cumbersome but devastating; a compact sidearm allows fast evasive follow-ups; a precision rifle has a deliberate close-range strike.
- Enemies have distinct readable states: wind-up, active strike, recovery, stagger, guard, exposed weak point, and defeat. Strong enemies require timing, positioning, or team coordination rather than repeated button mashing.
- Defensive play is active: perfect-timing defense creates a short punish window; ordinary block reduces only appropriate attacks; unblockable/heavy attacks require a dodge or reposition. Show clear visual/audio cues.
- Finishers are brief, context-sensitive, interruptible only where appropriate, and never required to complete ordinary encounters. Avoid repetitive canned executions; vary by enemy state and available space.
- Preserve player agency and camera readability in crowded fights. Use cinematic camera emphasis sparingly so it never hides incoming threats.

### Encounter rhythm and hybrid arenas

Mix ranged lanes and melee pressure within the same encounter: a suppressor controls a long street, a flanker pushes around wreckage, and a melee elite forces Mike to leave cover. Later, break line of sight and let the player close distance for a counter or finish. Alternate this with deliberate close-quarters interiors, open vehicle/convoy battles, helicopter fire-support, and boss arenas. Do not make every fight a cover-shooting gallery or every fight a melee arena.

### First Chapter 1 combat tutorialization

1. Opening street: teach camera, aim, Nuke Thermal rifle fire, and movement under pressure.
2. First melee rush: a Supreme attacker closes distance, teaching dodge and a weapon-assisted strike.
3. Rally/rescue route: introduce cover, flanking, and a short reposition/vault opportunity.
4. LETHAL assembles: demonstrate squad crossfire and role-based support.
5. Mixed-lane defense: combine suppressive ranged enemies, a flanker, and a melee attacker; allow cover destruction to force movement.
6. Vehicle sequences: helicopter distant-target shooting and armored convoy passenger/mounted fire break up the foot-combat rhythm.
7. Carrier approach: combine ranged weak-point targeting with close-range infantry pressure and arena movement.

### Combat implementation and acceptance tests

- Implement a cover component/system with enter/exit, corner transitions, vaulting, aim/fire constraints, and navigation-aware squad cover selection.
- Implement a melee state/attack framework with hit windows, traces, hit reactions, stagger, block/parry timing, dodge invulnerability rules, counters, and weapon-specific strike profiles.
- Implement clear animation notify/state boundaries; never apply damage merely because an attack animation started.
- Validate controller and keyboard/mouse response, camera collision, target lock/soft aim if included, accessibility timing options, and crowded encounter readability.
- Test at least three hybrid encounters: cover-to-melee street fight, interior close-quarters breach, and mixed ranged/melee defense. Measure input latency, hit registration, camera obstruction, enemy telegraph fairness, animation interruption, and exploit loops.
- All items above are production requirements. The current source prototype has basic melee sweep and block/dodge foundations but no finished cover system, combo framework, parry/counter system, melee animation set, or integrated weapon-specific melee. These are not yet verified in Unreal Engine.


## Nuke Thermal Blade executions

Mike's signature close-quarters execution uses an integrated Nuke Thermal Blade. When a standard Supreme infantry soldier is weakened, within close range, and in front of Mike, the player can initiate a contextual execution. The authored move closes the gap, controls the target briefly, and finishes with a decisive cut that splits the alien soldier in half. Keep the presentation forceful and readable, with brief impact effects rather than prolonged gore.

### Gameplay rules
- Bind the dedicated `NukeThermalExecution` input action; it is separate from ordinary melee.
- The current player-source prototype searches a short forward pawn sweep and selects the nearest eligible `AOWSupremeInfantry` target.
- Eligibility is limited to enemies at or below 45% health by default. Range and threshold are tunable. This keeps the move from replacing ordinary combat or trivializing elite enemies.
- `OnNukeThermalBladeExecutionStarted(Target)` starts the authored player animation, camera emphasis, blade ignition, sound, and VFX.
- Call `CompleteNukeThermalBladeExecution()` from the blade-contact animation notify. It resolves the selected infantry target through `ExecuteNukeThermalBlade()`. Call `CancelNukeThermalBladeExecution()` if the montage is interrupted before contact.
- Enemy execution stops its AI, disables movement/collision, raises `OnNukeThermalBladeExecuted` for the authored reaction/effects, and schedules cleanup. The C++ prototype does not create a split mesh or dismemberment animation; those must be authored.
- Exclude bosses, Brood, CHAOS commanders, civilians, and non-infantry targets unless a future bespoke encounter explicitly supports a unique finisher.
- Executions are interruptible before the contact frame, briefly expose Mike to nearby threats, and grant no invulnerability by default.

### LETHAL squad use
The same Nuke Thermal Blade is part of every LETHAL member's close-combat identity. Andre favors forceful breacher executions, Marcello quick precision cuts, Hank a heavy mechanical follow-through, Sofia compact evasive takedowns, and Mike the signature frontline execution. Squad AI may trigger these only on eligible weakened infantry when the local situation is safe and no scripted objective interaction takes priority. Squad execution AI, character-specific animations, and reusable squad integration are future work; squad AI is not yet implemented.

### Production requirements
Create unique animation montages and blade socket/VFX/audio sets, target split presentation, camera treatment, input prompt, accessibility option to reduce camera shake, and cancel/recovery windows. Test eligibility, facing, occlusion, animation-notify timing, target cleanup, interruption, boss immunity, and squad AI selection. This is an original END OF WORLD mechanic, not a reproduction of another game's animation or assets.


## LETHAL expanded arsenal and weapon roles

Mike and every LETHAL member can use a broad arsenal, with weapon access expanded as the campaign progresses. Weapon discovery means acquiring a new weapon type and adding it to the persistent selectable arsenal—not collecting ammunition.

### Weapon families
- **Nuke Thermal Blade:** close-combat weapon and contextual execution system; not a ranged inventory slot.
- **Nuke Thermal Assault Rifle:** reliable all-purpose automatic rifle and starting primary.
- **Nuke Thermal Laser:** high-energy precision beam/shot weapon and starting secondary.
- **Shotgun:** devastating at close range, weaker at distance; rewards aggressive pushes and close-quarters breaches.
- **Sniper Rifle:** long-range precision, weak-point and priority-target weapon; slow cadence and high impact.
- **Automatic Machine Gun:** sustained suppressive fire, large firing lanes, slower handling and recoil control.
- **Grenades:** throwable area-denial/explosive equipment with clear throw arc, fuse, blast radius, and friendly-fire rules.
- **Missile Launcher:** heavy anti-armor and anti-structure weapon for carriers, vehicles, shielded units, and major threats; balance through reload/cooldown and handling, never ammunition scarcity.

### Campaign and squad rules
- Mike begins with the Nuke Thermal Assault Rifle, Nuke Thermal Laser, and Nuke Thermal Blade.
- Shotguns, sniper rifles, automatic machine guns, grenades, and missile launchers are introduced through story discoveries, recovered technology, mission rewards, or squad armory assignments.
- Once unlocked, each weapon is permanently available in the campaign arsenal and can be selected at appropriate weapon stations/loadout moments.
- **Unlimited ammunition remains a permanent rule for Mike and all LETHAL members.** Do not use ammo pickups, reserve-ammo depletion, or ammunition scarcity. Balance weapons through handling, range, recoil, firing cadence, reload animation time, heat/cooldown, blast risk, and tactical role.
- Grenades may use a short recharge/cooldown for encounter balance, not a finite ammo pickup economy.
- Explosives must communicate blast radius and friendly-fire risk. Missile impacts should have readable travel time, aim requirements, and strong impact feedback.

### Squad specialties and flexibility
- **Mike Fate:** adaptable frontline leader; can equip any unlocked weapon and use the Nuke Thermal Blade.
- **Andre Johnson:** favors shotgun, automatic machine gun, and missile launcher for breaching and heavy pressure; can still use other unlocked weapons.
- **Marcello Sanchez:** favors sniper rifle and precision Nuke Thermal weapons for target marking and elimination.
- **Hank Wilson:** favors automatic machine gun, missile launcher, and technical explosive support.
- **Sofia Bella:** favors sniper rifle, laser, and shotgun for precision and close-range transitions.
- Squad members are not permanently locked to one weapon class. Loadouts can be changed at mission preparation/armory points, and AI chooses context-appropriate weapons from its assigned loadout.
- Squad weapon selection, weapon discovery persistence, AI firing behavior, animation sets, and individual loadout UI remain future implementation.

### Implementation boundary
The current player C++ prototype adds weapon-type enumeration and a selectable unlock list. It starts with the two Nuke Thermal ranged weapons and exposes Blueprint events for weapon presentation, grenade throws, and missile launches. Shotgun uses multiple spread traces, sniper and machine gun have distinct damage profiles, and the machine gun repeats while fire is held. Grenade and missile projectile actors, impact explosions, visuals, sounds, meshes, animations, UI, persistent save integration, and LETHAL squad AI/loadouts still require implementation.


## Blood color and gore presentation

Follow `docs/GORE_AND_BLOOD_PRESENTATION_STANDARD.md` for all combat and cinematic damage feedback. Supreme biological enemies bleed green; Mike Fate, every LETHAL member, civilians, and other human characters bleed red. Armor-only hits, misses, robots, and machines produce no biological blood. Blood effects must be hit-location aware, brief/readable, and must not obscure aiming or attack telegraphs. Provide Full, Reduced, and Off presentation settings without changing gameplay or damage. Gore intensity is selective; extreme gore is not the default result of ordinary gunfire.


## Campaign-wide encounter identity matrix

Every chapter must have its own combat language. The examples below are encounter design targets; they are not claims that these fights are already implemented.

| Chapter | Distinct fight identity | Player decisions that drive the fight |
|---|---|---|
| 1 — The Day Earth Fell | Sudden urban invasion, rescue under pressure, shifting defense lanes, active helicopter support, armored convoy ambush, carrier set-piece | Move through collapsing streets, protect evacuation routes, reposition against flanks, choose firing lanes, interrupt carrier systems |
| 2 — The Colossus | Giant creature threat across a changing military perimeter | Read charge/leap tells, use safe zones, expose weak points, manage supporting infantry while relocating |
| 3 — War Machine | Adaptive autonomous weapons and factory machinery | Disable support systems, exploit production machinery, change weapon priorities as the machine changes modes |
| 4 — The Dreadnought | Vertical assault through an enormous moving warship | Fight between exposed exterior and enclosed interior spaces, interrupt troop deployment, traverse shifting ship sections |
| 5 — The Abomination | Pursuit and containment failure against an evolving hybrid | Read adaptation cues, use traps and containment systems, punish regeneration windows, avoid predictable attack loops |
| 6 — The Queen | Precision duel against Nora with mobility and command pressure | Learn her attack rhythm, defend and counter, exploit arena control gaps; story outcome remains her voluntary alliance |
| 7 — The Brute | Brood's weaponless physical assault with Sofia at risk | Avoid grabs and ground smashes, use spacing and destructible cover, create rescue windows without harming Sofia |
| 8 — The Warrior | Artemis's advanced ranged/close-combat combinations around temporal relay infrastructure | Disrupt relay support, read weapon transitions, reposition around changing security routes |
| 9 — The Torturer and The Executioner | Two separate boss encounters with different threat grammars | Hel and Cruel must have distinct attack language, arenas, counters and pacing; never combine them into one reskinned duel |
| 10 — Oblivion | Final multi-phase confrontation against a ruler with overwhelming technology and power | Survive escalating but readable arena changes, identify temporary vulnerabilities, coordinate story-earned opportunities |

### Encounter signature and anti-repeat tracking

When the encounter director is implemented, every authored encounter should expose a compact signature containing:
- Arena geometry family (street, interior, vertical, open perimeter, vehicle, ship, boss arena).
- Primary objective (survive, rescue, escort, defend, disable, traverse, duel, escape).
- Enemy role composition and approximate pressure distribution.
- Threat direction (front, crossfire, elevated, flank, rear, mixed).
- Major environmental mechanic (collapse, fire, electrical hazard, moving platform, machinery, vehicle, none).
- Player movement demand (hold, push, retreat, traverse, climb, vehicle, circle/duel).
- Squad contribution opportunity (suppress, flank, breach, precision mark, rescue, defend).

The director should compare recent signatures and reject near-identical combinations in adjacent encounters. It should vary at least two major dimensions before reusing a familiar pattern. Story-critical boss mechanics are authored and deterministic; anti-repeat logic must never randomize away canon events or boss identity.

### Dramatic pacing curve

A chapter's action should breathe:
1. **Hook:** a short, high-clarity encounter or threat reveal.
2. **Learn:** introduce one new enemy behavior or combat mechanic in a readable situation.
3. **Combine:** mix known roles and ask the player to prioritize threats.
4. **Complicate:** change the arena, objective, elevation or threat direction.
5. **Release:** offer traversal, rescue, dialogue, discovery or a short quiet beat.
6. **Payoff:** deliver a distinctive elite/boss/set-piece encounter that tests what the chapter taught.
7. **Aftermath:** give the player a clear victory state and a moment for character reaction; do not tack on filler waves.

Not every chapter needs all seven beats in strict order, but long stretches of uninterrupted identical combat are not acceptable.

### Encounter fairness and fun checklist

- A new enemy mechanic is first demonstrated with enough space and feedback to understand it.
- Every high-damage move has a recognizable tell, counterplay and recovery window.
- Enemy attacks do not silently hit from outside the camera without warning.
- Off-screen threats are signaled through teammate callouts, sound, indicators or visible movement.
- Reinforcements have authored arrival routes and do not spawn inside the player's immediate view.
- Combat objectives remain visible and understandable during explosions, smoke and effects.
- Player movement and camera control remain responsive; cinematic finishers are brief and deliberate.
- Enemy durability is tuned by role and vulnerability, not arbitrary damage sponges.
- Difficulty scales pressure and coordination without changing canon or making attacks unavoidable.
- Squadmates create useful opportunities but do not automatically win fights for the player.
- A retry should teach the player something; deterministic major encounter beats remain learnable.
- Mike and LETHAL retain unlimited ammunition. Do not use ammo starvation as a difficulty or pacing mechanic.

### Playtest measures

For each encounter, record completion rate, deaths/retries, encounter duration, time spent stationary, route diversity, enemy-role exposure, repeated signature similarity, attacks avoided/countered, squad actions used, objective failures, and player-reported excitement/clarity. A metric is a diagnostic, not a substitute for player feedback. Revise encounters that are technically beatable but feel confusing, passive, unfair or interchangeable.


## Implemented first-pass archetypes — 2026-12-05 source update

The current `AOWSupremeInfantry` source now exposes four combat roles:
- **Melee Assault:** direct pursuit and telegraphed close strike.
- **Ranged Suppressor:** maintains preferred distance and uses a line-of-sight gated attack.
- **Flanker:** faster lateral approach behavior that attempts to reach a side angle before striking.
- **Bulwark:** slower, tougher heavy infantry with a longer, more damaging telegraphed melee attack.

These are behavior prototypes using the shared infantry character class. They do not yet have unique meshes, armor silhouettes, locomotion sets, attack montages, shield mechanics, coordinated tactics, or bespoke audio/VFX. The Flanker needs NavMesh validation and tuning in an actual arena. The Bulwark is not yet a shield-bearing unit.


## Encounter director implementation update — authored signatures and readable arrivals

The first source implementation now records six authored dimensions per wave: arena family, objective, threat direction, hazard, movement demand and squad opportunity. Adjacent waves are compared; a Blueprint warning event fires when fewer than the configured minimum dimensions differ (default two). This warns content authors rather than silently changing or skipping story-authored encounters.

Each wave also passes through a telegraph phase before spawn. A Blueprint event receives the wave ID/index and configurable lead time (default 2.5 seconds) to present a dropship approach, breach warning, lights, audio cue or squad callout. This provides a clear presentation hook; the actual audiovisual telegraph must still be authored in Blueprint. Spawn transforms remain manually authored and must be placed outside immediate player view and inside valid navigation/spawn areas.

This is not yet a dynamic encounter selector, automatic spawn safety validator, or tested gameplay system. It is a controllable authored-wave foundation.


## Supreme infantry adaptive combat movement

Expanded `AOWSupremeInfantry` role behavior:
- **Melee Assault:** closes directly and only begins a strike when Mike is in range with a clear attack line.
- **Flanker:** uses a faster, shorter-windup attack rhythm and approaches through a role/instance-stable offset orbit rather than a direct straight-line rush.
- **Ranged Suppressor:** attempts to claim an available, threat-facing `AOWCoverPoint`, navigates to its protected offset, and attacks from a lateral peek trace origin. It abandons compromised cover or cover under close pressure. If no suitable cover exists, it maintains standoff distance and makes a lateral reposition when its attack lane is blocked.
- **Bulwark:** remains the slower, more durable, harder-hitting direct pressure archetype.

Movement requests are cached and only refreshed when the target/goal changes materially, reducing path resets from the 0.3-second behavior update. Attack telegraphs are not started through blocked lines of sight; the attack still rechecks line of sight at resolution, preserving dodge/cover counterplay. Cover occupancy is shared with LETHAL, so both sides cannot claim the same point simultaneously.

This pass does not add enemy attacks against LETHAL members: their damage/health response system is not yet implemented. It also does not add squad-level enemy coordination, suppression debuffs, dynamic destructible-cover sensing beyond the existing compromised flag, or authored flank/peek animations. Enemy cover behavior depends on correctly oriented cover points and a valid NavMesh.


## Expanded Supreme and alien creature enemy roster

Added Supreme infantry roles Shock Trooper, Sentinel and Warden. Shock Troopers use faster close-range pressure and a longer, readable heavy strike; Sentinels are slow long-range ranged-cover specialists; Wardens are very durable, slow frontline enforcers.

Added the `AOWAlienCreature` character base with Stalker (offset ambush), Pouncer (fast heavy approach), Spitter (ranged lane repositioning), Ravager (heavy brute) and Swarmer (fast, fragile individual) profiles. The class exposes Blueprint hooks for attack telegraphs/resolution, damage, defeat and Supreme-control state.

Generalized encounter spawn classes and living-enemy tracking from Supreme infantry to `ACharacter`, so authored waves can mix Supreme and creature Blueprint subclasses while retaining existing staggered spawn pacing, validation, spawn markers and completion polling.

The alien-control state is a lore-consistent authoring hook: susceptible alien creatures default to Supreme-controlled; humans remain outside this system. No human mind-control functionality is present. This pass does not yet include creature projectiles, pack coordination, attacks against LETHAL, production character assets, animations, VFX/audio or completed Blueprint enemy subclasses. No UE5.4 compile/editor/NavMesh/gameplay test has been run.
