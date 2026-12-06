#include "OWChaosDualOperationProgression.h"

#include "OWCampaignDirector.h"

namespace
{
    const FName SilenceFacility(TEXT("SilenceFacility"));
    const FName ControlTheField(TEXT("ControlTheField"));
    const FName HelChamber(TEXT("HelChamber"));
    const FName HelDefeated(TEXT("HelDefeated"));
    const FName InterOperationRegroup(TEXT("InterOperationRegroup"));
    const FName ExecutionYard(TEXT("ExecutionYard"));
    const FName BreakTheFormation(TEXT("BreakTheFormation"));
    const FName CruelsChallenge(TEXT("CruelsChallenge"));
    const FName CruelDefeated(TEXT("CruelDefeated"));
    const FName FinalRoute(TEXT("FinalRoute"));
}

void AOWChaosDualOperationProgression::BeginPlay()
{
    Super::BeginPlay();
    if (IsValid(CampaignDirector))
    {
        CampaignDirector->OnBeatStarted.AddUniqueDynamic(this, &AOWChaosDualOperationProgression::HandleCampaignBeatStarted);
        RestoreProgressFromCampaign();
    }
}

void AOWChaosDualOperationProgression::HandleCampaignBeatStarted(int32 ChapterNumber, FName BeatId, int32 BeatIndex)
{
    if (ChapterNumber == 9) RestoreProgressFromCampaign();
}

void AOWChaosDualOperationProgression::RestoreProgressFromCampaign()
{
    if (!IsValid(CampaignDirector) || CampaignDirector->GetCurrentChapterNumber() != 9) return;
    const TArray<FName> Completed = CampaignDirector->GetCompletedBeatIds();
    bHelDefeated = Completed.Contains(HelDefeated);
    bCruelDefeated = Completed.Contains(CruelDefeated);
    if (Completed.Contains(ControlTheField))
    {
        HelEmittersDisabled.Add(FName(TEXT("HelEmitterOne")));
        HelEmittersDisabled.Add(FName(TEXT("HelEmitterTwo")));
        HelEmittersDisabled.Add(FName(TEXT("HelEmitterThree")));
    }
    if (Completed.Contains(BreakTheFormation))
    {
        DeploymentLanesDisabled.Add(FName(TEXT("DeploymentLaneNorth")));
        DeploymentLanesDisabled.Add(FName(TEXT("DeploymentLaneSouth")));
    }
}

AOWChaosDualOperationProgression::AOWChaosDualOperationProgression()
{
    PrimaryActorTick.bCanEverTick = false;
}

bool AOWChaosDualOperationProgression::IsOnBeat(FName BeatId) const
{
    return IsValid(CampaignDirector) &&
        CampaignDirector->GetCurrentChapterNumber() == 9 &&
        CampaignDirector->GetCurrentBeatId() == BeatId;
}

bool AOWChaosDualOperationProgression::CompleteBeat(FName BeatId)
{
    return IsOnBeat(BeatId) && CampaignDirector->CompleteCurrentBeat(BeatId);
}

bool AOWChaosDualOperationProgression::ConfirmSilenceFacilityEntered()
{
    if (!CompleteBeat(SilenceFacility))
    {
        return false;
    }
    OnSilenceFacilityEntered();
    return true;
}

bool AOWChaosDualOperationProgression::RegisterHelEmitterDisabled(FName EmitterId)
{
    static const TArray<FName> Required = {
        FName(TEXT("HelEmitterOne")),
        FName(TEXT("HelEmitterTwo")),
        FName(TEXT("HelEmitterThree"))
    };
    if (!IsOnBeat(ControlTheField) || !Required.Contains(EmitterId) ||
        HelEmittersDisabled.Contains(EmitterId))
    {
        return false;
    }

    HelEmittersDisabled.Add(EmitterId);
    OnOperationActionProgress.Broadcast(EmitterId, Required.Num() - HelEmittersDisabled.Num());
    if (HelEmittersDisabled.Num() == Required.Num() &&
        !CompleteBeat(ControlTheField))
    {
        HelEmittersDisabled.Remove(EmitterId);
        return false;
    }
    return true;
}

bool AOWChaosDualOperationProgression::BeginHelChamber()
{
    if (HelEmittersDisabled.Num() != 3 || !CompleteBeat(HelChamber))
    {
        return false;
    }
    OnBossEncounterStarted.Broadcast(HelChamber, 0);
    OnHelBossEncounterStarted();
    return true;
}

bool AOWChaosDualOperationProgression::NotifyHelDefeated()
{
    if (bHelDefeated || !CompleteBeat(HelDefeated))
    {
        return false;
    }
    bHelDefeated = true;
    OnHelOperationCompleted();
    return true;
}

bool AOWChaosDualOperationProgression::ConfirmInterOperationRegroup()
{
    return bHelDefeated && CompleteBeat(InterOperationRegroup);
}

bool AOWChaosDualOperationProgression::ConfirmExecutionYardEntered()
{
    return bHelDefeated && CompleteBeat(ExecutionYard);
}

bool AOWChaosDualOperationProgression::RegisterDeploymentLaneDisabled(FName LaneId)
{
    static const TArray<FName> Required = {
        FName(TEXT("DeploymentLaneNorth")),
        FName(TEXT("DeploymentLaneSouth"))
    };
    if (!IsOnBeat(BreakTheFormation) || !Required.Contains(LaneId) ||
        DeploymentLanesDisabled.Contains(LaneId))
    {
        return false;
    }

    DeploymentLanesDisabled.Add(LaneId);
    OnOperationActionProgress.Broadcast(LaneId, Required.Num() - DeploymentLanesDisabled.Num());
    if (DeploymentLanesDisabled.Num() == Required.Num() &&
        !CompleteBeat(BreakTheFormation))
    {
        DeploymentLanesDisabled.Remove(LaneId);
        return false;
    }
    return true;
}

bool AOWChaosDualOperationProgression::BeginCruelChallenge()
{
    if (DeploymentLanesDisabled.Num() != 2 || !CompleteBeat(CruelsChallenge))
    {
        return false;
    }
    OnBossEncounterStarted.Broadcast(CruelsChallenge, 0);
    OnCruelBossEncounterStarted();
    return true;
}

bool AOWChaosDualOperationProgression::NotifyCruelDefeated()
{
    if (bCruelDefeated || !CompleteBeat(CruelDefeated))
    {
        return false;
    }
    bCruelDefeated = true;
    OnCruelOperationCompleted();
    return true;
}

bool AOWChaosDualOperationProgression::ConfirmFinalRouteIntel()
{
    return bCruelDefeated && CompleteBeat(FinalRoute);
}
