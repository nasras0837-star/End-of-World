#include "OWArtemisRelayObjective.h"

#include "OWCampaignDirector.h"

AOWArtemisRelayObjective::AOWArtemisRelayObjective()
{
    PrimaryActorTick.bCanEverTick = false;
    RequiredRelayIds = {
        FName(TEXT("RelayControlRoom")),
        FName(TEXT("RelayClimbNode")),
        FName(TEXT("RelayTimedNode"))
    };
}

bool AOWArtemisRelayObjective::BeginRelayNetwork()
{
    if (bActive || bComplete || !IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != 8 ||
        CampaignDirector->GetCurrentBeatId() != FName(TEXT("RelayNetwork")) ||
        RequiredRelayIds.Num() != 3)
    {
        return false;
    }

    TSet<FName> UniqueIds;
    for (const FName RelayId : RequiredRelayIds)
    {
        if (RelayId.IsNone() || UniqueIds.Contains(RelayId))
        {
            return false;
        }
        UniqueIds.Add(RelayId);
    }

    bActive = true;
    OnRelayNetworkBegan();
    return true;
}

bool AOWArtemisRelayObjective::RegisterRelayDisabled(FName RelayId)
{
    if (!bActive || bComplete || RelayId.IsNone() ||
        !RequiredRelayIds.Contains(RelayId) || DisabledRelays.Contains(RelayId) ||
        !IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != 8 ||
        CampaignDirector->GetCurrentBeatId() != FName(TEXT("RelayNetwork")))
    {
        return false;
    }

    DisabledRelays.Add(RelayId);
    if (GetRemainingRelays() != 0)
    {
        OnRelayDisabled.Broadcast(RelayId, GetRemainingRelays());
        return true;
    }

    if (!CampaignDirector->CompleteCurrentBeat(FName(TEXT("RelayNetwork"))))
    {
        DisabledRelays.Remove(RelayId);
        return false;
    }

    bComplete = true;
    bActive = false;
    OnRelayDisabled.Broadcast(RelayId, 0);
    OnRelayNetworkCompleted();
    return true;
}

int32 AOWArtemisRelayObjective::GetRemainingRelays() const
{
    return FMath::Max(0, RequiredRelayIds.Num() - DisabledRelays.Num());
}
