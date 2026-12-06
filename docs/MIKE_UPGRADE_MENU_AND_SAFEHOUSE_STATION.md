# Mike's Upgrade Menu and Safehouse Class Station

## Runtime menu

`UOWUpgradeMenuWidget` is a native UMG `UUserWidget` that builds its layout at runtime. It can be used as-is or subclassed by a project UMG Blueprint for art direction and animation. The native presentation uses a dark navy command-console frame, electric-blue information hierarchy and high-contrast progression highlights. Each specialization has its own color-coded emblem and identity card; each ability has a distinct glyph plate. A responsive 2560×1440 design canvas scales to fit the viewport, including 4K output and narrower aspect ratios. Newly unlocked ability cards receive a short green pulse highlight.

The menu presents:
- Mike's current level, XP progress bar, XP required for the next level and unspent skill points.
- Four specialization selectors with a short class identity description.
- Current class and whether class switching is authorized at a safehouse station.
- Four skill slots showing their currently equipped ability; selecting a slot changes the destination for the next equip action.
- The two skill cards belonging to the active specialization, with description, unlock level, point cost, locked/unlocked/passive status, and an action to unlock or equip.
- Passive skills are explicitly labeled and activate automatically when unlocked; they are not placed into an active slot.
- Close button and Escape key handling.

The menu can be opened/toggled with Tab during gameplay. It uses Game-and-UI input mode and shows the mouse cursor. Closing it returns to game-only input and hides the cursor. XP rewards granted through `AOWPlayerCharacter::AwardCampaignXP` refresh an open menu immediately.

## Safehouse class selection station

`AOWClassSelectionStation` is a placeable actor with a configurable overlap volume and display name. When Mike enters the volume, it enables `UOWPlayerUpgradeComponent::SetClassSelectionAvailable(true)`; leaving disables the gate. An open upgrade menu refreshes immediately on entry/exit so specialization buttons become enabled or disabled correctly.

Place this actor inside a safehouse or LETHAL briefing room. Adjust the overlap volume to cover the intended class-selection interaction area. The station is a functional access gate; the physical console, interaction animation, station lighting, audio and room dressing are authored separately.

## Controls

- Tab: open/close upgrade menu.
- Escape: close menu.
- Mouse: choose specialization, skill, and slot.
- Gamepad Menu/Start button: open/close the upgrade menu.
- D-pad or left stick: move focus between available controls; A / bottom face button: activate the focused control.
- B / right face button: close the menu; Escape also closes it.
- Initial focus lands on the class row at a safehouse, or the skill-slot row elsewhere. Disabled class selectors are skipped by normal UI navigation.
- 1–4: activate the four equipped active abilities (existing mapping).
- Class switching is enabled only while Mike overlaps an `AOWClassSelectionStation`.

## Implementation notes

Files:
- `Source/EndOfWorld/Public/OWUpgradeMenuWidget.h`
- `Source/EndOfWorld/Private/OWUpgradeMenuWidget.cpp`
- `Source/EndOfWorld/Public/OWClassSelectionStation.h`
- `Source/EndOfWorld/Private/OWClassSelectionStation.cpp`

The module now depends on UMG, Slate and SlateCore. The player character owns the menu instance while it is open. The native menu builds its widget tree dynamically and needs no pre-authored Widget Blueprint to display.

## Remaining production work

- Replace native emblem/glyph artwork with final commissioned class portraits and production icon textures; assign and tune the level-up sound and Niagara assets in a Widget Blueprint; complete controller remapping.
- Validate gamepad directional navigation, confirmation and Back behavior on supported controllers; add remapping and accessibility scaling.
- Add safehouse meshes, station interaction animation and environmental presentation.
- Consider responsive layout testing at 16:9, ultrawide and 4K UI scale.
- Run Unreal Header Tool, UnrealBuildTool, UE5.4 editor validation and packaged input/UI tests; inspect at 2560×1440, 3840×2160 and 3440×1440.

No Unreal Engine 5.4 compile or in-editor visual test has yet been performed. The C++ widget and station should be treated as uncompiled until those checks pass.


## Visual interface production pass

The native UMG screen now uses a 2560×1440 design canvas inside a scale-to-fit root, with class identity cards, unique color-coded specialization emblems, individual ability glyph plates, and a brief green pulse on newly unlocked ability cards. These are lightweight native UI symbols rather than finished character portrait artwork or imported texture assets. The pass is intended to establish the final layout and information hierarchy before production art is commissioned/imported. No visual result is claimed until the screen is opened and checked in UE5.4 at 1080p, 1440p, 4K and ultrawide resolutions.


## Level-up presentation hooks

A level gain now triggers a 2.4-second centered banner with a brief scale-in and fade-out. The widget exposes optional LevelUpSound and LevelUpVFX assets for assignment in a UMG Blueprint subclass: the sound plays as a 2D UI cue and the Niagara system is spawned at Mike's current world position. If either asset is unassigned, the banner still plays and the missing media is safely skipped. The repository does not yet contain a final authored level-up sound or Niagara asset; the asset slots must be populated in the editor. This presentation is triggered by the widget observing an increased player level during refresh.


## Gameplay level-up notification

Level-up feedback is no longer dependent on the upgrade menu being open. `AOWPlayerCharacter::AwardCampaignXP` creates or reuses a separate `UOWLevelUpNotificationWidget` whenever an XP award increases Mike's level. The notification sits above the normal menu/HUD layer and can be subclassed to assign a dedicated sound and Niagara effect. If a second level-up occurs while the notification is visible, the same widget updates to the newest level and restarts its animation. When the upgrade menu is already open, its own banner presents the level-up and the standalone HUD notification is suppressed to avoid duplicate overlays.


Controller focus correction: initial focus now skips disabled skill-action buttons and searches for the first enabled action, preventing the first locked ability from becoming the initial gamepad focus target.


## Reproducible UE5.4 build entry point

On Windows with Unreal Engine 5.4 installed, run PowerShell from the repository root:

```powershell
$env:UE54_ROOT = 'C:\Program Files\Epic Games\UE_5.4'
.\Tools\Build\Build-UE54.ps1
```

To compile and then launch the project in the editor:

```powershell
.\Tools\Build\Build-UE54.ps1 -LaunchEditor
```

The script builds the `EndOfWorldEditor` Win64 Development target. It does not claim a gameplay test: the repository currently has no Content directory or authored test map. A playable test map and configured input/GameMode are prerequisites for in-editor controller validation.
