#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWMissionObjectiveTrigger.generated.h"

class UBoxComponent;
class UPrimitiveComponent;
class AOWCampaignDirector;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWObjectiveTriggered, FName, ObjectiveId);

UCLASS()
class ENDOFWORLD_API AOWMissionObjectiveTrigger : public AActor
{
    GENERATED_BODY()

public:
    AOWMissionObjectiveTrigger();

    UPROPERTY(BlueprintAssignable, Category="Mission")
    FOWObjectiveTriggered OnObjectiveTriggered;

    UFUNCTION(BlueprintCallable, Category="Mission|Setup")
    void ConfigureObjective(FName InObjectiveId);

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Mission")
    TObjectPtr<UBoxComponent> TriggerVolume;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission")
    FName ObjectiveId = NAME_None;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission")
    bool bPlayerOnly = true;

    /** Optional campaign beat completed when the player reaches this trigger. */
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Campaign")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Campaign")
    FName CampaignBeatId = NAME_None;

    UFUNCTION(BlueprintCallable, Category="Mission")
    void SetTriggerEnabled(bool bEnabled);

    UFUNCTION(BlueprintCallable, Category="Mission")
    void ResetTrigger();

    UFUNCTION(BlueprintPure, Category="Mission")
    FName GetObjectiveId() const { return ObjectiveId; }

    UFUNCTION()
    void HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

private:
    bool bHasTriggered = false;
    bool bTriggerEnabled = true;
};