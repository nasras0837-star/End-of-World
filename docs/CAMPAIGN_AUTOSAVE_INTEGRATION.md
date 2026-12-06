# Campaign autosave integration

## Runtime behavior

- Mike's Player Character starts the Game Instance campaign autosave timer in BeginPlay and stops it on EndPlay.
- The recurring interval is 60 seconds by default. Designers may adjust AutoSaveIntervalSeconds in the save subsystem class defaults, with a ten-second minimum guard.
- Autosave captures Mike's current world transform, health, unlocked arsenal, selected weapon, chapter/progress identifier, and completed objective IDs.
- Autosave does not write while Mike is downed or killed. A failed save does not replace the last successful SaveGame slot.
- The same campaign slot is used by authored checkpoints and timed autosaves. Thus the latest successful timed autosave becomes the recovery location used by the third-knockdown flow; authored checkpoint triggers also save immediately.
- This is a rolling latest-progress save, not a separate protected checkpoint/manual slot.

## Progress metadata

Chapter 1's progression director now feeds completed beat IDs and the next active beat ID into the save subsystem whenever a beat is completed.
For mission objectives or later chapters, call SetAutoSaveProgress(ChapterIndex, ProgressId, CompletedObjectives) from the objective/mission Blueprint when progression changes. This ensures the next timed save contains the latest objective list instead of stale metadata.
SaveAutoSaveNow is exposed for safe event-driven/manual saves after important transitions. Do not call it while Mike is downed or killed; the subsystem rejects those states.

## UI feedback

Bind Mike's OnCampaignAutoSaveCompleted(bool bSuccess) Blueprint event to a brief 'Saving...' / 'Saved' indicator or an unobtrusive icon. Avoid interrupting gameplay or opening a modal dialog.

## Current limitations and validation

The save is synchronous and may cause a brief hitch on slow storage; profile it on target hardware. It serializes player/campaign progress only, not enemy health/positions, destroyed-world state, squad positions, spawned actors, or arbitrary level Blueprint variables. The current Chapter 1 director writes beat progression, but later chapter systems must call SetAutoSaveProgress themselves.
Test the 60-second interval, failed-save behavior, downed-state suppression, restart/load, third-knockdown recovery, objective metadata, chapter transitions, and interaction with authored checkpoint triggers. No Unreal Engine 5.4 compile or runtime test has been performed.