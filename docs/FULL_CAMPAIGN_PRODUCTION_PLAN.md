# END OF WORLD — Full Campaign Production Plan

## Production objective

Build a complete, polished, single-player Windows PC third-person action shooter in Unreal Engine 5.4. The campaign contains ten chapters and preserves the established story canon. Chapter 1 is the first playable vertical slice, but all ten chapters are planned as one connected production rather than isolated prototypes.

## Production rules

- A feature is not complete because it is described, stubbed, or committed. Completion requires implementation, an appropriate test, and recorded evidence.
- Do not claim a playable build until the project compiles, launches, and the relevant mission can be completed in a packaged Windows build.
- Preserve campaign continuity: character motivations, reveals, locations, boss identities, and secret-knowledge boundaries must not drift.
- Keep combat varied and fair. Do not pad boss duration with health refills or make difficulty depend only on inflated health.
- Use modular environment kits and reusable gameplay systems, while giving each chapter a distinct visual identity and encounter rhythm.
- Protect performance with profiling on representative target hardware before locking final effects and world density.

## Campaign canon guardrails

- Official game title: END OF WORLD. Chapter 1 is The Day Earth Fell.
- Mike Fate leads LETHAL. Captain Marshall directs the human resistance.
- Nora is the only CHAOS commander captured; after her confrontation with Mike, she voluntarily allies with LETHAL.
- Brood, Artemis, Hel, and Cruel are not captured.
- Todd Lightfeld alone knows Project HUMAN EVOLUTION and his secret plans involving GENESIS. Mike, Marshall, every LETHAL member, and Nora remain unaware through the campaign and ending.
- Nora's knowledge is limited to Supreme history, the future timeline the Supremes witnessed, Oblivion, Pinnacle, the other Supreme rulers, and the anti-GENESIS threat.
- Oblivion is one of many Supreme rulers, not the sole ruler. The First One predates and stands above the other rulers. SHE is his female counterpart/companion.
- Pinnacle is the Supreme homeworld/capital, 100 times Earth's size, and its gravitational role is essential to cosmic equilibrium.
- The Supremes are ancient humanoids, not monstrous by default; they are vastly superior to humanity but nearly immortal, not invincible.

## Long-range series canon: GENESIS betrayal after Part 3

The future series arc is maintained in `docs/LONG_RANGE_SERIES_ARC_GENESIS_BETRAYAL.md`. The key rule is that GENESIS eventually betrays Todd Lightfeld and secretly develops a superhuman android intended to help it take control of the universe, but this truth is discovered only **after Part 3**. Parts 1–3 must not disclose the betrayal, android project, or GENESIS's universe-takeover agenda. Any foreshadowing must remain ambiguous and have plausible alternative interpretations.

This future twist does not change the current ten-chapter campaign or its ending. The Supremes remain genuine antagonists. Todd's secret Project HUMAN EVOLUTION remains separate from GENESIS's android project unless a future installment explicitly connects them. Mike, Marshall, LETHAL, and Nora remain unaware of Todd's secret plans through the current campaign and ending. Do not make Nora or the Supreme rulers secretly aware of GENESIS's future betrayal without a separately approved story development.

## Ten-chapter campaign

### 1. The Day Earth Fell

**Purpose:** Establish Mike, LETHAL, the invasion, and the human cost. The player survives the opening attack, rescues civilians, assembles the squad, holds an evacuation position, reaches Marshall, and confronts the Supreme Invasion Carrier.

**Playable beats:** Invasion Begins; Rally the Survivors; LETHAL Assembles; Hold the Line; Reach Marshall; The Invasion Carrier; Chapter Finale.

**Encounter identities:** immediate survival under collapsing infrastructure; moving rescue through connected streets and interiors; coordinated squad firefight; defense with shifting attack lanes; mobile push through a command zone; multi-stage carrier spectacle with missile danger zones, shield windows, exposed systems, troop deployments, and evolving cover.

**Environment:** recognizable contemporary urban district, emergency response, abandoned vehicles, damaged storefronts, broken utilities, smoke, distant craft, visible troop drops, and causally consistent destruction.

**Exit condition:** Carrier deployment capability is stopped and the invasion is revealed to be much larger. The carrier encounter must reach its target duration through mechanics and phase variety, not artificial health resets.

### 2. The Colossus

**Purpose:** Show that the invasion includes enormous biological weapons and that Earth was deliberately selected.

**Mission flow:** Reach a besieged military defensive line; traverse a damaged industrial/perimeter district; evacuate trapped personnel; identify the creature's behavior; coordinate attacks on exposed weak points; survive its arena-changing attacks; defeat it and recover evidence that Earth was specifically targeted.

**Combat identity:** large-scale threat reading, weak-point exposure, traversal between safe zones, suppression of supporting infantry, and environmental hazards. The creature changes the arena and attack pattern as its systems are damaged.

**Environment:** military perimeter, industrial outskirts, damaged overpasses, defensive emplacements, creature-scale destruction, and a distinct final arena.

### 3. War Machine

**Purpose:** Infiltrate a weapons facility, uncover autonomous Supreme combat technology searching for something, and deliver a major story reversal through Brood's ambush and Sofia's kidnapping.

**Mission flow:** Enter through a contested service route; disable security and power subsystems; move through manufacturing and test areas; fight adaptive autonomous machines; use facility machinery and power routing; confront the Supreme War Machine; recover evidence of its search directive. During the mission's late-stage transition, Brood ambushes LETHAL, breaks their formation, and kidnaps Sofia. The squad cannot safely pursue without risking a total wipeout and the destruction of the facility. Brood escapes with her; Mike commits to bringing her home.

**Squad continuity:** Sofia is physically absent from active squad gameplay after the Chapter 3 kidnapping until she is rescued in Chapter 7. The game must show her captivity in story scenes and maintain contact/trace clues where narratively plausible. The other LETHAL members remain physically with Mike and actively support him.

**Captivity cinematic:** After the kidnapping, include a cinematic in which Brood interrogates Sofia about GENESIS with Oblivion physically present. Sofia does not know GENESIS's location and refuses to cooperate. Oblivion recognizes that she is not the source of the information, orders Brood to keep her alive, and intends to use Mike's rescue attempt to learn more. The scene must not reveal Todd Lightfeld's secret Project HUMAN EVOLUTION or give Sofia knowledge she does not possess.

**Combat identity:** machine enemy coordination, target prioritization, weak components, changing weapon modes, environmental machinery, and mixed-range engagements. Smaller machines support and alter the main machine's behavior.

**Environment:** high-security weapons complex, fabrication floor, test chambers, power core, maintenance tunnels, and machine assembly spaces.

### 4. The Dreadnought

**Purpose:** Strike a huge aerial warship and move the resistance closer to Supreme command intelligence.

**Mission flow:** Assemble at an assault staging point; advance under aerial pressure; disable deployment systems; board the warship; fight through troop bays and control spaces; sabotage critical systems; escape amid a changing ship environment; recover intelligence pointing toward Supreme command.

**Combat identity:** vertical traversal, exposed and enclosed combat, timed movement between ship sections, troop deployment disruption, and moving-platform/set-piece encounters.

**Environment:** military staging ground, dropship insertion zone, enormous alien warship interior, deployment hangars, command spine, and escape route.

### 5. The Abomination

**Purpose:** Discover a hidden Supreme experimentation complex and confront an engineered hybrid.

**Mission flow:** Trace a signal to a concealed facility; investigate containment and research spaces; discover evidence of Supreme experimentation; survive containment failures; track the escaped hybrid through connected zones; fight the Abomination as it adapts and regenerates; reveal how the experiments support the invasion plan.

**Combat identity:** changing attack patterns, readable regeneration windows, environmental traps, pursuit pressure, and counterplay based on observing behavior rather than simply increasing damage.

**Environment:** concealed research complex, containment sectors, laboratories, specimen chambers, damaged service infrastructure, and a distinct containment arena.

### 6. The Queen

**Purpose:** Confront Nora and reveal the Supremes' fear of a possible future in which humanity evolves into a superhuman civilization.

**Mission flow:** Follow evidence of a CHAOS operation; enter a controlled alien stronghold; fight through defenses; confront Nora in a multi-phase battle; use dialogue and combat pauses to establish her perspective; Nora is the only CHAOS commander captured; her conversations with Mike lead to a voluntary alliance with LETHAL.

**Combat identity:** precision, mobility, command of the arena, and deliberate tests of the player's defensive and offensive timing. Her defeat must not be portrayed as capture by force; her later alliance is voluntary.

**Canon boundary:** Nora does not learn Todd's Project HUMAN EVOLUTION or secret GENESIS plans. Her knowledge is confined to established Supreme history, the witnessed future timeline, Oblivion, Pinnacle, other rulers, and the anti-GENESIS threat.

### 7. The Brute

**Purpose:** Face Brood, THE BRUTE, rescue Sofia, and demonstrate overwhelming physical force within a readable boss fight.

**Mission flow:** Track Brood's destruction trail and follow evidence of Sofia's captivity; cross a battered stronghold; locate Sofia restrained in the boss arena; fight Brood through escalating close-range phases while protecting her from collateral attacks; use coordinated squad actions to create safe rescue windows; defeat Brood; then visibly free Sofia and reunite the full squad. Brood is defeated but never captured. The battlefield conversation follows the rescue.

**Sofia rescue rules:** Sofia is not a passive prop or a source of unavoidable damage. Her restraints, position, and danger state are clearly communicated. The player can interrupt selected attacks aimed toward her by exploiting boss telegraphs and team support mechanics. Rescue is completed only after Brood's defeat, through a visible playable/cinematic interaction. Do not let the boss fight accidentally kill Sofia or create an unwinnable state.

**Combat identity:** fists, grabs, charges, ground smashes, environmental destruction, and close-range positional counterplay. Brood uses no weapons and is not captured.

### 8. The Warrior

**Purpose:** Face Artemis and uncover strategic clues, temporal relays, and routes toward Pinnacle and GENESIS.

**Mission flow:** Infiltrate a temporal relay installation; navigate changing security routes; disable relay support; confront Artemis; survive advanced weapon and close-combat combinations; use relay information to establish the next campaign direction.

**Combat identity:** tactical ranged pressure mixed with advanced close combat, controlled arena transitions, and punish windows earned by reading attack sequences. Artemis is not captured.

### 9. The Torturer and The Executioner

**Purpose:** Defeat Hel and Cruel in separate boss encounters and expose more of Oblivion's strategy.

**Mission flow:** Enter a Supreme control/operations complex; confront Hel in his own arena; pursue the revealed information about Pinnacle's gravitational role and hints of Oblivion's GENESIS plan; transition to a separate Cruel encounter; defeat Cruel and uncover the final strategic threat.

**Combat identity:** Hel uses deliberate intimidation, traps, precision attacks, and arena control. Cruel uses aggressive pursuit, pressure, and a distinct attack language. They are separate fights, neither is captured.

**Canon boundary:** Hel may reveal Pinnacle's importance and hint at Oblivion's GENESIS plan, but no character may expose Todd's secret HUMAN EVOLUTION project.

### 10. Oblivion

**Purpose:** Deliver the campaign's major confrontation and reveal that the conflict extends far beyond the current invasion.

**Mission flow:** Enter the final Supreme stronghold; face Oblivion across three distinct stages; use GENESIS as a central element of survival and counterplay; defeat Oblivion, who escapes with survivors; deliver his vow to return stronger and reveal the existence of many Supreme rulers and a secret weapon intended to counter GENESIS; Nora reveals the First One and warns that Earth has seen only a fraction of what is coming.

**Combat identity:** at least 15 minutes of active boss gameplay across three mechanically distinct stages. Each stage must introduce new threats, arena changes, and counter opportunities; no health-bar refill padding.

**Ending guardrail:** Todd's HUMAN EVOLUTION project and secret GENESIS plans remain undisclosed. LETHAL and Nora remain unaware. The First One is revealed as the first Supreme, older and physically larger than all other rulers; SHE is his female counterpart/companion.


### Dialogue tone and mature language

The campaign uses a mature, hard-edged action tone. LETHAL, Marshall, Nora, the Supremes, and civilians may use natural profanity when fear, anger, pain, shock, dark humor, or battlefield pressure makes it believable. Profanity intensity is character-specific: Andre is the most openly blunt; Mike uses it selectively under pressure; Hank uses frustrated technical sarcasm; Sofia is direct; Marcello is restrained; Marshall is usually disciplined; Nora begins formal and gradually loosens; the villains use distinct forms of contempt and menace. Do not force profanity into every line, and never obscure tactical callouts, objectives, or story clarity. Avoid slurs and identity-based insults. The detailed voice rules and revised sample lines are maintained in `docs/LETHAL_DIALOGUE_AND_SQUAD_SUPPORT.md`.

## Shared gameplay and technical systems

### Player combat

- Third-person movement, camera, aiming, sprint, dodge, block, counter, melee combos, ranged weapons, reload, weapon switching, hit reactions, stagger, finishers, and contextual traversal.
- Weapon inventory with distinct weapon assets, animations, recoil, audio, ammunition, reload rules, and upgrade data; the current two-profile toggle is only a prototype.
- Consistent combat readability: telegraphs, impact feedback, hit reactions, damage direction, target priority, and clear counter opportunities.

### Enemy and encounter framework

- Data-driven enemy archetypes: rifle pressure, suppressor, flanker, bulwark, skirmisher, disruptor, heavy gunner, commander/support, engineered creature, and elite hunter.
- Each archetype needs a distinct silhouette, movement, weapon/attack pattern, telegraph, vulnerability, and tactical role.
- Encounter Director selects authored encounter templates and spawn points, tracks recent role/pattern use, respects threat budgets, telegraphs reinforcements, and avoids spawning enemies unfairly in view or behind the player.
- Difficulty tuning emphasizes positioning, threat combinations, objectives, and timing rather than inflated health.

### LETHAL squad framework

- Follow/formation, navigation recovery, combat roles, target selection, cover use, suppression, revive/downed behavior where appropriate, command callouts, and player-issued tactical orders.
- Each squad member must retain a distinct gameplay contribution and personality. Squad AI must not obstruct player movement or steal control from the player.

### Mission, save, and presentation framework

- Data-driven mission and objective state, objective triggers, checkpoints, save/load, chapter selection/unlock rules, mission restart, and reliable transition handling.
- Dialogue/cinematic sequencing with subtitle support, skip rules, camera staging, audio cues, and continuity checks.
- HUD for health, ammo, squad status, objective, interaction prompts, boss phase/weak-point feedback, and accessibility settings.

### World and presentation

- Modular environment kits with intact/damaged/destroyed variants, material instances, decals, debris, and controlled destruction.
- Niagara effects for smoke, dust, fire, sparks, alien energy, impacts, and explosions; audio layers for ambience, combat, VO, weapons, creatures, and cinematic events.
- Distinct lighting, architecture, palette, atmosphere, and navigation language per chapter while maintaining coherent world geography.
- Performance budgets, scalable settings, LOD/HLOD/instancing, streaming, memory profiling, and packaged-build tests.

## Production gates

### Gate 0 — Project integrity

- Confirm the Unreal Engine version and required plugins.
- Compile Development Editor and Development Game targets.
- Resolve UHT/reflection, module, include, and linker errors.
- Launch the editor and run a minimal test map.
- Record exact build steps and test results.

### Gate 1 — Chapter 1 vertical slice

- Complete a contiguous playable segment with Mike movement, core combat, one enemy role, one squad interaction, one objective, one checkpoint, and a representative city block.
- Add graybox collision, navigation, cover, spawn points, and mission flow.
- Verify restart and save behavior; profile a representative combat encounter.

### Gate 2 — Chapter 1 complete

- Implement the full Chapter 1 mission chain and Invasion Carrier mechanics.
- Integrate LETHAL support, cinematics, dialogue, audio, effects, HUD, and accessibility.
- Playtest from opening to ending; remove progression blockers; package and verify a Windows build.

### Gate 3 — Reusable campaign framework

- Stabilize data-driven chapter/mission flow, enemy archetypes, encounter director, squad AI, boss framework, save system, dialogue/cinematic framework, and content validation.
- Build representative boss and environment prototypes before scaling production to all chapters.

### Gate 4 — Chapters 2–5

- Deliver each chapter as a playable mission sequence with its unique environment, combat identity, mini-boss mechanics, narrative beats, and tested progression.

### Gate 5 — Chapters 6–9

- Deliver Nora, Brood, Artemis, Hel, and Cruel encounters with their canon-specific outcomes and dialogue boundaries.
- Verify Nora's voluntary alliance and that no forbidden secret is revealed.

### Gate 6 — Chapter 10 and campaign completion

- Deliver the three-stage Oblivion encounter, escape, ending cinematics, First One reveal, and sequel hook.
- Verify all campaign flags, save migration, chapter transitions, and secret-knowledge boundaries.

### Gate 7 — Release candidate

- Full campaign playthroughs on packaged Windows builds.
- Fix critical/high defects, softlocks, crashes, save corruption, progression breaks, audio/subtitle issues, and performance bottlenecks.
- Validate input remapping, accessibility, graphics scalability, controller support if included, and recovery after interruption.
- Only then call the campaign complete.

## Current verified status (2026-12-05)

- The repository contains a UE5.4 C++ starter project and source foundations for Mike's movement/combat, basic Supreme infantry, an objective trigger, and a modular city layout generator.
- Combat variety and photorealistic environment requirements are documented.
- The C++ project has not been compiled or run in Unreal Editor.
- No finished playable chapter, authored campaign maps, production character/weapon assets, animation sets, squad AI, complete mission/save/HUD systems, boss fights, cinematics, or packaged Windows build have been verified.
- This plan is the campaign production blueprint, not evidence that the chapters are already implemented.

## Immediate next work

1. Establish a reproducible UE5.4 compile and editor-launch baseline.
2. Build a graybox Chapter 1 city block using placeholder meshes and verify generator behavior in-editor.
3. Implement a data-driven mission/objective manager and checkpoint/save foundation.
4. Expand combat into testable enemy roles and a basic LETHAL squad support loop.
5. Build the first contiguous playable Chapter 1 segment before expanding content breadth.

## Starting Nuke Thermal arsenal — Chapter 1 onward

LETHAL begins the game already equipped with its Nuke Thermal weapons. This is starting equipment, not a later unlock. The opening invasion sequence establishes that the threat has escalated beyond conventional law-enforcement or crowd-control responses; Captain Marshall authorizes lethal engagement against confirmed hostile Supreme forces. The player must have a functioning firearm from the first playable combat beat.

### Standard starting loadouts
- **Mike Fate:** Nuke Thermal Assault Rifle as primary; Nuke Thermal Laser as selectable secondary. Both are available from the opening mission. The rifle is the versatile rapid-fire option; the laser is a precise, high-impact beam weapon with a distinct firing sound, beam visual, impact effect, and heat/energy feedback once the weapon framework supports it.
- **Andre Johnson:** heavy Nuke Thermal rotary cannon or assault cannon for frontline suppression and breaching; compact thermal sidearm as backup.
- **Marcello Sanchez:** precision Nuke Thermal marksman rifle and compact thermal sidearm, supporting target marking and controlled long-range fire.
- **Hank Wilson:** heavy Nuke Thermal support gun and a specialized thermal launcher for armored targets and machinery; he supplies technical and tactical support, not ammunition resupply.
- **Sofia Bella:** Nuke Thermal precision rifle and compact laser sidearm, supporting stealth, overwatch, and weak-point shots.
- **Captain Marshall:** command-grade Nuke Thermal rifle for forward command scenes; his primary role remains command and coordination.

The team carries this arsenal at the start of Chapter 1 and retains it across the campaign, with upgrades, variants, and mission-specific equipment earned later. Do not make the player complete an unarmed tutorial or wait for a pickup before the first hostile encounter. The first combat beat teaches the rifle; the laser is introduced as an immediately available weapon switch. Squad weapons must be visible on character models and used by squad AI when those systems are implemented.

### Weapon identity and presentation
Nuke Thermal is the LETHAL weapons platform designation. Its firearms use a fictional high-energy thermal discharge, with clear differences between ballistic-feeling rapid pulses, precision beams, heavy sustained fire, and explosive anti-armor output. Avoid presenting these as real-world nuclear devices. Every weapon needs readable muzzle/beam effects, impact response, heat glow, audio signature, recoil/handling, ammo or energy feedback, and enemy reaction. The laser should read unmistakably as a coherent energy beam rather than a conventional bullet tracer.

### Implementation status
The player C++ prototype now identifies its two selectable firing profiles as the Nuke Thermal Assault Rifle and Nuke Thermal Laser and exposes a Blueprint event after each shot so weapon-specific beam/muzzle/impact presentation can be authored. The underlying prototype still uses a line trace for both profiles; it does not yet provide a true continuous laser, weapon meshes, animations, VFX, audio, heat management, or squadmate weapon AI. Those remain required production work and must be tested in Unreal Engine before being marked complete.


## Unlimited ammunition rule

Mike and every LETHAL teammate have unlimited ammunition for the entire campaign. There are no ammunition pickups, reserve-ammo limits, supply-crate refills, or resupply objectives. The player may still reload a magazine for weapon rhythm and tactical pacing; reloading simply restores the magazine and never consumes reserve ammunition. If a magazine reaches zero, firing initiates the normal reload rather than leaving the player without ammunition. Squad AI never stops firing because an ammunition pool is depleted. Weapon balance comes from firing cadence, reload duration, heat/energy recovery where designed, recoil, cooldowns, positioning, and enemy pressure—not scarcity of ammunition.


## Weapon discovery and expanded arsenal

The starting Nuke Thermal Assault Rifle and selectable Nuke Thermal Laser remain available from the opening. As the campaign progresses, Mike can discover, recover, or be issued additional weapons from resistance caches, captured Supreme equipment, mission rewards, and specialist armories. A discovered weapon is added to the persistent campaign arsenal and remains selectable in later missions unless a story beat explicitly requires a temporary loadout. Discoveries should be introduced through authored gameplay moments and optional exploration, not random loot spam. Weapon families may include a high-impact thermal shotgun, precision rail/beam rifle, heavy rotary cannon, anti-armor launcher, and specialized energy weapons; each must have a distinct combat role, handling, visual language, and counterplay. The exact weapon roster is subject to implementation and balance testing.

All acquired weapons follow the unlimited-ammunition rule for Mike and LETHAL: no ammo pickups, reserve-ammo depletion, or resupply chores. Weapon identity and balance come from fire cadence, reload rhythm where applicable, heat/energy limits, cooldowns, recoil, handling, and tactical role. Weapon pickups unlock weapons, not ammunition.

## Helicopter and armored-truck set pieces

Use authored vehicle sequences to vary the campaign's combat grammar and make the invasion feel like a large-scale urban war. These are planned gameplay/cinematic set pieces, not yet implemented.

- **Chapter 1 helicopter fire-support sequence:** after the invasion has escalated and LETHAL has assembled, the team boards a military transport/attack helicopter. Mike and available LETHAL members are visibly aboard, secured at open side doors or designated firing positions, and engage distant Supreme infantry, dropships, and ground threats with their Nuke Thermal weapons while the pilot navigates a dangerous route through the city. Include readable target callouts, moving aerial perspective, distant tracer/energy exchanges, debris and smoke, and short periods of incoming fire or evasive flight. Keep the sequence interactive: the player aims and fires at priority threats and protects the aircraft/ground units. Do not turn it into an extended passive cutscene. The helicopter is a transport/fire-support platform; Mike is not required to pilot it.
- **Chapter 1 armored convoy push:** LETHAL uses armored military trucks through several contested city streets to reach a resistance position or Marshall's command point. Include a playable mounted-fire or passenger-fire segment, enemy roadblocks, Supreme ambushes from side streets/rooftops, a damaged vehicle forcing a dismount, and a transition into on-foot combat. Show the whole squad in the convoy and preserve their presence/continuity.
- **Later campaign returns:** use helicopters for insertion, extraction, escort, or aerial support only when the mission's tactical purpose differs; use armored trucks for convoy defense, urban pursuit, evacuation escort, and mobile resupply of equipment (never ammunition). Avoid repeating the same route, camera, enemy pattern, or objective.
- **Vehicle gameplay standards:** vehicles need authored paths or controlled player-facing movement, collision and damage states, clear fail/recovery conditions, camera/aim controls, accessible input, and transitions that do not strand squad members. If full driving is included, make it a deliberate, tested gameplay system; otherwise keep Mike as a passenger/gunner and clearly communicate the vehicle's scripted route. No fake steering controls.
- **Production requirements:** graybox the helicopter and armored-truck sequences first; then add vehicle meshes, cockpit/cabin and squad seating, animations/IK, mounted weapon sockets where used, Niagara effects, audio, destruction, camera work, enemy choreography, and mission scripting. Test player aim, hit registration, squad visibility, vehicle collision, route completion, checkpoint/restart, and performance in Unreal Editor and packaged Windows builds.


## Combat direction: cover-based firefights and visceral melee

END OF WORLD should combine tactical third-person cover shooting, squad positioning, enemy flanking, and readable ranged pressure with close, weighty melee action. The player can move fluidly between firearms and melee rather than choosing separate combat modes. Core melee verbs include light/heavy attacks, weapon-assisted strikes, combos, dodge, timed block/parry, counter, stagger, knockback, and contextual finishers. Cover supports snap/contextual entry, corner peeking, aimed/blind fire where appropriate, vaulting, quick exits, and flanking; it must preserve player agency. Enemies force movement through suppressive fire, flanks, melee rushes, and telegraphed heavy attacks. Squadmates use distinct support roles and cover positions. Combat identity must remain original: do not copy specific proprietary moves, animations, scenes, UI, assets, sounds, or encounter layouts from existing games.

Chapter 1 should teach this progressively: rifle combat in the opening, a melee rush and weapon-assisted strike, cover and flanking during civilian rescue, LETHAL squad crossfire, a mixed ranged/melee defense, then the planned helicopter and armored convoy sequences, and finally a carrier approach combining ranged weak-point attacks with close infantry pressure. Full implementation requires a cover system, animation-driven melee hit windows, combo/state framework, parry/counter timing, hit reactions, camera/readability tuning, squad cover AI, and playtested hybrid encounters. Existing prototype melee/block/dodge code is only a foundation, not a finished combat system.


## Cinematic storytelling integration

The ten-chapter cinematic slate, character-arc progression, reveal pacing, optional squad conversations, environmental narrative threads, accessibility/pacing rules, and production checklist are maintained in `docs/CINEMATIC_STORYTELLING_PLAN.md`. Each chapter now has planned major story scenes and aftermath beats. Chapter 1 is the first cinematic implementation target. These are authored narrative plans, not completed Sequencer scenes, voice recordings, animation, or in-game cinematics.
