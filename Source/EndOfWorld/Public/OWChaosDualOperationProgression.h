#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWChaosDualOperationProgression.generated.h"

class AOWCampaignDirector;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOWChaosOperationProgress, FName, ActionId, int32, Remaining);

UCLASS()
class ENDOFWORLD_API AOWChaosDualOperationProgression : public AActor
{
    GENERATED_BODY()

public:
    AOWChaosDualOperationProgression();

    UPROPERTY(BlueprintAssignable, Category="Chapter 9|Operations|Events")
    FOWChaosOperationProgress OnBossEncounterStarted;
    UPROPERTY(BlueprintAssignable, Category="Chapter 9|Operations|Events")
    FOWChaosOperationProgress OnOperationActionProgress;

    UFUNCTION(BlueprintCallable, Category="Chapter 9|Hel")
    bool ConfirmSilenceFacilityEntered();

    UFUNCTION(BlueprintCallable, Category="Chapter 9|Hel")
    bool RegisterHelEmitterDisabled(FName EmitterId);

    UFUNCTION(BlueprintCallable, Category="Chapter 9|Hel")
    bool BeginHelChamber();

    UFUNCTION(BlueprintCallable, Category="Chapter 9|Hel")
    bool NotifyHelDefeated();

    UFUNCTION(BlueprintCallable, Category="Chapter 9|Operations")
    bool ConfirmInterOperationRegroup();

    UFUNCTION(BlueprintCallable, Category="Chapter 9|Cruel")
    bool ConfirmExecutionYardEntered();

    UFUNCTION(BlueprintCallable, Category="Chapter 9|Cruel")
    bool RegisterDeploymentLaneDisabled(FName LaneId);

    UFUNCTION(BlueprintCallable, Category="Chapter 9|Cruel")
    bool BeginCruelChallenge();

    UFUNCTION(BlueprintCallable, Category="Chapter 9|Cruel")
    bool NotifyCruelDefeated();

    UFUNCTION(BlueprintCallable, Category="Chapter 9|Operations")
    bool ConfirmFinalRouteIntel();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Chapter 9|Progression")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 9|Operations|Presentation")
    void OnSilenceFacilityEntered();

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 9|Operations|Presentation")
    void OnHelBossEncounterStarted();

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 9|Operations|Presentation")
    void OnCruelBossEncounterStarted();

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 9|Operations|Presentation")
    void OnHelOperationCompleted();

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 9|Operations|Presentation")
    void OnCruelOperationCompleted();

private:
    UFUNCTION()
    void HandleCampaignBeatStarted(int32 ChapterNumber, FName BeatId, int32 BeatIndex);
    void RestoreProgressFromCampaign();
    bool IsOnBeat(FName BeatId) const;
    bool CompleteBeat(FName BeatId);
    TSet<FName> HelEmittersDisabled;
    TSet<FName> DeploymentLanesDisabled;
    bool bHelDefeated = false;
    bool bCruelDefeated = false;
};
