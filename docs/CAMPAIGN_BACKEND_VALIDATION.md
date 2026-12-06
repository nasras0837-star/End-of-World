# Campaign Backend Validation

Run from the repository root:

```bash
python Tools/Validation/validate_campaign_backend.py
```

The script performs static consistency checks for the ten chapter definitions, beat ordering metadata, reusable objective requirements, encounter/target gating, exact-beat progression, and checkpoint-to-director restoration.

It does **not** compile Unreal C++, run Unreal Header Tool, open the editor, validate maps, or execute gameplay. Those remain required acceptance gates in Unreal Engine 5.4.
