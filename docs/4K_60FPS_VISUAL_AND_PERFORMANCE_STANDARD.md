# END OF WORLD — 4K / 60 FPS Visual and Performance Standard

## Approved target

- Platform: Windows PC, single-player.
- Engine baseline: Unreal Engine 5.4.
- Output target: 3840 × 2160 (native 4K).
- Performance target: stable 60 frames per second during representative gameplay.
- Frame-time budget: 16.67 ms per frame, with headroom for spikes, streaming and combat effects.
- Quality target: photorealistic materials, detailed geometry, physically motivated lighting, believable destruction, atmospheric depth and readable combat.
- The 4K/60 target applies to appropriately capable PC hardware. It is not a promise that every GPU/CPU can render the game at native 4K/60.

## Configuration committed

### Renderer baseline (Config/DefaultEngine.ini)

- TSR (Unreal anti-aliasing method 4) selected as the default temporal upscaler/anti-aliasing path.
- 100% screen percentage as the native-resolution baseline.
- Nanite project support enabled for suitable high-detail static meshes.
- Lumen global illumination and reflections retained.
- Virtual Shadow Maps retained.
- Extended auto-exposure luminance range enabled.
- Bloom and ambient occlusion enabled; motion blur disabled by default to preserve combat clarity.

Nanite, Lumen, TSR and Virtual Shadow Maps are rendering capabilities, not automatic guarantees of photorealism or frame rate. Asset setup, materials, lighting, geometry and profiling still determine final quality and cost. Hardware ray tracing is not forced on by default.

### Startup display profile (Config/DefaultGameUserSettings.ini)

- Preferred resolution: 3840 × 2160.
- Preferred display mode: borderless windowed.
- VSync disabled.
- Frame-rate limit: 60 FPS.
- These are startup preferences. The finished options menu must let players choose supported resolutions, display modes, VSync and frame caps.

### High-fidelity scalability defaults (Config/DefaultScalability.ini)

The initial quality groups are set to Epic (3), with 100% resolution quality. The finished game must expose Low, Medium, High and Epic presets plus individual controls for view distance, anti-aliasing, shadows, global illumination, reflections, post-processing, textures, effects, foliage and shading. A lower preset must remain available for PCs that cannot sustain the target.

## Visual production requirements

1. Use Nanite selectively for appropriate dense static environment and architecture meshes; author collision separately and verify Nanite suitability per asset.
2. Use high-quality, correctly scaled PBR base-color, normal, roughness and metallic data. Avoid relying on emissive-only lighting.
3. Build calibrated material instances for asphalt, concrete, glass, steel, painted metal, fabric, rubber, vegetation and Supreme technology.
4. Use Lumen lighting/reflections with deliberate emissive intensity, reflection capture/quality validation and fallback testing.
5. Use Virtual Shadow Maps with sensible light counts, shadow distance and caster complexity.
6. Use TSR at 4K output; inspect fine detail, motion stability, foliage, particles, thin geometry and HUD edges for ghosting or shimmer.
7. Author scalable Niagara effects. Smoke, debris, sparks, fire and alien energy must have lower-cost variants and controlled overdraw.
8. Use instancing, HLODs, occlusion, streaming, sensible texture pool use and authored level visibility to control city-scale cost.
9. Keep skin tones, enemy silhouettes, cover edges, projectile warnings and objective readability clear at all quality levels.
10. Avoid expensive full-screen effects, excessive translucent particles, unnecessary dynamic lights and uncontrolled destruction simulation.

## Performance budgets and validation

The 60 FPS acceptance threshold is 16.67 ms total frame time. Profile CPU and GPU independently; a 60 FPS cap alone does not prove the game can sustain 60 FPS.

Required test scenes:
- ordinary city opening before invasion;
- first impact and staged destruction;
- civilian rescue interior and exterior;
- full LETHAL squad plus mixed ground/aerial enemies;
- dense Hold the Line encounter with smoke, debris, muzzle effects and explosions;
- helicopter and convoy set pieces;
- Invasion Carrier boss with all active effects;
- transitions with asset streaming and autosave activity.

Record at minimum:
- GPU and CPU frame times (average, 1% low and worst sustained intervals);
- resolution and screen percentage;
- scalability preset and per-group settings;
- GPU model/VRAM, CPU, RAM, driver and OS;
- memory use, texture streaming pool pressure and shader compilation stutter;
- draw calls/instances, Nanite stats, shadow cost, Lumen cost, Niagara/translucency cost;
- thermal/power throttling and sustained test duration.

Acceptance requires representative gameplay to sustain 60 FPS at 3840 × 2160 on the agreed reference PC, with no recurring frame-time spikes that materially disrupt play. If native 4K/60 cannot be met, tune content first; then evaluate TSR/dynamic-resolution options while preserving 4K output. Report internal render resolution separately from output resolution.

## Honest implementation status

The three config files establish a preferred 4K/60 startup and high-fidelity renderer/scalability baseline. They do not create finished photorealistic assets, an options UI, dynamic-resolution controls, or a measured performance result. The project has not been compiled, launched, packaged or profiled in Unreal Engine 5.4. No 4K/60 result is currently verified.