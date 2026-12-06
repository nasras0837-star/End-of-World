# Chapter 5 — Abomination Adaptive Combat Backend

`AOWAbominationAdaptationDirector` tracks repeated player tactics during the exact Chapter 5 `Adaptation` beat.

## Default strategy rules

- Sustained ranged fire (3 uses) signals `ArmoredApproach`.
- Repeated melee (2 uses) signals `CounterLunge`.
- Explosive pressure (2 uses) signals `RapidDisplacement`.

These response IDs are authored behavior cues, not damage immunity. The creature must remain damageable and every adaptation must have a readable tell and counterplay.

## Integration

1. Place the director with the shared campaign director.
2. Start tracking only after the `Adaptation` beat begins.
3. Call `RecordPlayerStrategy` from meaningful weapon/combat events; avoid counting every projectile/frame as a separate tactic.
4. Bind `OnAdaptationTriggered` / `OnAbominationAdapted` to change the creature's authored behavior, animation, VFX and audio.
5. The beat completes only after every configured strategy has triggered its adaptation.

The actor does not implement the Abomination mesh, behavior tree, attack animations, damage model, pursuit navigation, or final containment boss. It does not grant invulnerability or negate player skill.

Static source review only; no UE5.4 compile/UHT/editor/AI playtest has been run.
