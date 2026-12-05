# Chapter 1 Unreal Engine Integration Checklist

This document is the handoff from the C++ gameplay foundation to the Unreal Editor content pass. The source classes are scaffolding; they do not create a finished level, art, animation, audio, cinematics, or packaged game by themselves.

## Required project setup

- Open `END_OF_WORLD.uproject` in Unreal Engine 5.4 on Windows.
- Generate project files and compile the `EndOfWorldEditor` target.
- Resolve every Unreal Header Tool, C++, linker, Blueprint, and asset-reference error before content production.
- Create a playable GameMode using the Mike player Blueprint and a configured PlayerController.
- Create Blueprint children for player, each squad member, Supreme infantry roles, boss actors, objective triggers, checkpoint volumes, and Chapter 1 director.
- Configure a NavMeshBoundsVolume covering every AI combat and squad movement area; build navigation and verify it in the editor.
- Create a persistent level plus streamed city districts or authored sublevels; maintain a safe, readable route through destruction set pieces.

## Player controls

The legacy input mappings in `Config/DefaultInput.ini` currently include:
- WASD: move; mouse: look.
- Left mouse: fire current weapon.
- Q: cycle unlocked weapons.
- F: ordinary melee.
- E: Nuke Thermal Blade execution.
- Space: dodge.
- Right mouse: block.
- Left Shift: sprint.
- G: throw grenade.

The code also listens for a `FireMissile` action, but the normal intended flow is to select Missile Launcher and press Fire. Verify and remap controls in the project's chosen Enhanced Input or legacy input setup before release.

## Player and weapon Blueprint integration

- Assign Mike's production skeleton, mesh, Animation Blueprint, camera tuning, collision, and movement settings.
- Implement weapon meshes, attachment sockets, muzzle/beam effects, sound, recoil, hit markers, impact effects, and weapon-specific animations.
- Implement Blueprint projectile actors for grenade and missile requests. The C++ character currently broadcasts requests; it does not spawn projectile actors itself.
- Grenades have a recharge cooldown, not finite ammunition. All player ammunition remains unlimited.
- Missile firing is gated by selecting the Missile Launcher and has a cadence cooldown.
- Add campaign unlock events for shotgun, sniper rifle, automatic machine gun, and missile launcher; persist unlocked weapons through the save subsystem.
- Implement a true continuous laser beam if desired; current rifle/laser firing uses line traces.
- Add melee combo windows, block/parry timing, dodge invulnerability rules, and animation-notify-driven blade execution. Do not present the execution as a finished visual split until the authored mesh/animation/VFX exist.

## LETHAL squad setup

- Create role-specific Blueprint children for Andre, Marcello, Hank, and Sofia; configure Marshall as command/support rather than automatically placing him in the field squad.
- Do not add Nora to the active squad before the Chapter 6 alliance.
- Assign skeletal meshes, Animation Blueprints, weapon meshes, audio, and role values.
- Place/spawn squad members with AI possession and ensure navigation data is available.
- Wire `OnSquadWeaponFired` and `OnSquadCommandChanged` to weapon presentation, animation, audio, and tactical feedback.
- Expose Follow, Engage Target, and Hold commands through a command wheel or contextual UI.
- Add cover selection, suppression, flanking, friendly-fire handling, formation recovery, revive/rescue, and mission-specific squad behavior. These are not implemented in the current first-pass squad AI.

## Enemy and encounter integration

- Create Blueprint variants for melee assault and ranged suppressor Supreme infantry.
- Assign perception, collision, navigation, animation, telegraph, hit reaction, and death assets.
- Tune AI windup/cooldown/ranges and test telegraphs at multiple distances.
- Build encounter templates with different enemy roles, entry routes, hazards, and reinforcements; avoid repeating the same composition in consecutive fights.
- Add dedicated AI and phase logic for the Carrier and later bosses; the existing Brood and other boss classes are not a substitute for complete boss content.

## Chapter 1 progression wiring

Place one `AOWChapterOneDirector` and connect its events to the eight beats in order:
1. CityInvasion
2. CivilianRescue
3. LethalAssembles
4. HoldTheLine
5. HelicopterFireSupport
6. ArmoredConvoy
7. CarrierApproach
8. InvasionCarrierBoss

Use `AOWMissionObjectiveTrigger` actors to signal authored objective completion. Connect each objective's completion to `CompleteBeat` with the exact active beat ID. Build the city, civilian rescue sequence, LETHAL assembly, defensive battle, active helicopter gunnery, convoy ambush, carrier approach, and Carrier boss arena as actual playable content. The director currently sequences events; it does not create these set pieces automatically.

## Checkpoint/save integration

Use `UOWCampaignSaveSubsystem` from the Game Instance:
- At an authored safe checkpoint, call `SaveCheckpoint(Player, CheckpointId, ChapterIndex, CompletedObjectives)`.
- At continue/load, call `LoadLatestCheckpoint(Player, OutCheckpointId, OutChapterIndex, OutCompletedObjectives)`.
- The current version stores one campaign slot with format version, chapter, checkpoint ID, player transform, health, unlocked weapons, active weapon, and completed objective IDs.
- The subsystem is synchronous and currently stores player/campaign checkpoint data only. It does not serialize enemy positions, destruction states, cinematic state, squad positions, world actors, or arbitrary Blueprint variables. Reconstruct those from the checkpoint/objective state or extend the save schema before relying on them.
- Test save creation, overwrite, missing/corrupt data, version mismatch, death/reload, and loading at each authored checkpoint.

## Cinematics and presentation

- Build the opening GENESIS reveal, Todd's private time-travel observation, public lie, three-year time jump, and invasion arrival using Sequencer, authored animation, facial performance, voice, sound, and camera work.
- Keep Todd's Project HUMAN EVOLUTION and GENESIS betrayal secret from all characters throughout the first three parts; do not leak the secret through dialogue, logs, HUD, or environmental text.
- Keep the public three-year montage optimistic and free of explicit betrayal foreshadowing.
- Transfer control to Mike promptly when the invasion begins.

## Verification gate

Before calling Chapter 1 playable:
- Compile Development Editor and Development Windows targets in UE 5.4.
- Open the project and all authored maps without missing assets or Blueprint compile errors.
- Test every input, weapon, unlimited-ammo behavior, grenade recharge, missile cadence, execution interruption, squad command, enemy telegraph, objective sequence, and checkpoint load.
- Play Chapter 1 from opening cinematic through the Carrier encounter.
- Test route readability, navigation, civilian rescue, destruction triggers, performance, frame pacing, memory, and crash recovery.
- Package a Windows build and test it on a clean machine.
- Record engine version, build configuration, test environment, results, and known issues.

**Current verification status:** No Unreal Engine 5.4 compile, editor launch, gameplay run, or Windows package has been performed from the current development environment. All such results remain pending an Unreal-capable Windows environment.
