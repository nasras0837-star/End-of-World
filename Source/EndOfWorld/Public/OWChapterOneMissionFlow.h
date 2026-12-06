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
class AOWHoldTheLineObjective;
class AOWChapterOneBriefingSequence;
class AOWHelicopterFireSupportObjective;
class AOWArmoredConvoyObjective;
class AOWCarrierApproachObjective;
USTRUCT(BlueprintType)
struct FOWChapterOneMissionStage
{
    GENERATED_BODY()
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission") FName BeatId = NAME_None;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission") TObjectPtr<AOWMissionObjectiveTrigger> ObjectiveTrigger;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission") TObjectPtr<AOWEncounterDirector> Encounter;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission") TObjectPtr<AOWInvasionCarrierBoss> CarrierBoss;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission") TObjectPtr<AOWCivilianRescueObjective> CivilianRescue;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission") TObjectPtr<AOWLethalAssemblyObjective> SquadAssembly;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission") TObjectPtr<AOWHoldTheLineObjective> HoldTheLine;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission") TObjectPtr<AOWChapterOneBriefingSequence> MarshallBriefing;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission") TObjectPtr<AOWHelicopterFireSupportObjective> HelicopterFireSupport;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission") TObjectPtr<AOWArmoredConvoyObjective> ArmoredConvoy;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission") TObjectPtr<AOWCarrierApproachObjective> CarrierApproach;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Narrative") FText ObjectiveText;
    /** Why this task is necessary in the current story situation. Required before the flow can start. */
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Narrative") FText StoryPurpose;
    /** Concrete player/world/mission change expected on success. Required before the flow can start. */
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Narrative") FText SuccessConsequence;
    /** Credible cost of failure or delay, including a recovery route where appropriate. */
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Narrative") FText FailureConsequence;
    /** If false, Blueprint must call CompleteCurrentStage only after its real success condition. */
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Progression", meta=(ClampMin="0")) int32 ExperienceReward = 100;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission") bool bCompleteOnTrigger = true;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission") bool bTriggerChapterAftermath = false;
};
UCLASS()
class ENDOFWORLD_API AOWChapterOneMissionFlow : public AActor
{
    GENERATED_BODY()
public:
    AOWChapterOneMissionFlow();
    UFUNCTION(BlueprintCallable, Category="Mission|Flow|Setup")
    bool ConfigureOpeningCityInvasion(AOWCampaignDirector* InCampaignDirector,
        AOWMissionObjectiveTrigger* InObjectiveTrigger, AOWEncounterDirector* InOpeningEncounter);
    UFUNCTION(BlueprintCallable, Category="Mission|Flow|Setup")
    bool ConfigureCivilianRescueStage(AOWMissionObjectiveTrigger* InTrigger, AOWCivilianRescueObjective* InRescueObjective);
    UFUNCTION(BlueprintCallable, Category="Mission|Flow|Setup")
    bool ConfigureLethalAssemblyStage(AOWMissionObjectiveTrigger* InTrigger, AOWLethalAssemblyObjective* InAssemblyObjective);
    UFUNCTION(BlueprintCallable, Category="Mission|Flow|Setup")
    bool ConfigureHoldTheLineStage(AOWMissionObjectiveTrigger* InTrigger, AOWHoldTheLineObjective* InDefenseObjective);
    UFUNCTION(BlueprintCallable, Category="Mission|Flow|Setup")
    bool ConfigureMarshallBriefingStage(AOWMissionObjectiveTrigger* InTrigger, AOWChapterOneBriefingSequence* InBriefingSequence);
    UFUNCTION(BlueprintCallable, Category="Mission|Flow|Setup")
    bool ConfigureHelicopterFireSupportStage(AOWMissionObjectiveTrigger* InTrigger, AOWHelicopterFireSupportObjective* InSupportObjective);
    UFUNCTION(BlueprintCallable, Category="Mission|Flow|Setup")
    bool ConfigureArmoredConvoyStage(AOWMissionObjectiveTrigger* InTrigger, AOWArmoredConvoyObjective* InConvoyObjective);
    UFUNCTION(BlueprintCallable, Category="Mission|Flow|Setup")
    bool ConfigureCarrierBossStage(AOWMissionObjectiveTrigger* InTrigger, AOWInvasionCarrierBoss* InCarrierBoss);
    UFUNCTION(BlueprintCallable, Category="Mission|Flow|Setup")
    bool ConfigureAftermathStage(AOWMissionObjectiveTrigger* InTrigger);
    UFUNCTION(BlueprintCallable, Category="Mission|Flow|Setup")
    bool ConfigureCarrierApproachStage(AOWMissionObjectiveTrigger* InTrigger, AOWCarrierApproachObjective* InApproachObjective);
    UFUNCTION(BlueprintCallable, Category="Mission|Flow") bool StartChapterOne();
    UFUNCTION(BlueprintCallable, Category="Mission|Flow") bool CompleteCurrentStage();
    UFUNCTION(BlueprintPure, Category="Mission|Flow") int32 GetCurrentStageIndex() const { return CurrentStageIndex; }
    UFUNCTION(BlueprintPure, Category="Mission|Flow") FName GetCurrentBeatId() const;
    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Flow")
    void OnMissionStageStarted(int32 StageIndex, FName BeatId, FText ObjectiveText);
    /** Supplies story reason and failure stakes for objective presentation. */
    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Flow|Narrative")
    void OnMissionStageStartedWithContext(int32 StageIndex, FName BeatId, FText ObjectiveText, FText StoryPurpose, FText FailureConsequence);
    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Flow")
    void OnMissionStageTriggered(int32 StageIndex, FName BeatId);
    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Flow")
    void OnMissionStageCompleted(int32 StageIndex, FName BeatId);
    /** Blueprint implements the visible world-state consequence after success. */
    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Flow|Narrative")
    void OnMissionStageWorldStateChangeRequested(int32 StageIndex, FName BeatId, FText SuccessConsequence);
    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Flow")
    void OnChapterOneFlowCompleted();
    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Flow|Cinematic")
    void OnChapterOneAftermathTriggered();
protected:
    virtual void BeginPlay() override;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Flow") TObjectPtr<AOWCampaignDirector> CampaignDirector;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Flow|Setup") bool bStartAutomatically = false;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Flow") TArray<FOWChapterOneMissionStage> Stages;
private:
    void ActivateStage(int32 StageIndex);
    UFUNCTION() void HandleObjectiveTriggered(FName ObjectiveId);
    UFUNCTION() void HandleEncounterCompleted();
    UFUNCTION() void HandleCarrierBossDefeated(AOWInvasionCarrierBoss* DefeatedBoss);
    UFUNCTION() void HandleCivilianRescueCompleted(AOWCivilianRescueObjective* CompletedObjective);
    UFUNCTION() void HandleSquadAssemblyCompleted(AOWLethalAssemblyObjective* CompletedObjective);
    UFUNCTION() void HandleHoldTheLineCompleted(AOWHoldTheLineObjective* CompletedObjective);
    UFUNCTION() void HandleMarshallBriefingCompleted(AOWChapterOneBriefingSequence* CompletedSequence);
    UFUNCTION() void HandleHelicopterSupportCompleted(AOWHelicopterFireSupportObjective* CompletedObjective);
    UFUNCTION() void HandleArmoredConvoyCompleted(AOWArmoredConvoyObjective* CompletedObjective);
    UFUNCTION() void HandleCarrierApproachCompleted(AOWCarrierApproachObjective* CompletedObjective);
    int32 CurrentStageIndex = INDEX_NONE;
    bool bFlowStarted = false;
    bool bWaitingForEncounter = false;
    bool bStageTriggered = false;
};
