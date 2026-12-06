#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWChapterOneMissionFlow.generated.h"

class AOWCampaignDirector;
class AOWMissionObjectiveTrigger;
class AOWEncounterDirector;
class AOWInvasionCarrierBoss;
class AOWCivilianRescueObjective;
class AOWLethalAssemblyObjective;

USTRUCT(BlueprintType)
struct FOWChapterOneMissionStage
{
    GENERATED_BODY()

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission")
    FName BeatId = NAME_None;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission")
    TObjectPtr<AOWMissionObjectiveTrigger> ObjectiveTrigger;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission")
    TObjectPtr<AOWEncounterDirector> Encounter;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission")
    TObjectPtr<AOWInvasionCarrierBoss> CarrierBoss;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission")
    TObjectPtr<AOWCivilianRescueObjective> CivilianRescue;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission")
    TObjectPtr<AOWLethalAssemblyObjective> SquadAssembly;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission")
    FText ObjectiveText;

    /** If false, Blueprint gameplay must call CompleteCurrentStage after its success condition. */
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission", meta=(ToolTip="Disable for rescue, defense, interaction or other objectives that require a gameplay success condition."))
    bool bCompleteOnTrigger = true;
};

/**
 * Single progression authority adapter for Chapter 1.
 * Place one instance in the level and author each stage's trigger/encounter references.
 * Objective triggers must not also be configured with their own CampaignDirector.
 */
UCLASS()
class ENDOFWORLD_API AOWChapterOneMissionFlow : public AActor
{
    GENERATED_BODY()

public:
    AOWChapterOneMissionFlow();

    UFUNCTION(BlueprintCallable, Category="Mission|Flow")
    bool StartChapterOne();

    UFUNCTION(BlueprintCallable, Category="Mission|Flow")
    bool CompleteCurrentStage();

    UFUNCTION(BlueprintPure, Category="Mission|Flow")
    int32 GetCurrentStageIndex() const { return CurrentStageIndex; }

    UFUNCTION(BlueprintPure, Category="Mission|Flow")
    FName GetCurrentBeatId() const;

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Flow")
    void OnMissionStageStarted(int32 StageIndex, FName BeatId, FText ObjectiveText);

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Flow")
    void OnMissionStageTriggered(int32 StageIndex, FName BeatId);

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Flow")
    void OnMissionStageCompleted(int32 StageIndex, FName BeatId);

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Flow")
    void OnChapterOneFlowCompleted();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Flow")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Flow")
    TArray<FOWChapterOneMissionStage> Stages;

private:
    void ActivateStage(int32 StageIndex);

    UFUNCTION()
    void HandleObjectiveTriggered(FName ObjectiveId);

    UFUNCTION()
    void HandleEncounterCompleted();

    UFUNCTION()
    void HandleCarrierBossDefeated(AOWInvasionCarrierBoss* DefeatedBoss);

    UFUNCTION()
    void HandleCivilianRescueCompleted(AOWCivilianRescueObjective* CompletedObjective);

    UFUNCTION()
    void HandleSquadAssemblyCompleted(AOWLethalAssemblyObjective* CompletedObjective);

    int32 CurrentStageIndex = INDEX_NONE;
    bool bFlowStarted = false;
    bool bWaitingForEncounter = false;
    bool bStageTriggered = false;
};
