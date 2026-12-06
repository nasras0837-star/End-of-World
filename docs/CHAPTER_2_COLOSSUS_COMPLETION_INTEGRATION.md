# Chapter 2 — Colossus defeat and artifact recovery integration

## Implemented

- `AOWColossusChapterObjective` binds to the boss defeat delegate.
- The boss defeat advances the campaign only when the current chapter is 2 and the expected beat is exactly `TheLastStand`. It never skips an earlier beat.
- `AOWColossusArtifactPickup` provides a player-only overlap pickup volume.
- The artifact can be collected only when the campaign director is on Chapter 2 / `WhatTheyCameFor`.
- Successful collection completes that final Chapter 2 beat, disables the pickup collision, and broadcasts Blueprint presentation events.

## Map setup

Place the progression actor and assign the Colossus and campaign director references. Call `BindToColossus` from the level's encounter-start logic after references are valid. Place the artifact pickup in the post-boss recovery area and assign the campaign director. Blueprint presentation should supply the artifact mesh, scan/data UI, sound and VFX.

The seven Chapter 2 beats still require level-authored objective triggers and combat setup. The new code connects the boss defeat and final recovery beats; it does not automatically author the map or the first five objective spaces.

## Validation

Static source checks only. No Unreal Engine 5.4 compilation, UHT, editor validation or gameplay test has been performed.
