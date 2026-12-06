# END OF WORLD — Player Animation Blueprint Integration

## Purpose and current implementation

`UOWPlayerAnimInstance` is the native data bridge for Mike Fate's Animation Blueprint. Set it as the parent class of the future player AnimBP. It publishes locomotion, movement direction, vertical speed, falling/acceleration, sprint, crouch, cover, high-cover, peek, block, downed/dead, and active weapon state.

Source:
- `Source/EndOfWorld/Public/OWPlayerAnimInstance.h`
- `Source/EndOfWorld/Private/OWPlayerAnimInstance.cpp`

This code does not contain animation clips or a finished Animation Blueprint. It makes gameplay state available to the graph so authored clips can respond to actual gameplay.

## Required AnimBP state machine

Create a locomotion state machine with these states and transitions:

1. **Idle / Combat Idle** — grounded and not moving.
2. **Start / Stop / Pivot** — authored transition clips when movement begins, stops, or reverses.
3. **Locomotion Blend Space** — 8-way walk/jog strafe driven by GroundSpeed and MovementDirection.
4. **Sprint** — separate grounded sprint loop; enter when LocomotionState is Sprinting.
5. **Airborne** — jump/fall/landing loop driven by bIsFalling and VerticalSpeed.
6. **Cover Idle / Cover Strafe** — cover-specific poses; use bIsInCover and cover-relative movement.
7. **Cover Peek** — separate low/high cover peek clips selected by bIsInHighCover; return immediately when bIsPeekingFromCover becomes false.
8. **Downed** — downed pose/loop; suppress locomotion and weapon actions.
9. **Death** — final death pose/sequence; highest priority and non-interruptible except checkpoint respawn.

Use layered blend per bone for upper-body aiming and weapon overlays while moving. Use additive recoil and hit reactions. Keep root motion limited to authored attacks, takedowns, and contextual traversal; normal locomotion remains movement-driven.

## Weapon animation layers

Use ActiveWeaponType to select the matching upper-body pose and weapon handling set:
- Nuke Thermal Assault Rifle
- Nuke Thermal Laser
- Shotgun
- Sniper Rifle
- Automatic Machine Gun
- Missile Launcher

Each weapon requires equip/unequip, ready, aim, fire/recoil, recovery, switch, and reload/handling clips where applicable. Grenade and missile throw/launch actions should be montages with release notifies, not inferred from the locomotion state machine.

## Montages and gameplay notifies

Author separate montages for:
- Melee light/heavy attacks and combo links.
- Block, parry, counter and stagger.
- Nuke Thermal Blade execution (engage, align, wind-up, contact, release).
- Directional hit reactions and knockdown.
- Grenade throw and missile launch.
- Contextual vault/mantle and squad interactions.

Animation notifies must drive gameplay timing: blade contact, projectile release, weapon fire, footsteps, impact sounds, and combo windows. Never apply damage solely because an animation visually appears to connect; validate target, range, and gameplay state at the notify.

## Required assets and integration

The production team must still create/import:
- A final Mike skeletal mesh, production skeleton, skin weights and retarget pose.
- Actual locomotion, cover, peek, weapon, melee, reaction, downed and death animation clips.
- Animation Blueprint, Blend Spaces, montages, notify assets and IK setup.
- Weapon sockets, hand IK, foot IK, and camera/weapon exposure behavior for cover peek.
- Blueprint wiring for cover events and animation state transitions.

Do not use the procedural Blender character blockouts as final photorealistic characters. They are placeholders until detailed models, textures, rigs and animation are complete.

## Validation

After assets and AnimBP are authored in Unreal Engine 5.4:
- Verify all states enter/exit correctly, including interruptions and respawn.
- Test every weapon transition while idle, moving, sprinting and in cover.
- Confirm cover peek exposure, high/low cover variants, and release behavior.
- Confirm melee notifies and execution timing cannot damage invalid targets.
- Check foot sliding, weapon grip, retargeting, root-motion alignment, and frame pacing.
- Run the complete Chapter 1 sequence with animation profiling enabled.

No Unreal Engine compile, editor integration, animation preview, or gameplay test is claimed by this source addition.

## New gameplay-to-animation and camera hooks

The player now exposes Blueprint animation request events for:
- Fire, with the selected weapon type.
- Melee attack.
- Directional dodge.
- Weapon switch, with previous and next weapon types.
- Aim start/stop.
- Block start/stop.
- Damage reaction, with applied damage.

The player Animation Instance also publishes `bIsAiming`. Use this to drive a layered upper-body aim pose, weapon-specific aim offsets, and the transition between hip-fire and aimed fire. Use the action request events to play the correct montage; use montage sections and animation notifies for authored timing. The C++ fire/melee gameplay traces remain authoritative until montage-notify timing is deliberately integrated and tested.

### Smooth over-the-shoulder aiming camera

Aim is bound to Right Mouse Button and the gamepad left trigger. While held, the spring arm smoothly interpolates from the default shoulder distance to the closer aim distance, and camera FOV smoothly narrows. Releasing aim restores the default framing. Tune the exposed camera properties in the player Blueprint after checking shoulder visibility, weapon obstruction, and target readability. The camera transition is code-driven; it does not yet include dynamic shoulder swapping, camera collision polish, recoil camera impulses, or aim assist.

### Supreme infantry animation bridge

`UOWSupremeAnimInstance` publishes enemy movement speed/direction, vertical speed, falling state, attack telegraph state, execution state, health fraction, and combat role. Set it as the parent of the Supreme infantry Animation Blueprint. Use role to select melee-assault or ranged-suppressor locomotion/weapon layers. Use the telegraph state to play a readable attack wind-up, and use the existing `OnAttackResolved` event to select hit/miss recovery. Enemy damage and defeat now have Blueprint events for hit-reaction and death montages.

### Blueprint wiring still required

- Assign the player and Supreme Animation Blueprint parent classes to the corresponding skeletal mesh components.
- Build locomotion Blend Spaces and state machines using the published state variables.
- Bind each action request event to the correct montage and weapon layer.
- Author animation notifies for footstep sounds, weapon handling, projectile release, melee impact and execution contact.
- Ensure montage interruption, aim release, dodge, cover transitions and downed/death priorities behave consistently.
- Use actual production skeletal meshes and retargeted motion-capture clips; do not treat placeholder blockout meshes as final assets.

No animation clips or Animation Blueprint assets are included in this source change. No Unreal Engine 5.4 compile, editor preview or gameplay test has been performed.

## Original authored animation source

No motion-capture recordings are required for the first animation pass. Use `Tools/Blender/generate_end_of_world_animations.py` to create original keyframed animation takes on the project's humanoid base rigs. The first-pass library covers locomotion, aim/fire, melee, dodge, cover, weapon switch, grenade throw, parry, hit reactions, downed/death and selected enemy/boss signatures. The generated take names and import workflow are documented in `Tools/Blender/ANIMATION_GENERATOR_README.md`.

These are not mocap recordings or final production performances. The Blender generator has not been executed in this environment; therefore no generated FBX/BLEND files are claimed. After generation, inspect skeleton orientation and every take, then create UE5.4 Blend Spaces, Animation Blueprints, Montages and notify windows. Validate gameplay hit timing independently from the animation until that integration is tested.
