#include "OWWarMachineChapterObjective.h"

#include "OWCampaignDirector.h"
#include "OWSupremeWarMachine.h"

AOWWarMachineChapterObjective::AOWWarMachineChapterObjective()
{
    PrimaryActorTick.bCanEverTick = false;
}

bool AOWWarMachineChapterObjective::BeginBossObjective()
{
    if (bStarted || bComplete || !IsValid(WarMachine) || !IsValid(CampaignDirector) ||
        RequiredBeatId != FName(TEXT("WarMachineBoss")) ||
        CampaignDirector->GetCurrentChapterNumber() != 3 ||
        CampaignDirector->GetCurrentBeatId() != RequiredBeatId)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("Chapter 3 War Machine objective requires the exact WarMachineBoss campaign beat and valid references."));
        return false;
    }

    bStarted = true;
    WarMachine->OnWarMachineDefeatedNative.AddUniqueDynamic(
        this, &AOWWarMachineChapterObjective::HandleWarMachineDefeated);

    if (WarMachine->IsDefeated())
    {
        HandleWarMachineDefeated(WarMachine);
    }
    return true;
}

void AOWWarMachineChapterObjective::HandleWarMachineDefeated(
    AOWSupremeWarMachine* DefeatedMachine)
{
    if (!bStarted || bComplete || DefeatedMachine != WarMachine ||
        !IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != 3 ||
        CampaignDirector->GetCurrentBeatId() != RequiredBeatId)
    {
        return;
    }

    const bool bAccepted = CampaignDirector->CompleteCurrentBeat(RequiredBeatId);
    if (!bAccepted)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("War Machine was defeated, but Chapter 3 progression rejected the boss beat."));
        OnWarMachineBossProgressionResolved.Broadcast(false);
        return;
    }

    bComplete = true;
    WarMachine->OnWarMachineDefeatedNative.RemoveDynamic(
        this, &AOWWarMachineChapterObjective::HandleWarMachineDefeated);
    OnWarMachineBossDefeated();
    OnWarMachineBossProgressionResolved.Broadcast(true);
}
