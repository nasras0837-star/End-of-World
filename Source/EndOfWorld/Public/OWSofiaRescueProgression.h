#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWSofiaRescueProgression.generated.h"

class AOWCampaignDirector;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOWSofiaRescueEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWSofiaRescueProgress, int32, Remaining);

UCLASS()
class ENDOFWORLD_API AOWSofiaRescueProgression : public AActor
{
    GENERATED_BODY()

public:
    AOWSofiaRescueProgression();

    UPROPERTY(BlueprintAssignable, Category="Chapter 7|Brood|Events")
    FOWSofiaRescueEvent OnBroodEncounterActivated;

    UPROPERTY(BlueprintAssignable, Category="Chapter 7|Sofia|Events")
    FOWSofiaRescueEvent OnSofiaFreed;

    UPROPERTY(BlueprintAssignable, Category="Chapter 7|Sofia|Events")
    FOWSofiaRescueEvent OnFullSquadRestored;

    UPROPERTY(BlueprintAssignable, Category="Chapter 7|Sofia|Events")
    FOWSofiaRescueProgress OnLethalOpeningProgress;

    UFUNCTION(BlueprintCallable, Category="Chapter 7|Brood")
    bool BeginBroodEncounterBeat();

    UFUNCTION(BlueprintCallable, Category="Chapter 7|Brood")
    bool RegisterLethalOpeningAction(FName ActionId);

    UFUNCTION(BlueprintCallable, Category="Chapter 7|Brood")
    bool NotifyBroodDefeated();

    UFUNCTION(BlueprintCallable, Category="Chapter 7|Sofia")
    bool ConfirmSofiaFreed();

    UFUNCTION(BlueprintCallable, Category="Chapter 7|Sofia")
    bool ConfirmBattlefieldConversation();

    UFUNCTION(BlueprintCallable, Category="Chapter 7|Squad")
    bool ConfirmFullSquadRestored();

    UFUNCTION(BlueprintPure, Category="Chapter 7|Sofia")
    bool IsSofiaFreed() const { return bSofiaFreed; }

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Chapter 7|Progression")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

private:
    UFUNCTION()
    void HandleCampaignBeatStarted(int32 ChapterNumber, FName BeatId, int32 BeatIndex);
    void RestoreProgressFromCampaign();
    bool IsOnBeat(FName BeatId) const;
    bool CompleteBeat(FName BeatId) const;
    int32 GetRemainingOpeningActions() const;

    TSet<FName> CompletedOpeningActions;
    bool bBroodEncounterStarted = false;
    bool bBroodDefeated = false;
    bool bSofiaFreed = false;
    bool bConversationComplete = false;
    bool bFullSquadRestored = false;
};
