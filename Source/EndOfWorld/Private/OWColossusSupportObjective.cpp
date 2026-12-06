#include "OWColossusSupportObjective.h"

#include "OWColossusBoss.h"
#include "OWCampaignDirector.h"
#include "OWColossusSupportEmitter.h"

AOWColossusSupportObjective::AOWColossusSupportObjective()
{
    PrimaryActorTick.bCanEverTick = false;
}

bool AOWColossusSupportObjective::BeginSupportObjective()
{
    if (bStarted || !IsValid(Colossus) || !IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != 2 ||
        CampaignDirector->GetCurrentBeatId() != CampaignBeatId ||
        CampaignBeatId != FName(TEXT("BreakTheArmor")) || RequiredEmitters.IsEmpty())
    {
        UE_LOG(LogTemp, Warning,
            TEXT("Colossus support objective requires Chapter 2 / BreakTheArmor and valid boss, campaign director and emitters."));
        return false;
    }

    TSet<AOWColossusSupportEmitter*> UniqueEmitters;
    for (AOWColossusSupportEmitter* Emitter : RequiredEmitters)
    {
        if (!IsValid(Emitter))
        {
            UE_LOG(LogTemp, Warning, TEXT("Colossus support objective rejected: emitter list contains an invalid actor."));
            return false;
        }
        if (UniqueEmitters.Contains(Emitter))
        {
            UE_LOG(LogTemp, Warning, TEXT("Colossus support objective rejected: duplicate emitter assignment."));
            return false;
        }
        UniqueEmitters.Add(Emitter);
    }

    if (!Colossus->IsEncounterActive() && !Colossus->StartEncounter())
    {
        return false;
    }

    bStarted = true;
    for (AOWColossusSupportEmitter* Emitter : RequiredEmitters)
    {
        if (Emitter->IsDisabled())
        {
            DisabledEmitters.Add(Emitter);
        }
        else
        {
            Emitter->OnEmitterDisabled.AddUniqueDynamic(this, &AOWColossusSupportObjective::HandleEmitterDisabled);
        }
    }

    OnSupportEmitterCountChanged.Broadcast(GetRemainingEmitterCount());
    if (GetRemainingEmitterCount() == 0)
    {
        CompleteSupportNetwork();
    }
    return true;
}

int32 AOWColossusSupportObjective::GetRemainingEmitterCount() const
{
    return FMath::Max(0, RequiredEmitters.Num() - DisabledEmitters.Num());
}

void AOWColossusSupportObjective::HandleEmitterDisabled(AOWColossusSupportEmitter* Emitter)
{
    if (!bStarted || bComplete || !IsValid(Emitter) || !RequiredEmitters.Contains(Emitter))
    {
        return;
    }

    DisabledEmitters.Add(Emitter);
    const int32 Remaining = GetRemainingEmitterCount();
    OnSupportEmitterCountChanged.Broadcast(Remaining);
    if (Remaining == 0)
    {
        CompleteSupportNetwork();
    }
}

void AOWColossusSupportObjective::CompleteSupportNetwork()
{
    if (bComplete || !IsValid(Colossus) || !Colossus->IsEncounterActive())
    {
        return;
    }

    // The campaign director is the single authority for objective order. Do not
    // expose the boss weak point unless it accepts the exact expected beat.
    if (!IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != 2 ||
        CampaignDirector->GetCurrentBeatId() != CampaignBeatId ||
        !CampaignDirector->CompleteCurrentBeat(CampaignBeatId))
    {
        UE_LOG(LogTemp, Warning,
            TEXT("Colossus support network is disabled, but campaign progression rejected BreakTheArmor; weak point remains closed."));
        return;
    }

    bComplete = true;
    OnSupportNetworkDisabled.Broadcast(0);
    Colossus->ExposeWeakPoint(WeakPointExposureSeconds);
}
