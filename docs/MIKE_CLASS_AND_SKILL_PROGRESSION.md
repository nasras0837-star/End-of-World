# Mike Fate — Class, Level and Skill Progression

## Design goals

Mike's upgrades should change how the player approaches combat, not simply inflate damage numbers. Progression is earned through meaningful campaign objectives and optional story tasks. The four specializations are combat approaches for Mike, not separate playable characters. His identity, unlimited ammunition rule, core arsenal and campaign role remain unchanged.

## Core progression

- Mike begins at Level 1 with 0 XP and no unspent skill points.
- Maximum level: 30.
- Level 1 to 2 requires 100 XP. Each later level requires 75 more XP than the previous level: 100, 175, 250, 325, and so on.
- Each level gained grants one skill point.
- Every skill currently costs one point.
- Each specialization has two launch skills: one available from Level 2 and one from Level 5.
- The player can change specialization only while the class-selection station is enabled. The safehouse/briefing Blueprint calls `SetClassSelectionAvailable(true)` while Mike is at the station and disables it on exit. `SelectClass` rejects changes outside that window. Unlocked skills are retained when switching classes, incompatible equipped skills are cleared, and only the selected class's skills can be equipped and activated. Passive class bonuses are active only while their specialization is selected.
- Four active skill slots are available. Passive skills take effect when unlocked and do not need an active slot.
- XP is granted by completed Chapter 1 mission stages using each stage's editable ExperienceReward (default 100 XP). Optional objectives and other campaign chapters can grant XP by calling AOWPlayerCharacter::AwardCampaignXP with a meaningful reason ID.

Suggested reward tuning (designer guidance, not hard-coded rewards):
- Standard story objective: 100 XP.
- Significant rescue / optional objective: 75–125 XP.
- Major encounter / chapter climax: 200–300 XP.
- Boss defeat: 300–500 XP.
Avoid farming repeatable enemy spawns for progression; reward authored milestones, first-time encounters and consequential optional tasks.

## Specializations and skills

### Vanguard — aggressive frontline breaker
- **Kinetic Rush** (Level 2): Mike surges forward, damaging enemies caught along a 900 cm sweep, then launches through the lane. 85 base damage; 12-second cooldown.
- **Groundbreaker** (Level 5): close-range radial impact centered on Mike. 110 base damage within 550 cm; 18-second cooldown.

### Phantom — precision, evasion and executions
- **Phase Dodge** (Level 2): brief 1.25-second phase-protection window that negates incoming damage; 16-second cooldown.
- **Executioner Focus** (Level 5, passive): expands the Nuke Thermal Blade execution eligibility threshold from 45% to 60% target health. Does not make bosses or excluded story characters executable.

### Tactician — weapon mastery and battlefield pressure
- **Overdrive** (Level 2): 10 seconds of 1.5× ranged and melee damage; 25-second cooldown.
- **Shockwave Grenade** (Level 5): immediate radial shockwave around Mike, dealing 95 base damage within 475 cm; 14-second cooldown. Blueprint presentation should sell this as a Nuke Thermal pulse/impact, not an ammo-consuming grenade.

### Survivor — endurance and recovery
- **Adrenal Surge** (Level 2): restores up to 100 health, never exceeding current maximum health; 30-second cooldown.
- **Iron Will** (Level 5, passive): reduces incoming damage by 15%, stacking multiplicatively with the existing block mitigation rather than replacing it.

## Runtime and Blueprint integration

Runtime component: `UOWPlayerUpgradeComponent`, attached to `AOWPlayerCharacter`.

Blueprint-callable functions:
- `AwardExperience(Amount, Reason)`
- `SelectClass(NewClass)`
- `UnlockSkill(Skill)`
- `EquipSkill(Skill, Slot)`
- `ActivateEquippedSkill(Slot)`
- `RestoreProgress(...)` (save system use)

Player-facing bridge:
- `AOWPlayerCharacter::AwardCampaignXP(Amount, Reason)`
- `AOWPlayerCharacter::GetUpgradeComponent()`
- `AOWPlayerCharacter::HealFromUpgrade(Amount)`

Four keyboard skill actions are bound to 1, 2, 3 and 4. Existing gamepad bindings were deliberately left unchanged to avoid collisions with melee, weapon switching, grenade, execution and sprint. A proper gamepad skill-wheel / remapping UI remains to be authored.

Blueprint queries expose skill eligibility and required level, while events provide progression changes, XP award reason, class changes, skill unlocks, activation and cooldown presentation. Ability damage filters to Supreme, alien, war-machine, aerial and carrier hostiles (or actors explicitly tagged Hostile), and checks line of sight so squadmates/civilians are not hit by the new radial or rush attacks. Use these APIs/events to build the skill-tree screen, XP bar, level-up feedback, skill icons, cooldown HUD, animation montages, camera effects, sound and Niagara effects.

## Chapter 1 reward integration

Each `FOWChapterOneMissionStage` now has an editable `ExperienceReward` field, default 100. When the mission flow accepts completion of the stage with the campaign director, it awards that XP to the player character using the stage BeatId as the reason. Designers can tune major rescue, defense, boss and aftermath stages independently. Set the reward to zero for any stage that should not grant XP.

Optional objectives not directly owned by the mission-flow stage list should award XP explicitly through `AwardCampaignXP` only after their real success condition and consequence have been accepted.

## Save compatibility

Campaign save format is now version 2 and stores level, current XP, unspent skill points, selected class, unlocked skills and four equipped slots. The loader accepts version 1 saves and migrates them to Level 1 / 0 XP / 0 points / Vanguard / no unlocked skills, preserving existing health, weapons, checkpoint and objective progress. New checkpoint and autosave writes use version 2.

## Balance and canon safeguards

- Mike and LETHAL retain unlimited ammunition. Skills do not consume ammo, magazines or pickups.
- Active skills use cooldowns to pace powerful effects; cooldowns are not ammunition.
- Skill damage, radius, duration and cooldown values are exposed for tuning.
- Skill effects must not trivialize boss mechanics, story objectives or the three-strike recovery system.
- Skills should have distinct animation, sound, VFX, camera and enemy reaction identities.
- Do not unlock story weapons or reveal Todd's secret GENESIS plans through the upgrade system.

## Current implementation boundary

Implemented in C++: XP/level calculations, one point per level, four class trees, skill unlock validation, class-gated equipment, four active slots, six active abilities, two passive upgrades, cooldown tracking, direct combat effects, XP awards on Chapter 1 stage completion, and version-2 save persistence with version-1 migration.

Still required: skill-tree and class-selection UI, safehouse-only class switching enforcement, XP reward tuning across all ten chapters, optional objective and boss reward wiring, gamepad remapping/wheel, production animations/montages, Niagara/audio/camera presentation, combat balance and playtesting.

No Unreal Header Tool, UnrealBuildTool, UE5.4 editor, packaged build or gameplay test has been run. Treat the C++ work as uncompiled until those checks are completed.
