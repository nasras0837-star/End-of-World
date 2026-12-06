# Chapter 1 — Urban Invasion Graybox and Encounter Production Sheet

## Purpose and scope

This document converts the Chapter 1 identity lock into a level-design and encounter-authoring brief for the first Unreal Engine 5.4 vertical slice. It is deliberately specific to a recognizable contemporary North American city under first contact. It is not a finished map, asset pack, or playable implementation.

**Player fantasy:** the player is an elite human soldier caught in the first hours of an overwhelming alien invasion. The city must initially feel ordinary and inhabited; the invasion progressively tears apart familiar streets, public infrastructure, and the evacuation route. Mike's squad becomes the player's dependable combat support, not a substitute for player action.

**Chapter vocabulary:** modern city, civilian evacuation, baseline Supreme infantry, first-contact aerial scouts/interceptors, military response, helicopter fire support, armored convoy, and the Invasion Carrier. Do not introduce the Colossus, Hunter Mechs, siege walkers, engineered creature roster, CHAOS commanders, or later-chapter elite formations as ordinary Chapter 1 enemies.

## 1. Spatial and visual language

### Overall layout

Build one connected city district with a clear forward route and controlled side loops. Use streaming sublevels or World Partition cells as appropriate, but preserve visible landmarks so players understand where they are in relation to the evacuation zone and skyline.

Suggested graybox footprint: approximately 2.4 km by 1.2 km of authored city space, with the playable route using only a portion at any one time. Treat the following dimensions as initial blockout targets, not final art measurements.

- Main boulevard: 18–24 m curb to curb, with sidewalks, medians, parked cars and occasional bus stops.
- Secondary streets: 9–14 m curb to curb; use them for rescue alleys, flank routes and convoy ambushes.
- Building frontage: mostly 2–6 storeys; reserve a few taller office/hospital structures as skyline anchors.
- Typical combat spaces: 35–70 m across, with readable cover islands and at least two viable routes.
- Evacuation plaza: approximately 90 m by 65 m, with civilian staging, emergency vehicles and a visible extraction boundary.
- Highway/overpass set piece: a 3–4 lane elevated route with a damaged approach, one blocked lane and a safe dismount shoulder.
- Carrier arena: an open civic/transport interchange with long sightlines, hard cover islands and visible skyline scale.

### Chapter palette and material language

- Before invasion: believable asphalt, painted lane markings, concrete curbs, brick, glass, steel, road signs, storefronts, buses, taxis, delivery vehicles, traffic signals and ordinary street furniture.
- During invasion: impact-scored concrete, shattered glazing, smoke-stained facades, burning but localized vehicles, emergency strobes, dust, falling signage, damaged power lines and alien landing scars.
- Supreme technology: clean, pale/graphite alien surfaces with controlled red light accents and precise geometry. Keep alien structures visually distinct from human debris.
- Lighting progression: ordinary late-day city light at opening; hard, chaotic light and smoke during the first strike; emergency red/blue practicals in rescue/evacuation spaces; storm-darkened skyline and carrier illumination at the finale.
- Avoid a generic all-grey rubble level. Preserve intact storefronts, street furniture, readable signage and undamaged rooms alongside destruction.

### Landmark anchors

Author three memorable navigation anchors visible from multiple spaces:
1. **Civic tower:** recognizable municipal high-rise with a clock/antenna silhouette; visible during the opening strike and later from the convoy route.
2. **Transit concourse:** glass-and-steel station with a distinct overhead canopy; becomes a rescue and cross-route space.
3. **Riverside interchange:** highway ramps and bridge structure leading toward the military response perimeter; frames the carrier approach and final skyline.

Use fictional civic architecture and signage. Do not use real-world tragedy imagery or imply a real city has been attacked.

## 2. Graybox route and combat spaces

Author these as connected level zones. The route should feel continuous even if streamed in sections.

| Zone | Space and route purpose | Graybox requirements | Combat / traversal identity |
|---|---|---|---|
| A. Ordinary city opening | A short street, storefronts and intersection before the first strike | Establish street width, sightline to civic tower, parked traffic and pedestrian spaces | No combat tutorial dump; establish normal life before invasion |
| B. First impact corridor | Boulevard intersection, damaged bus, collapsed street furniture and first alien landing scar | One main lane, one safe sidewalk route, one short storefront cut-through | First baseline infantry contact; teach aim, fire, dodge and reading telegraphs |
| C. Transit rescue | Station forecourt, concourse and service exit | Two-level concourse, ticket hall, platform sightline, blocked primary exit and alternate service route | Civilian rescue under pressure; small mixed infantry group, no endless wave |
| D. LETHAL rally block | Parking structure / emergency services staging area | Ground-level cover, one elevated firing balcony, two entry lanes and a clear squad assembly marker | Introduce teammates and their autonomous roles; short flank encounter |
| E. Evacuation plaza | Open plaza with buses, ambulances, barriers and civilian staging | Multiple cover islands, 2–3 attack lanes, protected civilian pocket, one destructible landmark prop | Hold-the-line defense; enemy approach lanes change as cover is damaged |
| F. Command approach | Commercial service street leading toward military perimeter | Narrow-to-wide transition, loading dock, alley bypass and one vertical overlook | Mobile push; flankers and ranged suppressors force repositioning |
| G. Helicopter support pad | Rooftop or secured highway service apron | Landing zone, safe boarding volume, gunner sightlines to distant invasion forces | Player-operated mounted-gun sequence; target priority and readable incoming fire |
| H. Armored convoy route | Multi-block road corridor and elevated interchange | Convoy lane, roadblock, ambush pockets, shoulder dismount zone and return-to-foot route | Moving combat with vehicle-mounted fire and an on-foot recovery fight |
| I. Carrier approach | Civic transport interchange opening onto skyline | Long approach lane, broken overpass, heavy cover, clear boss sightline and safe reposition loops | Build anticipation; visible carrier systems and troop deployment |
| J. Carrier arena | Open interchange / plaza under the carrier | At least three cover sectors, two crossing routes, exposed weak-point firing positions and safe recovery pockets | Multi-phase boss encounter with readable system states, environmental changes and squad opportunities |

### Blockout standards

- Build collision and NavMesh early; do not rely on visual-only geometry.
- Every combat space needs a clear player entry, objective focus, enemy approach direction and at least one retreat/reposition route.
- Place cover at human scale and test it from Mike's actual camera height. Cover must not hide the whole arena or create unavoidable crossfire.
- Keep enemy spawn markers outside player view where possible, but telegraph deployment with visible dropship/scout cues; never spawn enemies behind Mike without a clear warning and a deliberate design reason.
- Provide alternate paths that rejoin the critical route. Do not make optional exploration mandatory for mission completion.
- Use vertical routes sparingly in Chapter 1: balconies, parking ramps and transit stairs are enough. Save extreme verticality for Chapter 8.
- Keep streaming boundaries away from active combat, boss phase transitions and critical dialogue.

## 3. Encounter progression and enemy composition

Chapter 1 is an introduction to the invasion, not a bestiary showcase. Introduce one new pressure at a time and combine familiar roles only after the player understands them. Enemy numbers below are initial graybox targets for tuning, not final difficulty commitments.

| Encounter | Location / objective | Suggested composition | What changes from the previous fight |
|---|---|---|---|
| E1. First contact | First impact corridor; survive and reach cover | 2 Supreme Melee Assault + 1 Ranged Suppressor, with one clearly telegraphed reinforcement arrival after the player moves forward | Small, readable first fight; no aerial attacker yet |
| E2. Street sweep | Boulevard and storefront cut-through; reach civilians | 2 Melee Assault + 1 Flanker; optional ScoutDrone visible overhead as a non-attacking reconnaissance presence | Introduces a flank route and environmental navigation rather than simply adding health |
| E3. Transit extraction | Rescue station civilians and reach service exit | 2 Ranged Suppressor in separated sightlines + 2 Melee Assault entering from a visible concourse approach | Objective pressure and civilian positioning; player must move between protected pockets |
| E4. Rally-point breach | Parking structure; assemble LETHAL and clear the rally point | 1 Bulwark + 2 Melee Assault + 1 Flanker; Andre/Marcello/Hank/Sofia become active support as their authored assembly beats complete | First durable frontline enemy and autonomous squad support; avoid a large wave |
| E5. Evacuation defense | Hold plaza while civilians board transports | Two staggered groups: first 2 Melee Assault + 1 Ranged Suppressor; then 1 Bulwark + 2 Flankers. A ScoutDrone marks a later drop zone; it should not attack from offscreen | Defense lanes shift after cover/vehicle damage; objective survival matters more than kill count |
| E6. Command push | Reach Marshall's perimeter | 1 Ranged Suppressor + 2 Flankers + 1 Melee Assault, arriving from front and elevated side routes | Mobile advance and crossfire; reward use of cover, flanking and squad positioning |
| E7. Helicopter fire support | Player-operated gunner sequence against distant invasion forces | Target groups are distant infantry deployment, visible ScoutDrones and clearly marked ground threats; use staged target windows, not ordinary on-foot AI spawning into the aircraft | Changes player verb and combat scale; aircraft sequence must remain interactive |
| E8. Armored convoy ambush | Protect convoy through roadblocks; dismount after vehicle damage | Roadside Supreme infantry, one Interceptor making a readable strafing pass, and a second ground group revealed by the roadblock | Moving vehicle geometry, target prioritization, then a deliberate on-foot transition |
| E9. Carrier perimeter | Reach the carrier's exposed systems | 2 Bulwark + 2 Ranged Suppressor with one visible Striker aerial assault pass during the approach; keep the carrier itself as the visual focus | Combines established infantry roles with aerial pressure; do not add creatures or mechs |
| E10. Invasion Carrier | Disable carrier systems and survive the final assault | Carrier boss systems and authored troop drops; small infantry deployments only when the boss phase creates a clear opening | Boss-scale mechanics replace ordinary wave clearing; each phase changes arena pressure and target priority |

### Supreme infantry use in this chapter

- **Melee Assault:** baseline close-pressure unit; readable approach and attack windup.
- **Ranged Suppressor:** holds sightlines and forces movement; should not be placed where its fire is unavoidable.
- **Flanker:** uses side routes to punish static play; always provide a readable approach cue.
- **Bulwark:** rare durable frontline threat; use as a clear priority target, not as a routine wave filler.
- **Shock Trooper, Sentinel and Warden:** keep these role variants out of the opening roster unless later tuning shows a specific need. Their stronger role identities can be introduced in later chapters.

### Aerial enemy use in Chapter 1

- **ScoutDrone:** first-contact reconnaissance and deployment marker. In early appearances, let the player see and understand it before it attacks.
- **Interceptor:** one or two short, telegraphed strafing passes during the convoy sequence; it should force movement without becoming a prolonged dogfight.
- **Striker:** reserve for the carrier approach as a close air-assault punctuation.
- **Bomber and Gunship:** do not use as ordinary Chapter 1 enemies. Preserve them for later escalation or specialized set pieces so the aerial roster has room to grow.

The Invasion Carrier is a unique chapter boss/platform and must not be treated as a large generic Gunship.

## 4. Invasion Carrier encounter staging

The carrier fight must feel like a systems assault against an enormous flying weapons platform, not a bullet sponge. The existing boss C++ scaffold exposes health/phase and weak-point hooks, but the following visual and gameplay behavior still requires Blueprint, assets and playtesting.

1. **Arrival / establish scale:** carrier silhouette dominates skyline; distant weapon fire and deployment lights establish threat. Mike and LETHAL move into the interchange arena.
2. **Suppressive system:** carrier attack paints a visible danger lane and gives the player time to move to hard cover. Squad callouts identify the incoming direction.
3. **Shielded state:** core/weak-point targets remain protected. Player clears or interrupts authored deployment systems rather than repeatedly shooting an invulnerable boss.
4. **Exposure window:** disable a clearly signposted support system; shield opens and weak-point components become vulnerable for a limited readable window.
5. **Arena change:** a carrier strike damages a pre-authored structure or vehicle, changing one route and creating a new cover pattern. Preserve a safe route and avoid random debris blocking the objective.
6. **Final system assault:** combine a shorter exposure window, a changed attack lane and one final visible troop deployment. Do not refill the boss health bar.
7. **Defeat / chapter aftermath:** carrier loses control and falls or withdraws according to the approved ending beat; use a cinematic transition that reveals the invasion is much larger than this single craft.

Squad-assisted opportunities should be authored as environmental interactions or clear target windows. LETHAL must not autonomously complete the boss objectives. Mike and every LETHAL member retain unlimited ammunition; challenge comes from movement, timing, target priority and hazards.

## 5. Civilians, destruction and environmental storytelling

- Civilians should move toward visible safety, react to impacts and follow clear evacuation routes. Do not make them wander through active enemy firing lanes without a scripted reason.
- Use non-graphic but unmistakable casualties and scripted losses to communicate invasion scale. Preserve space for rescue actions and squad reactions.
- Every major collapse needs a visible cause: incoming strike, structural damage, or an explicitly staged event. Show impact, debris/dust, then the resulting route change.
- Do not collapse a building onto the only mission route without a clear alternate path and enough warning.
- Use the existing staged-destruction actors as hooks only after their intact/damaged/destroyed Blueprint variants and presentation are authored.
- Keep civilian AI, evacuation, casualty reactions, debris simulation and navigation rebuilds as separate implementation tasks; the current C++ scaffolds do not provide these systems automatically.

## 6. Unreal authoring checklist

### Level and navigation
- [ ] Create Chapter 1 persistent level and streamed city zones.
- [ ] Establish landmark sightlines and a readable route map.
- [ ] Block out all ten zones with collision, stairs, ramps, doors and traversal links.
- [ ] Build and validate NavMesh for Mike, squadmates and each ground enemy size.
- [ ] Test cover height, width, firing lanes and camera obstruction.
- [ ] Verify alternate routes and streaming transitions.

### Encounter setup
- [ ] Create one encounter Blueprint/data setup per E1–E10.
- [ ] Assign spawn markers, wave IDs, spawn intervals and maximum-alive caps.
- [ ] Configure enemy classes and role tuning per encounter; validate no missing class or marker.
- [ ] Add visible drop/flight telegraphs for ScoutDrone, Interceptor and Striker appearances.
- [ ] Confirm LETHAL assembly and autonomous support timing.
- [ ] Keep squad support assistive; Mike remains the primary combatant.
- [ ] Confirm unlimited ammunition for Mike and all LETHAL members.

### Mission and presentation
- [ ] Connect rescue, rally, defense, command, helicopter, convoy and carrier stages to the single Chapter 1 mission-flow authority.
- [ ] Implement actual civilian movement/rescue and extraction feedback.
- [ ] Implement helicopter boarding, gunner controls, target feedback and safe exit.
- [ ] Implement convoy movement, roadblock, ambush and on-foot dismount.
- [ ] Author destruction variants, debris, dust, sound and safe route changes.
- [ ] Add HUD objective updates, squad callouts, subtitles and accessibility settings.
- [ ] Add carrier system interactions, phase transitions, attack VFX/audio and defeat cinematic.

## 7. Acceptance tests for the first graybox

1. A new player can follow the route without a minimap and identify the next objective from landmarks and staging.
2. The first three fights teach basic combat without repeating the same spawn pattern or arena shape.
3. The player can rescue civilians without being forced to kill every enemy.
4. LETHAL joins in a clear sequence and supports combat autonomously without completing objectives for Mike.
5. The evacuation defense changes lanes and cover pressure at least once without unfair offscreen spawns.
6. Helicopter fire support is player-controlled and has target priorities, readable incoming threats and a clear end condition.
7. The convoy is genuinely moving gameplay, includes an ambush/roadblock, and transitions cleanly to on-foot combat.
8. The carrier encounter has readable phases, system objectives, changing arena pressure and no artificial health refill.
9. Mike and every LETHAL member can fire indefinitely; no ammo pickup, ammo counter depletion or empty-magazine gate exists.
10. The entire chapter can be completed in one uninterrupted graybox playthrough with no developer intervention.

## 8. Current implementation boundary

The repository already contains a city layout helper, staged destruction scaffolds, Chapter 1 mission-flow/progression scaffolds, generic encounter spawning, Supreme infantry roles, aerial enemy prototypes and an Invasion Carrier boss scaffold. Those are source-level foundations and authoring hooks. This document does **not** mean the city map, enemy assets, civilians, vehicles, helicopter sequence, carrier presentation or playable encounters have been created.

No UnrealBuildTool/UHT compile, Unreal Editor 5.4 launch, Blueprint validation, packaged build or hands-on gameplay test has been performed. The next engineering step after this sheet is to author the actual Chapter 1 graybox level and wire the first three encounters, then compile and test in Unreal Engine 5.4.
