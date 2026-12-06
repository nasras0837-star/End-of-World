# Chapter 2 — Study the Beast

## Gameplay foundation

- Mike begins the study from a designated safe observation position while the Colossus encounter is active and the campaign is exactly on Chapter 2 / `StudyTheBeast`.
- The Colossus now broadcasts native attack-telegraph events in addition to its existing Blueprint presentation event.
- The study objective records distinct, designer-configured attack IDs. Repeated telegraphs of the same attack do not inflate progress.
- The support-network scan volume starts disabled and activates only after the study phase begins, preventing the player from scanning ahead of the objective. The player must then reach a separate support-network scan position. The scan validates the assigned emitter actors are present and still active, then reports the network as identified.
- The objective completes only after every required attack signature has been observed and the support network has been scanned. It advances only the exact `StudyTheBeast` beat.

## Suggested authored attack signatures

Use stable IDs consistently in the Colossus attack Blueprint and objective configuration, for example:
- `GroundSlam` — telegraph for a heavy ground impact
- `SiegePulse` — telegraph for a radial energy discharge
- `ForwardCharge` — telegraph for a long-range rush

These are suggested data IDs, not newly implemented Colossus attacks. The existing boss class exposes `SignalAttackTelegraph`; the attack controller/Blueprint must call it when each actual attack is telegraphed.

## Level authoring

Place the start volume at a protected vantage point overlooking the Colossus. Place the support scan volume at a second vantage/console position with sightlines to the assigned emitters. Assign Mike, the campaign director, Colossus and every support emitter. Configure the same attack IDs in the objective and boss attack controller. Use `PresentAttackPatternAnalysis` and `PresentSupportNetworkScan` to present scan overlays, target callouts, radio dialogue, audio and HUD progress.

This C++ layer does not implement an actual scanner weapon, UI widgets, new boss attacks, attack damage or timing, emitter holograms, radio recordings, or a level/map. It observes telegraph events already raised by authored boss behavior. The emitter scan identifies the configured support network; the later `BreakTheArmor` objective still owns emitter destruction and weak-point exposure.

Do not assign another actor to complete `StudyTheBeast`.

## Validation

Static source checks only. No Unreal Engine 5.4 compile, UHT, editor validation, map generation or gameplay test has been performed.
