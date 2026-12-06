# Chapter 1 City Rendering and Performance Profile

## Purpose

The Chapter 1 modular city generator now uses hierarchical instanced static mesh components (HISM) for repeated street and set-dressing meshes. This is a rendering/authoring improvement to the existing editor-time layout helper, not a finished city environment or a measured performance result.

## What changed

- Repeated road, sidewalk, building, rubble, vehicle, alien-structure and street-prop placements are stored in hierarchical instanced components instead of one component per mesh instance.
- The generator disables overlap-event generation on generated HISM components; this avoids asking decorative static instances to generate overlap notifications. Mesh collision itself remains governed by each assigned static mesh/component collision setup.
- Small street signs and street-furniture instances receive configurable distance-culling defaults: start at 12,000 cm and finish at 24,000 cm.
- Small-prop shadow casting is independently configurable and defaults off to reduce distant decorative shadow cost. Major city geometry retains component shadow casting.
- Random placement remains deterministic through RandomSeed.

## Authoring guidance

1. Assign production meshes with consistent ground-level pivots and authored collision.
2. Keep road, sidewalk and building collision enabled in their source mesh settings where the player needs walkable or blocking geometry.
3. Keep collision simple on repeated props; do not use complex-as-simple collision for every decorative instance.
4. Tune small-prop culling from representative gameplay camera distances. Increase the distances if visible pop is distracting; reduce them only after checking cinematic and combat sightlines.
5. Enable small-prop shadows only where they materially improve readability or scene composition.
6. Use Nanite-ready source meshes where appropriate, but validate HISM/Nanite behavior and collision in the target UE5.4 build.
7. Profile the opening street, impact corridor and transit rescue with the full intended lighting, smoke, destruction and enemy load. HISM is not a substitute for mesh LODs, material optimization, texture streaming, occlusion, lighting budgets or GPU profiling.

## Important limitations

- No production city meshes, materials, textures, decals, vehicles, or destruction assets were added.
- No .umap was created or placed in the editor by this change.
- HISM reduces repeated-component overhead and supports hierarchical instance culling, but does not guarantee a frame-rate improvement for every mesh or scene.
- Small-prop culling may need adjustment to prevent noticeable pop-in.
- Generated collision still depends on the assigned mesh collision. This change does not build NavMesh or author cover, rescue interactions, civilians or mission logic.
- The source has not been compiled with Unreal Engine 5.4, validated with Unreal Header Tool, opened in the editor, packaged, or benchmarked. The 4K/60 target remains unverified.


## Urban building variation and intersection dressing

The city generator exposes separate optional mesh slots for storefront, office-building and residential-building modules. Building pairs cycle through those three identities in a deterministic sequence. If a specialized slot is empty, its placement falls back to the generic BuildingModule; if both are empty, that placement is skipped. This allows a level artist to assign distinct silhouettes and facade kits without requiring code changes.

Traffic signals are now placed at regular six-tile intervals on both sides of the road rather than only at the street ends. Street signs remain near the opening/exit. Assign actual intersection signal meshes and confirm their orientation/pivot in the editor.

Suggested Chapter 1 asset assignments:
- Storefront: ground-floor retail frontage, awnings, display windows and signage integrated into the mesh or child kit.
- Office: taller glass/concrete commercial facade with varied window bays.
- Residential: lower-rise brick/concrete facade with balconies or varied window rhythm.
- Generic building: fallback block or mixed-use structure.
- Traffic signal: complete signal assembly with a ground-level pivot.
- Street furniture: bins, benches, barriers and small street fixtures.

These are mesh assignment slots and placement logic, not assets supplied by this code change. The game still needs original or properly licensed high-quality meshes, PBR materials, decals, textures, LOD/Nanite setup, and editor validation.
