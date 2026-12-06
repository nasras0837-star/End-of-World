# Chapter 1 — Civilian Rescue Interaction

## Player interaction

Civilian rescue uses one shared player interaction action rather than binding input independently on every civilian. This prevents nearby civilians from each consuming the same key press and avoids conflict with Mike's Nuke Thermal Blade execution input.

- Keyboard: **X**
- Gamepad: **D-pad Left**
- Nuke Thermal Blade execution remains **E** / **D-pad Down**.
- The player character stores the currently overlapping rescue civilian.
- The civilian's overlap volume registers and clears itself as the nearby rescue target.
- Pressing Interact calls the target civilian's `TryRescue`; the civilian delegates success validation to `AOWCivilianRescueObjective::RescueCivilian`.
- The objective still enforces its configured civilian list, one-time rescue state, player proximity, and required rescue count.
- The civilian's `OnPlayerCanRescue` event can drive a contextual interaction prompt. `OnCivilianRescued` can drive its rescue presentation.

## Content authoring

For each civilian:
1. Place an `AOWChapterOneCivilian` or a Blueprint subclass with a proper human character mesh, animation, and materials.
2. Assign the shared `AOWCivilianRescueObjective` using `ConfigureRescueObjective`.
3. Author the overlap prompt through `OnPlayerCanRescue`.
4. Author the successful rescue presentation through `OnCivilianRescued`.

The C++ actor currently uses an engine cube as a temporary blockout mesh. It is not a finished civilian character asset. The map-generation script configures three civilians and requires all three to be rescued.

## Verification boundary

Static source inspection can verify the input path and objective calls. This is not an Unreal Engine compile, editor run, input-device test, or playable rescue test. Those checks remain pending in Unreal Engine 5.4.
