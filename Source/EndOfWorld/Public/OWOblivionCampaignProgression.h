#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWOblivionCampaignProgression.generated.h"

class AOWCampaignDirector;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOWOblivionPhaseProgress, FName, ActionId, int32, Remaining);

UCLASS()
class ENDOFWORLD_API AOWOblivionCampaignProgression : public AActor
{
    GENERATED_BODY()

public:
    AOWOblivionCampaignProgression();

    UPROPERTY(BlueprintAssignable, Category="Chapter 10|Oblivion|Events")
    FOWOblivionPhaseProgress OnBossPhaseActionAccepted;

    UFUNCTION(BlueprintCallable, Category="Chapter 10|Oblivion")
    bool ConfirmFinalOperationStarted();
    UFUNCTION(BlueprintCallable, Category="Chapter 10|Oblivion")
    bool RegisterCommandRingNodeDisabled(FName NodeId);
    UFUNCTION(BlueprintCallable, Category="Chapter 10|Oblivion")
    bool ConfirmCitadelReached();
    UFUNCTION(BlueprintCallable, Category="Chapter 10|Oblivion")
    bool BeginOblivionEncounter();

    UFUNCTION(BlueprintCallable, Category="Chapter 10|Oblivion")
    bool RegisterDominionAnchorDisabled(FName AnchorId);

    UFUNCTION(BlueprintCallable, Category="Chapter 10|Oblivion")
    bool RegisterTemporalRuptureObjective(FName ObjectiveId);

    UFUNCTION(BlueprintCallable, Category="Chapter 10|Oblivion")
    bool RegisterLastCommandAction(FName ActionId);

    UFUNCTION(BlueprintCallable, Category="Chapter 10|Oblivion")
    bool NotifyOblivionEscaped();

    UFUNCTION(BlueprintCallable, Category="Chapter 10|Oblivion")
    bool ConfirmFirstOneRevealed();

    UFUNCTION(BlueprintCallable, Category="Chapter 10|Oblivion")
    bool ConfirmWarBeyondEarthEpilogue();

    UFUNCTION(BlueprintPure, Category="Chapter 10|Oblivion")
    bool HasOblivionEscaped() const { return bOblivionEscaped; }

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Chapter 10|Progression")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 10|Oblivion|Presentation")
    void OnFinalOperationStarted();
    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 10|Oblivion|Presentation")
    void OnCommandRingBreached();
    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 10|Oblivion|Presentation")
    void OnCitadelReached();
    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 10|Oblivion|Presentation")
    void OnOblivionEncounterActivated();

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 10|Oblivion|Presentation")
    void OnOblivionEscapedPresentation();

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 10|Oblivion|Presentation")
    void OnFirstOneRevelation();

private:
    UFUNCTION()
    void HandleCampaignBeatStarted(int32 ChapterNumber, FName BeatId, int32 BeatIndex);
    void RestoreProgressFromCampaign();
    bool IsOnBeat(FName BeatId) const;
    bool CompleteBeat(FName BeatId);
    int32 RemainingFor(const TSet<FName>& Completed, const TArray<FName>& Required) const;

    TSet<FName> CommandRingNodes;
    TSet<FName> DominionAnchors;
    TSet<FName> TemporalObjectives;
    TSet<FName> LastCommandActions;
    bool bFinalOperationStarted = false;
    bool bCommandRingBreached = false;
    bool bCitadelReached = false;
    bool bEncounterActivated = false;
    bool bOblivionEscaped = false;
    bool bFirstOneRevealed = false;
    bool bEpilogueComplete = false;
};
