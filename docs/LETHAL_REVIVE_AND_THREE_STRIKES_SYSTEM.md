# LETHAL squad revive and three-strikes checkpoint recovery

## Player-facing rule

Mike has three knockdowns between saved checkpoints.

- On the first and second lethal-health events, Mike enters a downed state instead of dying. The knockdown counter increments and remains for the current checkpoint run.
- All active LETHAL squad members respond to the downed player. They converge on Mike; one available teammate claims the revive interaction and performs the timed recovery, while the others converge to guard/protect him.
- The revive interaction takes four seconds by default. The reviver must remain available and in interaction range for the timer to complete. Mike returns with 90 health by default; both values are designer-configurable.
- A successful revive does not erase a strike. If Mike is knocked down a second time and revived, the next knockdown is his third.
- On the third knockdown, Mike is killed. Squad revival is disabled, the death presentation event fires, and after a short delay the game loads the latest saved checkpoint.
- Loading a checkpoint restores its saved player transform, health, unlocked weapons, active weapon, chapter, checkpoint ID, and completed objective IDs. The knockdown counter resets to zero because this is a new checkpoint run.
- If no valid checkpoint exists, the player remains in the killed state and the failure event reports that checkpoint recovery failed. A first-time level must establish a checkpoint before relying on this recovery path.

## Unreal integration

1. Place the existing AOWLethalSquadMember Blueprint children for the active Chapter 1 field squad: Andre, Marcello, Hank, and Sofia. Do not add Nora before her Chapter 6 alliance; Marshall remains command/support unless a mission explicitly places him in the field.
2. Ensure the squad members are possessed by AI controllers and have valid navigation data. When Mike is downed, each spawned squad member's behavior loop detects it and moves toward him.
3. On the closest available member, the C++ revive claim succeeds. Bind OnSquadMemberRevivingMike to the appropriate kneel/drag/recovery animation, progress indicator, audio, and effects. Bind OnSquadMemberProtectingMike to cover/guard behavior and combat barks.
4. Bind Mike's OnMikeKnockedDown, OnSquadReviveStarted, and OnMikeRevived events to the downed camera, HUD counter, recovery montage, and audio. Bind OnMikeKilled to the third-strike death cinematic/UI. Bind OnCheckpointRespawn to show success or a missing/corrupt-checkpoint failure.
5. Place and test at least one AOWCheckpointTrigger before any encounter that can knock Mike down. Ensure the trigger saves after the intended objectives are complete.
6. Test interruption cases: the reviver is destroyed or removed, squad members arrive in different orders, Mike is revived then knocked down again, and the third knockdown occurs with a valid checkpoint and with no valid checkpoint.

## Current implementation boundary

The C++ source provides the knockdown counter, downed/killed states, single-reviver claim, squad convergence/guard response, timed revive, and checkpoint load call. The existing save subsystem remains a single-slot player/campaign checkpoint save; it does not restore arbitrary enemy/world destruction state or squad positions. The actual animations, revive HUD, sound, camera, death cinematic, and squad combat protection are Blueprint/asset work. This source has not been compiled or tested in Unreal Engine 5.4.