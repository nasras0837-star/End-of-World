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
