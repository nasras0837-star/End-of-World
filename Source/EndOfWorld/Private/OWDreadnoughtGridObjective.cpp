#include "OWDreadnoughtGridObjective.h"

#include "OWCampaignDirector.h"

AOWDreadnoughtGridObjective::AOWDreadnoughtGridObjective()
{
    PrimaryActorTick.bCanEverTick = false;
    RequiredNodeIds = {
        FName(TEXT("GridNodeA")),
        FName(TEXT("GridNodeB")),
        FName(TEXT("GridNodeC"))
    };
}

bool AOWDreadnoughtGridObjective::BeginGridObjective()
{
    if (bActive || bComplete || !IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != 4 ||
        CampaignDirector->GetCurrentBeatId() != FName(TEXT("BreakDeploymentGrid")))
    {
        return false;
    }

    TSet<FName> UniqueIds;
    for (const FName NodeId : RequiredNodeIds)
    {
        if (NodeId.IsNone() || UniqueIds.Contains(NodeId))
        {
            return false;
        }
        UniqueIds.Add(NodeId);
    }
    if (RequiredNodeIds.Num() != 3)
    {
        return false;
    }

    bActive = true;
    OnDeploymentGridBegan();
    return true;
}

bool AOWDreadnoughtGridObjective::RegisterGridNodeDisabled(FName NodeId)
{
    if (!bActive || bComplete || NodeId.IsNone() ||
        !RequiredNodeIds.Contains(NodeId) || DisabledNodeIds.Contains(NodeId) ||
        !IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != 4 ||
        CampaignDirector->GetCurrentBeatId() != FName(TEXT("BreakDeploymentGrid")))
    {
        return false;
    }

    DisabledNodeIds.Add(NodeId);
    if (GetRemainingGridNodes() != 0)
    {
        OnGridNodeDisabled.Broadcast(NodeId, GetRemainingGridNodes());
        return true;
    }

    if (!CampaignDirector->CompleteCurrentBeat(FName(TEXT("BreakDeploymentGrid"))))
    {
        DisabledNodeIds.Remove(NodeId);
        return false;
    }
    OnGridNodeDisabled.Broadcast(NodeId, 0);

    bComplete = true;
    bActive = false;
    OnDeploymentGridCompleted();
    return true;
}

int32 AOWDreadnoughtGridObjective::GetRemainingGridNodes() const
{
    return FMath::Max(0, RequiredNodeIds.Num() - DisabledNodeIds.Num());
}
