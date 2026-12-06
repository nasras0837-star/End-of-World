# Campaign Backend Validation

Run from the repository root:

```bash
python Tools/Validation/validate_campaign_backend.py
```

The script performs static consistency checks for the ten chapter definitions, beat ordering metadata, reusable objective requirements, encounter/target gating, exact-beat progression, and checkpoint-to-director restoration.

It does **not** compile Unreal C++, run Unreal Header Tool, open the editor, validate maps, or execute gameplay. Those remain required acceptance gates in Unreal Engine 5.4.


## Checkpoint restoration behavior

`UOWCampaignSaveSubsystem::LoadLatestCheckpoint` now searches the loaded world for an `AOWCampaignDirector` and calls `RestoreProgress` with the saved chapter, next beat/checkpoint ID and completed beat list. If a director exists and rejects the saved state, loading returns false rather than silently creating a player/campaign mismatch. If no director is present in the world, a warning is logged; the map/bootstrap caller must restore the returned progression values after creating the director.
