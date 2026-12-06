# END OF WORLD — Photorealistic Environment Production Plan

## Visual objective

Build environments that could be mistaken for live-action photography at normal gameplay distance. The world is a recognizable contemporary Earth city during an alien invasion. The science-fiction elements must feel physically integrated into real streets, structures, weather, infrastructure, and human activity.

This is an asset and level-production standard, not a claim that finished photorealistic scenery already exists.

## 1. Establish a believable city

Create a fictional North American city with a consistent architectural identity and street grid. Use reference-led modular kits for:
- Residential blocks: brick row homes, apartment buildings, porches, fire escapes, window AC units, roof equipment, balconies, gutters and service entrances.
- Commercial streets: storefront glazing, signage, awnings, loading doors, restaurants, pharmacies, corner shops and offices.
- Civic infrastructure: schools, hospitals, transit stops, parking structures, bridges, substations, water towers and municipal buildings.
- Streets: asphalt patches, lane markings, manholes, drains, curbs, tactile paving, sidewalks, crosswalks, traffic signals, signs, hydrants, poles and overhead cables.
- Interiors: believable room layouts, furniture, offices, stairwells, lobbies, shops, service corridors and emergency exits.

Avoid repeating the same facade, window pattern, shopfront, vehicle, debris cluster or street prop. Build a small number of high-quality modular kits and vary them through material instances, mesh variants, rotation, placement and authored set dressing.

## 2. Photographic material quality

Every major material needs a physically plausible PBR response and scale:
- Asphalt: aggregate, patch repairs, tire marks, oil stains, puddles, cracks and worn paint.
- Concrete and masonry: varied roughness, chips, exposed aggregate, water streaks, mortar, spalling and impact fractures.
- Glass: thickness, reflections, dirt, fingerprints, cracks and physically plausible breakage.
- Painted metal: edge wear, scratches, rust at seams, fasteners and impact deformation.
- Fabric, rubber, plastic and wood: distinct surface response and realistic wear.
- Alien materials: coherent engineered surfaces, precise joins, subtle micro-detail and controlled emissive elements.

Use high-quality source textures, correctly scaled normal/roughness/metallic maps, decals and material instances. Avoid uniformly clean surfaces, excessive grunge overlays, noisy tiling, plastic-looking concrete and over-bright emissive materials.

## 3. Invasion damage that tells a story

Destruction must have a visible cause, direction and aftermath. Build damage families for:
- Precision energy strikes: localized scorching, melted edges, displaced material and residual heat.
- Kinetic impacts: craters, fractured pavement, penetrated walls and debris trails.
- Structural collapse: damaged supports, progressive facade failure, exposed floors, bent reinforcement and dust release.
- Vehicle destruction: crushed panels, broken glass, deployed airbags, leaking fluids, damaged tires and burned interiors.
- Infrastructure failure: snapped cables, sparking transformers, broken signals, ruptured water mains, steam and localized flooding.

Create intact, damaged and destroyed variants for key buildings and props. Use authored destruction beats for major landmarks rather than random full-building collapse. Keep alternate traversal routes and mission-critical paths valid after each set piece.

## 4. Atmosphere, weather and lighting

Compose depth in layers: readable foreground gameplay, active midground combat and a distant skyline showing the scale of the invasion.

Use physically motivated sources:
- Sun and sky as the base illumination.
- Streetlights, vehicle headlights, emergency beacons and interior practical lights.
- Fire, electrical arcs and alien energy as localized sources that affect nearby surfaces.
- Smoke, dust, ash, rain, steam and haze with consistent wind direction and density.

Lighting should preserve natural skin tones, readable enemy silhouettes and clear cover edges. Use restrained bloom and camera effects. Do not hide combat information behind opaque smoke, constant lens dirt or excessive camera shake. Weather and time-of-day changes must remain consistent across connected spaces.

## 5. Alien invasion scale

Show the invasion at multiple distances:
- Distant carrier silhouettes and formations behind cloud and smoke layers.
- Dropships following visible approach paths and landing or breach routes.
- Troops deploying from craft or openings rather than appearing without cause.
- Huge moving shadows crossing buildings and streets.
- Energy strikes that illuminate, damage and physically affect the environment.
- Alien structures whose mass visibly displaces pavement, debris and nearby infrastructure.

Supreme technology should be ancient, precise and deliberately engineered. Avoid generic industrial scrap, random neon tubing and visual imitation of other game franchises.

## 6. Environmental storytelling

Use specific, restrained details to imply people lived here moments ago: abandoned shopping bags, open car doors, dropped phones, overturned bicycles, half-finished meals, evacuation notices, emergency blankets, damaged medical stations, scattered paperwork and personal photographs. Props should be placed with narrative intent, not scattered uniformly.

Civilians and emergency responders should use believable escape routes and react to nearby impacts, fires, aircraft and enemy arrivals. Their movement and pathing must not obstruct the player's combat lanes or mission-critical interactions.

## 7. Chapter 1 signature spaces

1. **Ordinary city opening:** intact contemporary street, normal traffic, pedestrians, believable storefronts and calm daylight before the first distortion.
2. **First impact zone:** recognizable landmark, broken street, dust cloud, damaged vehicles and a clear route through the chaos.
3. **Civilian rescue district:** mixed commercial/residential block, interior route, alley, evacuation point and alternate path around a collapsed facade.
4. **LETHAL rally point:** temporary military perimeter, mobile command, field lights, generators, medical station and transport vehicles.
5. **Hold-the-line avenue:** multiple enemy approach lanes, defensible cover, visible skyline and staged destruction that changes the battlefield.
6. **Marshall's command zone:** damaged checkpoint, communications equipment, antennas, armored vehicles and distant views of the carrier.
7. **Carrier finale:** enormous scale references, moving shadow, layered clouds/smoke, evolving arena geometry, visible weak points and a physically coherent collapse/escape sequence.

The same street grid, skyline landmarks, damage and invasion direction must match when locations are revisited from different viewpoints.

## 8. Camera and presentation

Use the established grounded third-person camera. Environment art must work at gameplay distance and in close cinematic shots. Avoid artificial miniature-like scale, extreme wide-angle distortion, excessive depth of field during combat and constant slow motion. Cinematic camera moves may reveal scale, but should return control promptly.

## 9. Unreal Engine 5.4 asset and level pipeline

1. Collect real-world photographic reference for each district, material, vehicle, prop and damage type.
2. Graybox the full playable route and verify traversal, combat lanes, cover and objective flow.
3. Build modular environment kits with consistent pivots, texel density, collision and naming.
4. Create high-quality hero assets for landmarks, vehicles, the carrier and close-up destruction.
5. Author PBR materials and material instances for clean, worn, wet, dusty, scorched and damaged states.
6. Dress scenes with controlled variation and intentional storytelling.
7. Add Niagara smoke, dust, debris, fire, rain and energy effects with scalable quality tiers.
8. Add lighting, reflection, exposure and post-process settings only after material calibration.
9. Set up Nanite, LOD/HLOD, instancing, occlusion and streaming based on measured scene needs.
10. Validate collision, navigation, sightlines, objective access and destruction transitions.
11. Profile representative combat scenes on target Windows hardware; set budgets for frame time, memory, draw calls, shader complexity, VFX and streaming.
12. Capture consistent in-engine screenshots at gameplay and cinematic camera distances for art review.

Use Lumen, Nanite, Virtual Shadow Maps and World Partition only where the selected UE5.4 project settings and target hardware support them. Provide scalability fallbacks and profile instead of assuming a feature is free.

## 10. Quality gates

A scene is not approved merely because it contains detailed meshes. It must:
- Read as a plausible real place at first glance.
- Have believable scale, material response, lighting and atmospheric depth.
- Show coherent causes and consequences for every major damage event.
- Avoid obvious repetition in buildings, props, debris and vehicles.
- Preserve readable combat, navigation and objectives.
- Maintain geographic continuity between adjacent spaces.
- Meet measured performance budgets in representative gameplay.
- Hold up in both gameplay and cinematic camera views.

## Current status and honest limitations

The repository contains a C++ modular street-layout helper that instances designer-supplied road, sidewalk, building, rubble, wrecked-vehicle and alien-structure meshes. It is a layout scaffold only. It does not generate photorealistic meshes, textures, interiors, lighting, weather, vehicles, destruction simulation, civilians, alien craft or a playable city.

No finished photorealistic environment asset pack or Chapter 1 level has been created or imported. This environment has not been compiled, opened or tested in Unreal Engine 5.4. The next production work is to create or acquire the actual modular environment assets, build the Chapter 1 graybox, and replace it district by district with the quality standard above.