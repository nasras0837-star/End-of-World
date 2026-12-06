# END OF WORLD — Player Control and Gameplay Feel Standard

## Player promise

Mike must feel responsive, precise, readable, and powerful. Inputs should produce predictable actions quickly. Animation must support control rather than delay it. Combat should reward player decisions without requiring frame-perfect inputs on the default difficulty.

## Current source-level control foundation

- Camera-relative WASD movement and mouse look.
- Standard gamepad left-stick movement and right-stick camera control.
- Keyboard/mouse and gamepad bindings for fire, block, dodge, melee, cover, sprint, weapon switching, grenade and Nuke Thermal Blade execution.
- Tuned character movement acceleration, braking, friction, rotation and air control for responsive starts, stops and direction changes.
- Sprint is faster than normal movement, but cannot be started while downed, killed, in cover, or blocking.
- Dodge exits cover, cancels sustained fire/block, restores normal movement speed, and uses a short vertical lift to avoid an overly floaty evade.
- Blocking cannot be activated while downed or killed; downing Mike cancels sprint, fire and block.
- Unlimited ammunition remains permanent. Reload must never create ammo scarcity or force a player to wait for ammunition.

These are initial tuning values and input bindings, not values proven by hands-on playtesting. They must be adjusted after real controller and keyboard sessions.

## Feel and usability requirements

1. **Immediate response:** movement, dodge, block, melee, fire and weapon switch should acknowledge input without avoidable delays.
2. **Consistent control:** the same input has the same result in every chapter; no surprise remapping.
3. **Readable combat:** clear wind-ups, impact feedback, hit reactions, enemy audio cues and visual confirmation.
4. **Fair defense:** dodge and block should be dependable, with readable cooldowns and clear rules. Do not require perfect timing on Standard.
5. **Smooth transitions:** sprint-to-aim, aim-to-fire, weapon switching, cover entry/exit and melee-to-fire should blend cleanly.
6. **No animation lock abuse:** authored montages must allow interruption at designed points; never trap the player through an avoidable incoming attack.
7. **Camera comfort:** keep the target readable; avoid excessive shake, forced camera movement, abrupt zooms or motion blur. Offer sensitivity and camera shake controls.
8. **Accessible options:** remappable controls, controller sensitivity, aim sensitivity, invert Y, vibration toggle, hold/toggle sprint and peek options, subtitle settings, and difficulty selection.
9. **No frustrating repetition:** checkpoint retries should teach the encounter, not add arbitrary punishment. Autosaves/checkpoints must behave predictably.
10. **Fun first:** encounter difficulty comes from varied tactical decisions and counterplay, not inflated health, hidden damage, unavoidable attacks or endless waves.

## Required playtest matrix

Test keyboard/mouse and at least one standard gamepad:
- Start/stop/pivot, diagonal movement, sprint, camera tracking and airborne recovery.
- Dodge in all directions, from idle and while moving, including near walls and cover.
- Block start/hold/release, damage reduction, interruption and downed-state cancellation.
- Cover enter/exit, lateral movement, high/low peek and firing transitions.
- All unlocked weapons, weapon switching, sustained machine-gun fire, grenade and missile actions.
- Melee combos, parry/counter, executions, hit reactions, downed/revive and checkpoint recovery.
- Framerate stability and input latency under combat load.

Record completion time, missed inputs, camera discomfort, unintended actions, deaths attributable to unclear feedback, and player enjoyment. Tune using observed playtest results rather than assumptions.

## Current validation status

Code and input configuration have been updated on the development branch. No Unreal Engine 5.4 compile, controller test, keyboard/mouse playtest, latency measurement, accessibility review or player-feedback session has been performed. Treat all movement values as initial tuning pending in-engine validation.
