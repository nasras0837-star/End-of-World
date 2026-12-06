#include "OWChapterOneMissionFlow.h"

#include "OWCampaignDirector.h"
#include "OWMissionObjectiveTrigger.h"
#include "OWEncounterDirector.h"
#include "OWInvasionCarrierBoss.h"
#include "OWCivilianRescueObjective.h"
#include "OWLethalAssemblyObjective.h"

AOWChapterOneMissionFlow::AOWChapterOneMissionFlow()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AOWChapterOneMissionFlow::BeginPlay()
{
    Super::BeginPlay();

    // Bind all authored triggers once, and keep future stages inactive until reached.
    for (FOWChapterOneMissionStage& Stage : Stages)
    {
        if (IsValid(Stage.ObjectiveTrigger))
        {
            Stage.ObjectiveTrigger->OnObjectiveTriggered.AddDynamic(
                this, &AOWChapterOneMissionFlow::HandleObjectiveTriggered);
            Stage.ObjectiveTrigger->SetTriggerEnabled(false);
        }
        if (IsValid(Stage.Encounter))
        {
            Stage.Encounter->OnEncounterCompletedNative.AddDynamic(
                this, &AOWChapterOneMissionFlow::HandleEncounterCompleted);
        }
        if (IsValid(Stage.CarrierBoss))
        {
            Stage.CarrierBoss->OnCarrierBossDefeatedNative.AddDynamic(
                this, &AOWChapterOneMissionFlow::HandleCarrierBossDefeated);
        }
        if (IsValid(Stage.CivilianRescue))
        {
            Stage.CivilianRescue->OnRescueCompleted.AddDynamic(
                this, &AOWChapterOneMissionFlow::HandleCivilianRescueCompleted);
        }
        if (IsValid(Stage.SquadAssembly))
        {
            Stage.SquadAssembly->OnAssemblyCompleted.AddDynamic(
                this, &AOWChapterOneMissionFlow::HandleSquadAssemblyCompleted);
        }
    }
}

bool AOWChapterOneMissionFlow::StartChapterOne()
{
    if (bFlowStarted || !IsValid(CampaignDirector) || Stages.IsEmpty())
    {
        return false;
    }

    for (const FOWChapterOneMissionStage& Stage : Stages)
    {
        if (Stage.BeatId.IsNone() || !IsValid(Stage.ObjectiveTrigger))
        {
            UE_LOG(LogTemp, Error,
                TEXT("Chapter 1 flow has a stage without a BeatId or objective trigger."));
            return false;
        }
    }

    if (!CampaignDirector->StartCampaign(1))
    {
        return false;
    }

    bFlowStarted = true;
    ActivateStage(0);
    return true;
}

void AOWChapterOneMissionFlow::ActivateStage(int32 StageIndex)
{
    if (!Stages.IsValidIndex(StageIndex))
    {
        CurrentStageIndex = INDEX_NONE;
        bWaitingForEncounter = false;
        OnChapterOneFlowCompleted();
        return;
    }

    CurrentStageIndex = StageIndex;
    bWaitingForEncounter = false;
    bStageTriggered = false;

    for (int32 Index = 0; Index < Stages.Num(); ++Index)
    {
        if (IsValid(Stages[Index].ObjectiveTrigger))
        {
            Stages[Index].ObjectiveTrigger->SetTriggerEnabled(Index == StageIndex);
        }
    }

    const FOWChapterOneMissionStage& Stage = Stages[StageIndex];
    OnMissionStageStarted(StageIndex, Stage.BeatId, Stage.ObjectiveText);
}

void AOWChapterOneMissionFlow::HandleObjectiveTriggered(FName ObjectiveId)
{
    if (!bFlowStarted || !Stages.IsValidIndex(CurrentStageIndex) || bWaitingForEncounter)
    {
        return;
    }

    const FOWChapterOneMissionStage& Stage = Stages[CurrentStageIndex];
    if (!IsValid(Stage.ObjectiveTrigger) ||
        Stage.ObjectiveTrigger->GetObjectiveId() != ObjectiveId)
    {
        return;
    }

    bStageTriggered = true;
    OnMissionStageTriggered(CurrentStageIndex, Stage.BeatId);

    if (IsValid(Stage.SquadAssembly))
    {
        bWaitingForEncounter = true;
        if (!Stage.SquadAssembly->BeginAssemblyObjective())
        {
            bWaitingForEncounter = false;
            Stage.ObjectiveTrigger->ResetTrigger();
            UE_LOG(LogTemp, Warning,
                TEXT("Chapter 1 squad assembly stage '%s' could not start."),
                *Stage.BeatId.ToString());
        }
        return;
    }

    if (IsValid(Stage.CivilianRescue))
    {
        bWaitingForEncounter = true;
        if (!Stage.CivilianRescue->BeginRescueObjective())
        {
            bWaitingForEncounter = false;
            Stage.ObjectiveTrigger->ResetTrigger();
            UE_LOG(LogTemp, Warning,
                TEXT("Chapter 1 civilian rescue stage '%s' could not start its rescue objective."),
                *Stage.BeatId.ToString());
        }
        return;
    }

    if (IsValid(Stage.CarrierBoss))
    {
        bWaitingForEncounter = true;
        if (!Stage.CarrierBoss->StartBossEncounter())
        {
            bWaitingForEncounter = false;
            Stage.ObjectiveTrigger->ResetTrigger();
            UE_LOG(LogTemp, Warning,
                TEXT("Chapter 1 boss stage '%s' could not start its carrier boss."),
                *Stage.BeatId.ToString());
        }
        return;
    }

    if (IsValid(Stage.Encounter))
    {
        // Set the wait state before StartEncounter: an empty/instant encounter can
        // broadcast completion synchronously from its initial wave poll.
        bWaitingForEncounter = true;
        if (!Stage.Encounter->StartEncounter())
        {
            bWaitingForEncounter = false;
            Stage.ObjectiveTrigger->ResetTrigger();
            UE_LOG(LogTemp, Warning,
                TEXT("Chapter 1 stage '%s' could not start its configured encounter."),
                *Stage.BeatId.ToString());
        }
        return;
    }

    if (Stage.bCompleteOnTrigger)
    {
        CompleteCurrentStage();
    }
}

void AOWChapterOneMissionFlow::HandleSquadAssemblyCompleted(AOWLethalAssemblyObjective* CompletedObjective)
{
    if (bFlowStarted && bWaitingForEncounter &&
        Stages.IsValidIndex(CurrentStageIndex) &&
        Stages[CurrentStageIndex].SquadAssembly == CompletedObjective)
    {
        bWaitingForEncounter = false;
        CompleteCurrentStage();
    }
}

void AOWChapterOneMissionFlow::HandleCivilianRescueCompleted(AOWCivilianRescueObjective* CompletedObjective)
{
    if (bFlowStarted && bWaitingForEncounter &&
        Stages.IsValidIndex(CurrentStageIndex) &&
        Stages[CurrentStageIndex].CivilianRescue == CompletedObjective)
    {
        bWaitingForEncounter = false;
        CompleteCurrentStage();
    }
}

void AOWChapterOneMissionFlow::HandleCarrierBossDefeated(AOWInvasionCarrierBoss* DefeatedBoss)
{
    if (bFlowStarted && bWaitingForEncounter &&
        Stages.IsValidIndex(CurrentStageIndex) &&
        Stages[CurrentStageIndex].CarrierBoss == DefeatedBoss)
    {
        bWaitingForEncounter = false;
        CompleteCurrentStage();
    }
}

void AOWChapterOneMissionFlow::HandleEncounterCompleted()
{
    if (bFlowStarted && bWaitingForEncounter)
    {
        bWaitingForEncounter = false;
        CompleteCurrentStage();
    }
}

bool AOWChapterOneMissionFlow::CompleteCurrentStage()
{
    if (!bFlowStarted || bWaitingForEncounter || !bStageTriggered ||
        !Stages.IsValidIndex(CurrentStageIndex) || !IsValid(CampaignDirector))
    {
        return false;
    }

    const int32 CompletedIndex = CurrentStageIndex;
    const FName CompletedBeat = Stages[CompletedIndex].BeatId;
    if (!CampaignDirector->CompleteCurrentBeat(CompletedBeat))
    {
        return false;
    }

    OnMissionStageCompleted(CompletedIndex, CompletedBeat);
    ActivateStage(CompletedIndex + 1);
    return true;
}

FName AOWChapterOneMissionFlow::GetCurrentBeatId() const
{
    return Stages.IsValidIndex(CurrentStageIndex)
        ? Stages[CurrentStageIndex].BeatId : NAME_None;
}
