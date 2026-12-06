#include "OWColossusChapterObjective.h"

#include "OWCampaignDirector.h"
#include "OWColossusBoss.h"

AOWColossusChapterObjective::AOWColossusChapterObjective()
{
    PrimaryActorTick.bCanEverTick = false;
}

bool AOWColossusChapterObjective::BindToColossus()
{
    if (bBound || !IsValid(Colossus) || !IsValid(CampaignDirector))
    {
        return false;
    }

    Colossus->OnColossusDefeated.AddUniqueDynamic(
        this, &AOWColossusChapterObjective::HandleColossusDefeated);
    bBound = true;

    // Supports an actor bound after the boss was already defeated in a restored/test state.
    if (Colossus->IsDefeated())
    {
        HandleColossusDefeated(Colossus);
    }
    return true;
}

void AOWColossusChapterObjective::HandleColossusDefeated(AOWColossusBoss* DefeatedBoss)
{
    if (DefeatedBoss != Colossus || !IsValid(CampaignDirector))
    {
        return;
    }

    const bool bAccepted = CampaignDirector->GetCurrentChapterNumber() == 2 &&
        CampaignDirector->GetCurrentBeatId() == FName(TEXT("TheLastStand")) &&
        CampaignDirector->CompleteCurrentBeat(FName(TEXT("TheLastStand")));
    OnColossusDefeatProgression.Broadcast(bAccepted);
    if (!bAccepted)
    {
        UE_LOG(LogTemp, Warning, TEXT("Colossus defeated, but campaign progression was not on Chapter 2 / TheLastStand. No beat was skipped."));
    }
}
