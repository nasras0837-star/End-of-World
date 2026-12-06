# Chapter 1 — The Day Earth Fell

## Chapter objective

Introduce Mike Fate, the Supreme invasion, and the LETHAL team. Take the player from the first moments of the attack through a desperate civilian evacuation and a major battle against a Supreme Invasion Carrier.

## Mission sequence

### 1. The Invasion Begins
Opening cinematic establishes the attack on Earth and introduces Mike Fate. Transition directly into player control.

### 2. Rally the Survivors
Fight through a devastated urban district, protect civilians, and reach the evacuation zone. Teach movement, camera, aiming, firing, and basic enemy engagement.

### 3. LETHAL Assembles
Bring Andre Johnson (THE TANK), Marcello Sanchez (THE HUNTER), Hank Wilson (THE MACHINE), and Sofia Bella (THE SHADOW) into the mission. Introduce squad presence, tactical callouts, and combat roles.

### 4. Hold the Line
Defend the evacuation point against escalating Supreme infantry attacks. The defense objective requires 90 seconds of uncontested corridor control; registered hostiles inside the defense perimeter pause progress until LETHAL clears them. Introduce cover, flanking pressure, autonomous squad support, unlimited-ammunition combat, and objective defense. Enemy waves, escalation timing, and visible evacuation consequences must be authored and playtested.

### 5. Reach Marshall
Push toward the military command position. Captain Marshall provides mission intelligence and directs the next operation.

### 6. The Invasion Carrier
Confront a massive Supreme UFO carrier. The encounter must use distinct mechanics and escalating phases rather than artificial health-bar refills:
- Missile barrages and readable danger zones.
- Shielded attack windows and exposed weak points.
- Troop deployment that changes battlefield pressure.
- Environmental destruction and shifting cover.
- Squad-assisted opportunities to disable carrier systems.

Target at least 10 minutes of active boss gameplay after tuning and playtesting.

### 7. Chapter Finale
Disable or destroy the carrier's deployment systems. Deliver a cinematic reveal that the carrier is only one element of a much larger invasion.

## Encounter variety requirements

Chapter 1 must avoid repetitive enemy waves. Each mission beat has a different combat identity: survival under sudden attack, a moving civilian rescue, a squad-coordinated firefight, a defense with shifting attack lanes, a mobile push through varied spaces, and a multi-phase carrier set piece. Enemy roles should combine in small readable groups and force the player to reposition, prioritize threats, protect objectives, and exploit openings. Use environmental destruction and changing routes where they serve the fight. Telegraph reinforcements and hazards; never spawn threats unfairly behind the player. The full encounter rhythm and enemy-role framework are specified in `COMBAT_VARIETY_AND_ENCOUNTER_DIRECTOR.md`.


## Environmental realism requirements

Chapter 1's city must look like a believable contemporary Earth location transformed by an active alien invasion. Use recognizable architecture and infrastructure, coherent destruction, distant invasion craft, visible troop deployments, layered smoke and dust, emergency response details, physically grounded lighting, and environmental storytelling. Destruction must have causes and spatial continuity; combat lanes, enemies, cover, and objectives must remain readable. The full visual target, Unreal Engine production guidance, and acceptance checklist are in `PHOTOREALISTIC_ENVIRONMENT_ART_DIRECTION.md`.

## Required gameplay systems

- Third-person movement, aiming, shooting, reloading, and weapon switching.
- Melee combos, dodge, block, and counterattacks.
- Traversal between cover and combat positions; cover-based firing and blind-fire only after dedicated implementation and testing.
- Enemy infantry archetypes with readable combat behaviors.
- LETHAL squad follow, formation, combat support, and basic tactical responses.
- Health, weapon switching, objectives, checkpoints, and save progress. Mike and every LETHAL member have unlimited ammunition; do not create ammo pickups, scarcity, or empty-magazine gating.
- Dialogue, cinematic transitions, and mission progression.
- Carrier boss phases with changing attacks, hazards, weak points, and squad interaction.

## Production order

1. Graybox the city and validate player movement.
2. Implement and test the combat foundation.
3. Add enemy AI and squad support.
4. Add objectives, HUD, checkpoints, and mission flow.
5. Build the carrier encounter.
6. Integrate cinematics, dialogue, audio, VFX, and polish.
7. Complete a full playthrough and verify a packaged Windows build.

## Acceptance criteria

Chapter 1 is not complete until a player can launch the Windows build, play from the opening through the finale without developer intervention, complete all objectives, defeat the carrier through its intended mechanics, and reach the chapter-ending cinematic. Critical progression blockers must be resolved.

## Chapter 1 expanded production beats

The full chapter should include the interactive helicopter fire-support sequence and armored-truck convoy sequence in addition to the opening mission beats. The helicopter section is active player-controlled gunnery with LETHAL aboard, target priorities and readable incoming threats. The convoy is a moving combat sequence with ambushes, roadblocks and a damaged-vehicle dismount back into on-foot combat. Neither is a passive cutscene.

The Chapter 1 greybox arena uses three staggered lanes, crossing barriers, an elevated flank route, and named enemy approach/objective markers. Named spawn markers can now be referenced by encounter-wave spawn entries through the Encounter Director. The director also exposes each wave's configured squad opportunity to Blueprint. Level designers must still assign the arena actor, marker names, encounter waves, and actual squad responses.

## Canonical continuity
- Mike and all LETHAL members have unlimited ammunition. Weapons may have cadence, reload animation for presentation if desired, heat or cooldown, recoil and blast-risk balancing, but no ammunition depletion or ammo pickups.
- The opening GENESIS introduction, Todd's ancient Supreme discovery, his public cover story and the three-year time jump precede the invasion.
- Todd alone knows Project HUMAN EVOLUTION and his secret GENESIS plans. Mike, Marshall, every LETHAL member and Nora remain unaware through the campaign ending.
- Chapter 1 does not reveal GENESIS's future betrayal or android project; those revelations are reserved for after Part 3.

## Chapter identity lock — first-contact urban invasion

**Environment signature:** recognizable contemporary North American streets, residential/commercial blocks, transit interiors, emergency rally point, highway convoy and open skyline. Use real-world asphalt, concrete, glass, brick, road markings, emergency vehicles and civilian traces, progressively transformed by invasion damage.

**Enemy signature:** baseline Supreme infantry roles, first-contact scout/interceptor drones, visible dropship deployment and the Invasion Carrier. Keep this chapter's enemy vocabulary readable and introductory; do not flood the opening with every later elite, creature or war-machine archetype.

**Do not repeat:** this is the only chapter whose core identity is the sudden invasion of an ordinary modern city and its civilian evacuation. Its carrier finale is a flying weapons-platform encounter, not a biological or humanoid duel.



## Story-purpose objective lock — no filler tasks

Every Chapter 1 objective must create a direct cause for the next beat. The detailed ten-chapter standard is in STORY_DRIVEN_OBJECTIVE_DESIGN_BIBLE.md.

| Objective | Why Mike must do it | What changes when it succeeds |
|---|---|---|
| Survive the first strike | The invasion has cut off the street and civilians are trapped nearby | Mike reaches survivors and the player understands the immediate human cost |
| Open the blocked street | Civilians cannot reach the transit shelter through the damaged route | A traversable evacuation lane opens; obstacles are visibly cleared or bypassed |
| Reach the transit shelter | Survivors have taken cover inside the station | Mike reaches the people who need help; station geography becomes part of the rescue |
| Evacuate trapped civilians | The platform is exposed to advancing Supreme units | Identifiable survivors move to extraction; completion is tied to actual rescued actors |
| Rally LETHAL | Mike cannot protect the evacuation corridor alone | Andre, Marcello, Hank and Sofia reunite as autonomous squad support |
| Hold the evacuation corridor | Supreme troops are trying to cut off the people already saved | The withdrawal route remains usable and the team earns time for evacuation |
| Reach Marshall | The local team needs a wider military picture and coordinated next move | Marshall receives field intelligence and gives a grounded operational briefing |
| Provide helicopter fire support | Supreme threats prevent air support from protecting the convoy | Threats to aircraft/evacuees are removed and the helicopter can cover the route |
| Get the armored convoy through | Survivors and wounded must leave the threatened district | The convoy reaches its destination or is forced into a credible dismount after damage |
| Reach the carrier perimeter | Carrier deployments explain the coordinated enemy pressure | Mike reaches a viable attack position and sees the scale of the command platform |
| Disable deployment systems | The carrier continues feeding troops into the local battle | Deployment is visibly disrupted; local threat decreases without ending the invasion |
| Secure the aftermath | The team must confirm who survived and understand what the carrier represented | Survivors are accounted for and limited intelligence motivates the next chapter |

### Chapter 1 implementation rules
- The opening street, impact corridor and transit rescue are one connected rescue problem, not three disconnected arenas. The impact physically explains the blocked route and why the station becomes a shelter.
- Rescue uses identifiable civilian actors and visible interaction/extraction. A counter alone is insufficient.
- Combat encounters protect survivors, clear a route, stop a deployment, defend a vehicle or expose a carrier system. Remove waves that do none of these.
- Helicopter targets visibly endanger the aircraft, convoy or evacuation route. Convoy gameplay protects actual transport and people, not simply survive a driving minigame.
- Carrier systems have visible operational effects when disabled. Boss phases change carrier attack/deployment behavior; no unrelated console activation.
- Optional emergency-beacon assistance improves extraction coordination and changes later radio dialogue, but never blocks main progression.
- No objective implies Todd's secrets, GENESIS betrayal or knowledge unavailable to Mike and LETHAL. Mike and LETHAL retain unlimited ammunition.
