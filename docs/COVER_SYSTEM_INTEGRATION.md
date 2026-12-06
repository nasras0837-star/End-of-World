# Tactical Cover System Foundation

## Runtime foundation

The first-pass cover system uses authored `AOWCoverPoint` anchors rather than trying to infer arbitrary cover from every world mesh. This gives level designers predictable snap positions and avoids attaching Mike to decorative or non-traversable geometry.

- Place an `AOWCoverPoint` at the desired player root position in front of a real collision-enabled wall, vehicle, barricade, or environmental prop.
- Rotate the point so its forward vector faces outward, toward the playable side of the cover.
- Set `CoverHalfWidth` to the usable left/right travel distance.
- Set `bHighCover` to describe the authored cover height for Blueprint animation/presentation.
- Set `bAllowVault` only as an authoring flag for future vault integration; vault traversal is not implemented in this pass.
- Set `PlayerOffset` when the anchor origin needs a small adjustment.
- The cover point grants exclusive occupancy to one actor at a time and broadcasts occupancy changes.

Mike:
- Press C near an available authored cover point to enter.
- Press C again to exit.
- A successful entry snaps Mike to the authored point, faces him outward, disables movement-orient-to-velocity, and routes horizontal movement along the cover line.
- Left/right movement is clamped to the point's half-width.
- Dodge exits cover before applying the dodge impulse.
- Death and EndPlay release the cover claim.
- Blueprint receives `OnCoverStateChanged(bEnteringCover, bHighCover)` to drive upper-body pose, camera offset, cover indicators, and audio.

## Current limitations

This is a cover anchor and traversal foundation, not a complete tactical cover feature:
- It does not generate cover points automatically or validate that the placed anchor has a wall behind it.
- It does not yet include corner transitions, cover-to-cover movement, vaulting, blind fire, aim peeking, suppression reactions, destructible cover health, or squad cover selection.
- It does not automatically play cover animations; wire the Blueprint event to authored Animation Blueprint states/montages.
- The cover point actor has no physical wall geometry. The level must include a separate collision-enabled environment mesh.
- Cover positions and widths need hands-on level tuning to avoid clipping and unsafe exposure.

## Editor validation

1. Place a collision-enabled wall or barricade and a cover point with its forward vector facing the approach side.
2. Ensure the player capsule can reach the point without intersecting the wall.
3. Test C entry, C exit, left/right edge clamping, repeated occupancy, dodge exit, death cleanup, and save/load near cover.
4. Confirm low/high cover animations and camera offsets in the player Blueprint.
5. Verify the player can still aim/fire from cover only after the appropriate authored peek/aim behavior has been implemented.
6. Test on both keyboard/mouse and controller mappings before release.

**Verification:** This source foundation has not been compiled or tested in Unreal Engine 5.4. The integration steps above are pending editor validation.
