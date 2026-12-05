# END OF WORLD — Photorealistic World and Invasion Environment Direction

## Visual target

Make the world feel like a real place experiencing an impossible, unfolding alien invasion. The setting should be grounded, recognizable, physically believable, and cinematic—not a clean science-fiction theme park. Before the invasion, the locations should read as ordinary contemporary Earth. After the attack, familiar streets, infrastructure, vehicles, homes, public spaces, and military positions should show specific, coherent consequences of the invasion.

The visual target is high-end photorealism: natural material response, believable scale, detailed surfaces, physically plausible lighting, grounded color grading, atmospheric depth, and environmental storytelling. Preserve visual clarity during combat.

## Environmental principles

1. **Recognizable Earth first.** Use believable contemporary architecture, street layouts, road markings, traffic lights, storefronts, homes, office blocks, utility poles, road signs, parked cars, buses, emergency vehicles, and public infrastructure.
2. **Destruction with cause and direction.** Damage should tell a story: impact craters, sheared facades, collapsed floors, broken windows, buckled roads, overturned vehicles, blast-scattered debris, damaged power lines, and debris trails that point toward the attack.
3. **Alien presence at multiple scales.** Show distant invasion craft, low-flying dropships, troop deployment, hovering silhouettes through smoke, energy signatures, enormous shadows, and alien structures embedded into or crushing familiar city spaces.
4. **Believable atmosphere.** Use layered smoke, dust, ash, steam, rain, haze, embers, drifting debris, volumetric light, and changing visibility. Effects should respond to wind, heat, explosions, and nearby destruction.
5. **Material realism.** Concrete, asphalt, brick, glass, steel, painted metal, fabric, rubber, wet surfaces, and alien materials must have distinct roughness, reflectivity, wear, and damage.
6. **Lighting with a physical source.** Use daylight, streetlights, emergency lights, fires, vehicle lamps, electrical arcing, alien beams, and craft illumination. Avoid arbitrary glowing props and excessive bloom.
7. **Human-scale storytelling.** Include abandoned belongings, damaged storefronts, emergency barricades, evacuation markings, emergency broadcasts, makeshift shelters, and signs of people fleeing. Avoid graphic spectacle for its own sake.
8. **Combat readability.** Keep enemy silhouettes, muzzle flashes, projectile paths, warning zones, traversal routes, and usable cover visible through smoke and effects.
9. **Consistent geography.** Streets, landmarks, skyline, roads, damage, and the invasion's direction should remain spatially coherent as the player moves through the chapter.
10. **Performance-aware detail.** Use Nanite where appropriate, LODs or HLODs where needed, instancing, scalable effects, occlusion, texture streaming, and platform scalability. Profile rather than assume performance.

## Chapter 1 location art direction — The Day Earth Fell

### Opening: The Invasion Begins
- Start in a recognizable contemporary urban district under ordinary daylight or late-afternoon conditions.
- Let the invasion visibly transform the scene: distant craft appear, aircraft or emergency response move through the skyline, power fails in sections, smoke columns rise, and the first impacts damage real architecture.
- Keep the opening readable. Establish a clear landmark and the player's initial route before the heaviest destruction begins.
- Use sound and environmental reaction—sirens, distant impacts, car alarms, glass, structural groans, emergency announcements—to make the event feel immediate.

### Rally the Survivors
- Build connected streets, a damaged transit or commercial interior, alleys, and an evacuation route with consistent city geography.
- Populate spaces with abandoned vehicles, emergency barriers, damaged storefronts, scattered personal items, and believable civilian escape paths.
- Show alien troops arriving from visible craft or breaches, not appearing without explanation.
- Let destruction alter navigation: a collapsed facade blocks one route, a damaged vehicle creates cover, and an opened interior provides an alternate path.

### LETHAL Assembles
- Establish a credible military rally point with temporary barriers, field lighting, transport vehicles, communications equipment, supply crates, and improvised medical stations.
- Show military organization under pressure: marked sectors, damaged equipment, personnel moving wounded civilians, and communications breaking down.
- Keep LETHAL's staging area visually distinct from civilian streets without making it feel pristine.

### Hold the Line
- Use a defensible evacuation position with multiple approach lanes, visible landmarks, and clear routes for enemy reinforcements.
- Show the battlefield deteriorating during the defense: barriers break, vehicles burn, power cables fall, dust accumulates, and cover is lost or repositioned.
- The player must still be able to read incoming attack directions and identify safe movement options.

### Reach Marshall
- Transition into a more heavily militarized command zone: damaged checkpoints, mobile command vehicles, field antennas, maps, generators, and emergency lighting.
- The destruction should reveal the scale of the attack beyond the immediate district through skyline silhouettes, smoke columns, distant fires, and craft formations.

### The Invasion Carrier
- The carrier must dwarf nearby buildings and feel physically present in the sky, with believable scale references, moving shadows, atmospheric occlusion, and interaction with clouds and smoke.
- Its weapons should visibly affect the city: targeted missile impacts, shockwaves, debris fall, energy strikes, and localized structural collapse.
- Alien shields and weak points should have distinct visual language without becoming unreadable neon effects.
- Dropships and deployed units should have visible approach paths and landing or breach events.
- The arena should evolve in clear stages as the carrier damages infrastructure and the squad disables systems.

## Alien technology visual language

- Supreme technology should feel ancient, engineered, precise, and far beyond human manufacturing—not generic scrap machinery.
- Use deliberate geometry, controlled surface transitions, unfamiliar but coherent construction logic, and restrained energy illumination.
- Alien craft should have a strong silhouette readable at long distance and distinctive movement that communicates weight, propulsion, and control.
- Alien energy should illuminate nearby surfaces and cast appropriate shadows; emissive materials must not replace actual scene lighting.
- When alien structures interface with Earth, show physical consequences: cracked pavement, displaced debris, fused surfaces, local distortion, and damaged infrastructure.

## Camera, weather, and presentation

- Favor grounded third-person camera framing and lens behavior. Avoid excessive shake, extreme distortion, or constant slow motion.
- Use weather and time-of-day changes only when they support mission pacing and remain geographically consistent.
- Create layered depth with foreground debris, midground combat, and distant invasion activity.
- Use restrained filmic grading and preserve readable skin tones, material color, and enemy identification.
- Use cinematic set pieces to reveal scale, then return control promptly so the player can act within the environment.

## Unreal Engine production guidance

- Target Unreal Engine 5.4 as the current project baseline.
- Build the city as modular environment kits: roads, sidewalks, facades, interiors, street furniture, utilities, barricades, and damage variants.
- Create intact, damaged, and destroyed variants for key environment pieces so damage can be staged and performance controlled.
- Use material instances for wetness, dust, soot, scorch, cracks, and surface wear instead of unique materials for every asset.
- Use decals and mesh debris selectively; avoid excessive overlapping decals and transparent particles.
- Use Niagara for smoke, sparks, embers, dust, energy impacts, and debris effects, with scalable quality tiers.
- Use Lumen and Virtual Shadow Maps only after profiling the target hardware; provide scalability fallbacks where needed.
- Use World Partition or level streaming only if the chapter's actual world size and streaming needs justify it.
- Build a graybox route first, then replace it with modular art while preserving combat lanes, navigation, and objective readability.
- Establish a performance budget for geometry, materials, lighting, VFX, AI, and streaming before final art production.

## First environment implementation milestone

The first technical step is a graybox urban street generator, not a claim of finished photorealism. The C++ helper `AOWCityEnvironmentGenerator` can instance designer-supplied road, sidewalk, building, rubble, wrecked-vehicle, and alien landing-structure meshes into a repeatable street composition. It exposes street dimensions, building count, debris/vehicle probabilities, height variation, and a random seed. Designers must supply the actual meshes, create a Blueprint child, place it in a level, and validate collision/navigation in Unreal Editor. The helper does not create meshes, textures, lighting, destruction simulation, or invasion craft.

## Quality acceptance checklist

- The location is immediately recognizable as a plausible real-world place.
- Damage has visible causes and consistent directionality.
- The invasion is visible in foreground, midground, and distant skyline layers.
- Lighting and atmosphere make objects feel physically present rather than artificially glowing.
- Enemies, projectiles, cover, routes, and objectives remain readable during combat.
- Environmental destruction changes the scene meaningfully without breaking navigation or mission progression.
- The same location remains geographically coherent across adjacent mission spaces.
- Performance is measured in Unreal on target hardware at representative combat density.

## Current implementation status

This document defines the visual production target. The repository does not yet contain a finished city environment, photorealistic asset set, invasion craft art, destruction system, Niagara effects, or a playable Chapter 1 map. These are production tasks, not completed features.

## Chapter 1 set piece — A city and its landmarks fall

The invasion must visibly kill civilians and tear down recognizable city architecture while Mike is still fighting through the opening chapter. This is a core part of the invasion's scale and human cost, not merely distant background decoration.

### Landmark destruction
- Establish a fictional but believable city identity with a prominent civic monument or memorial plaza, a historic stone landmark, a modern glass-and-steel office tower, a high-rise residential block, and a major bridge or elevated transit structure. Keep the skyline and street geography consistent across the chapter.
- Stage several clearly readable destruction events: a Supreme energy strike shears the upper floors from a tower; a dropship or heavy unit smashes into a landmark facade; a monument is struck and breaks apart across its plaza; a nearby building suffers progressive structural failure and partially collapses into the street; and the Invasion Carrier's later attack devastates a larger city block.
- Show the cause before or during each collapse: targeting light, weapon charge-up, impact direction, structural cracking, glass failure, dust displacement, then falling sections and debris. Avoid arbitrary buildings simply disappearing.
- Mix authored, controlled destruction for major landmarks with smaller reusable damage states for street-level buildings. Use staged fracture/destruction meshes, Niagara dust and debris, sound, lighting changes, and collision/nav updates. Do not assume every structure needs expensive real-time rigid-body simulation.
- Keep a safe, readable player route. Major collapses can close a lane, expose a new route, create temporary cover, or trigger a short escape traversal, but must not randomly crush the player or softlock objectives.

### Civilian casualties and rescue pressure
- Populate streets, vehicles, shops, transit spaces, and the plaza with civilians visibly fleeing, helping one another, calling for help, sheltering, and evacuating as the attack spreads.
- Show some civilians being killed by clearly attributable invasion events—energy strikes, dropship impacts, collapsing structures, falling debris, and attacks by Supreme forces. Depict deaths seriously and non-graphically: use distance, silhouettes, brief readable reactions, dust/smoke occlusion, sound, and aftermath rather than gore or lingering injury detail.
- Include both rescue opportunities and losses Mike cannot prevent. A player may clear a path, hold off attackers, or reach trapped survivors, but the invasion should feel overwhelming and some scripted casualties should establish the stakes without implying the player failed.
- Keep civilian behavior legible and humane: panic should not become comic crowd chaos; NPCs should seek cover, follow evacuation routes, assist the injured where possible, and react to nearby threats. Do not use civilians as target practice or reward violence against them.
- Tie losses to the environment and story: emergency responders overwhelmed, abandoned family belongings, unanswered calls, damaged evacuation buses, memorial debris, and resistance radio reports. LETHAL reacts with urgency and anger, while maintaining combat clarity and the established character voices.

### Sequence rhythm and implementation
1. **First impact:** a distant strike hits a building behind the opening street, establishing scale without immediately blocking the player's route.
2. **Civic plaza:** Mike sees a recognizable monument damaged and then collapse under a second attack while civilians scatter; the player can divert to help survivors on a side route.
3. **Street canyon:** Supreme troops attack from the ground as a tower facade fails overhead; debris creates a new cover line and changes the combat lane.
4. **Evacuation corridor:** civilians attempt to reach military transport; a dropship attack causes visible casualties and forces Mike to choose a viable rescue route under fire.
5. **Carrier escalation:** the carrier's attacks trigger a larger, carefully staged skyline collapse as LETHAL advances. The set piece transitions directly into the carrier confrontation.

### Acceptance checks
- At least three distinct landmark/building destruction moments are visible from playable or player-controlled viewpoints.
- Each major destruction event communicates its cause, direction, and consequence.
- Civilian deaths are visible enough to communicate the human cost but remain non-graphic and respectful.
- Rescue opportunities, unavoidable scripted losses, and squad reactions are clearly distinguished.
- Destruction changes traversal or combat space without breaking navigation, objective completion, or performance budgets.
- No destruction sequence or civilian casualty event is marked implemented until it is authored, run, and verified in Unreal Engine 5.4.


## Staged destruction actor — first implementation hook

The C++ actor `AOWStagedDestructionActor` provides a reusable three-state asset wrapper:
- Assign intact, damaged, and destroyed static-mesh variants in a Blueprint child.
- Call `ApplyDestructionDamage(Damage)` from an enemy attack, scripted strike, or mission event. Accumulated damage advances the asset from intact to damaged and then destroyed according to its configurable threshold.
- The active mesh alone is visible and collision-enabled; the inactive variants are hidden and have collision disabled.
- Bind `OnDestructionStageChanged` or implement the Blueprint event to play a staged collapse, spawn authored debris/dust, play structural audio, trigger nearby civilian reactions, and update routes/objectives.
- Call `ResetDestruction()` for checkpoint restoration or editor/test resets.

For landmark hero moments, use authored destruction sequences and controlled debris rather than assuming unrestricted physics fracture. The actor currently swaps pre-authored mesh variants; it does not itself create falling fragments, Niagara effects, sounds, structural simulation, or navigation updates. Those must be supplied and validated in the level.


## Timed landmark event actor

`AOWCityDestructionSetPiece` complements the damage-driven `AOWStagedDestructionActor`. Assign three actor variants (intact, impacted, collapsed), optional Niagara systems and sounds, and a collapse delay. A level Blueprint or enemy attack event calls `TriggerDestruction(ImpactLocation)` to begin the impact stage; the actor later swaps to the collapsed variant and broadcasts completion. Bind the stage events to civilian panic/evacuation reactions, scripted casualties, debris cues, route changes, and squad dialogue. This is deterministic staged presentation, not a general-purpose physics destruction simulation. All variants, effects, audio, and gameplay reactions remain designer-authored and require in-editor validation.
