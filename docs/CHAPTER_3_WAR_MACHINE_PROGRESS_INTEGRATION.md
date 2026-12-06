# Chapter 3 — War Machine Boss Progression

`AOWWarMachineChapterObjective` connects the existing Supreme war-machine defeat event to the exact Chapter 3 campaign beat.

## Runtime contract

- Configure the War Machine actor and shared campaign director on the placed objective actor.
- Call `BeginBossObjective` when the War Machine encounter is introduced.
- Startup is rejected unless the campaign is on Chapter 3 / `WarMachineBoss`.
- The objective binds to `OnWarMachineDefeatedNative`; if the machine is already defeated at activation, it resolves immediately.
- Only the configured War Machine can complete the beat.
- The director must accept the exact beat before the objective broadcasts success. A rejected progression does not mark this objective complete.

## Integration boundary

This bridge does not implement the War Machine's modular component damage, weapon-mode changes, support-machine deployment, factory arena, search-directive data recovery, or Brood's later ambush. Those are separate gameplay systems and authored encounters. Do not configure a second actor or the War Machine encounter director to complete `WarMachineBoss`; this objective owns that beat.

Static source review only. No UE5.4 compile/UHT, editor, map or gameplay test has been run.
