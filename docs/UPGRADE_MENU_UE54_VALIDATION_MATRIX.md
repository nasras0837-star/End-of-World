# Mike Upgrade Menu — Unreal Engine 5.4 Validation Matrix

## Current validation status

This matrix is a test plan, not a record of completed tests. The current development environment does not contain UnrealBuildTool or UnrealEditor, so no Unreal Engine 5.4 compile, UHT pass, editor launch, packaged build, screenshot inspection, or controller playtest can be reported.

## Build and editor gate

1. Open the EndOfWorld UE5.4 project in the matching Unreal Engine 5.4 installation.
2. Run UnrealBuildTool for the Editor target and resolve all C++/UHT errors before opening the map.
3. Open the project and verify the UMG widget constructs without Slate/UMG warnings or invalid object references.
4. Open the widget Blueprint subclass (if used) and assign the LevelUpSound USoundBase and LevelUpVFX Niagara system.
5. Confirm the level-up Niagara system is visible at Mike's position and does not obscure the HUD; verify the sound is mixed below combat/dialogue priority.
6. Confirm a level increase plays the centered banner once, with scale/fade timing, and a refresh without a new level does not replay it.
7. Confirm multiple levels gained in one XP award show the final reached level and do not crash or spam unbounded effects.

## Display matrix

| Target | Resolution | Required checks |
|---|---:|---|
| 1080p | 1920×1080 | Canvas fit, legible labels, no clipping, scroll area usable |
| 1440p | 2560×1440 | Design-canvas baseline, spacing and type hierarchy |
| 4K | 3840×2160 | Text and icon legibility, scaling, no oversized empty margins |
| Ultrawide | 3440×1440 | Centering, no clipped panels, usable horizontal class row |
| 16:10 | 2560×1600 | Vertical fit and scroll behavior |
| Windowed | 1280×720 | Minimum supported size, input targets and scrolling |

Capture screenshots for every target. Record UI scale, OS display scaling, GPU and window mode. The scale-to-fit root is implemented but these visual checks are not yet complete.

## Controller and keyboard matrix

- Xbox-style controller: D-pad and left-stick focus movement; A activates; B closes; Menu/Start toggles the menu.
- PlayStation-style controller: D-pad and left-stick focus movement; Cross activates; Circle closes; Options toggles the menu.
- Keyboard: Tab opens/closes; Escape closes; Enter activates focused controls.
- Mouse: class, slot and skill controls respond; pointer remains visible while menu is open.
- Safehouse: class row receives initial focus and class changes are enabled only while inside station overlap.
- Field: class row is disabled; initial focus falls to the skill slots.
- Skill list: focus can reach all available unlock/equip buttons, including items below the visible scroll region.
- Back: returns to gameplay input mode, hides cursor, and restores gameplay control.
- Downed state: menu closes and cannot be reopened while Mike is downed or killed.

Record each controller, platform, result, and any focus-trap or focus-loss issue. Do not mark a control as verified based on source inspection alone.

## Acceptance

- Editor target compiles with UHT and UBT without errors.
- Menu opens/closes and gameplay input mode is restored.
- All required display sizes render without clipping or unreadable text.
- Every controller action works on both supported controller families.
- Level-up banner, audio and Niagara effect trigger correctly; missing optional assets fail gracefully.
- No level-up event is replayed by ordinary menu refresh.
- Packaged Windows build repeats the critical checks.


## Repository readiness constraints

The current repository root contains no Content directory and no authored `.umap` test level. A successful editor-target compile would validate C++/UHT integration but would not produce a playable campaign level. `Tools/Build/Build-UE54.ps1` provides a repeatable Windows build command and optional editor launch. Use `UE54_ROOT` to point to the local Unreal Engine 5.4 installation, or pass `-EngineRoot`. The optional `-LaunchEditor` switch launches the project after a successful compile. Gameplay, viewport-resolution, UMG interaction and controller checks still require a real test map, player start, GameMode/input setup and controller hardware.
