# Encounter Director Integration

## Runtime behavior

`AOWEncounterDirector` runs authored, multi-wave encounters using `FOWEncounterWave` and `FOWEncounterSpawn` data.

- Each spawn entry contains a Supreme infantry Blueprint class and world transform.
- Each wave has an ID and delay before it starts.
- The director broadcasts encounter start, wave start, and encounter completion Blueprint events.
- A configurable alive-enemy cap prevents an entire large wave from spawning at once.
- Remaining enemies in the active wave spawn as slots become available.
- The next wave begins only after every spawn entry in the current wave has been processed and all spawned Supreme infantry have been defeated/destroyed.
- Reset clears timers and destroys enemies owned by this director.
- Set `bStartAutomatically` for encounters that begin when the level starts; otherwise call `StartEncounter` from an objective or mission director.

## Chapter 1 authoring guidance

Build distinct encounters rather than repeating identical enemy packs:
- Street arrival: a small melee pressure group plus ranged suppressors entering from separated streets.
- Civilian rescue: protect a route while a flanker group attempts to cut off the extraction lane.
- LETHAL rally: a short mixed wave that introduces coordinated roles without overwhelming the player.
- Hold the line: staggered waves with different approach directions and a heavy role introduced only after a telegraphed cue.
- Carrier approach: mixed infantry and suppressors with authored environmental hazards and safe traversal lanes.

These are encounter design suggestions, not pre-authored level data. Assign each spawn transform to a valid navigation location and verify AI can reach the player. Use the same director only for an authored encounter boundary; separate directors or reset explicitly between encounters.

## Current limitations

- The director currently spawns `AOWSupremeInfantry` subclasses only. Dedicated boss actors, vehicles, environmental hazards, and non-combat actors require their own mission logic.
- It does not yet implement dynamic difficulty, adaptive composition, player-pattern tracking, spawn-point visibility checks, reinforcement warning UI, squad flanking coordination, or encounter persistence across save/load.
- It relies on the spawned enemies being destroyed when defeated. If an enemy Blueprint uses a persistent defeated state rather than Destroy, adapt the director to listen for an explicit defeat delegate.
- It does not guarantee spawn transforms are navigable or hidden from the player; author and validate these in the editor.
- Configure a finite wave list and ensure each spawn has a valid class.

## Validation

In Unreal Engine 5.4, test start/reset, zero-spawn waves, invalid classes, wave delays, alive cap, staggered spawning, enemy death, player death, and repeated encounters. Verify no enemies are left behind when reset is called.

**Verification status:** source only; not compiled or run in Unreal Engine 5.4.
