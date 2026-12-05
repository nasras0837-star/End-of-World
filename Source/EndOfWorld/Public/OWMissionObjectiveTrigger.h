#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWMissionObjectiveTrigger.generated.h"

class UBoxComponent;
class UPrimitiveComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWObjectiveTriggered, FName, ObjectiveId);

UCLASS()
class ENDOFWORLD_API AOWMissionObjectiveTrigger : public AActor
{
    GENERATED_BODY()

public:
    AOWMissionObjectiveTrigger();

    UPROPERTY(BlueprintAssignable, Category="Mission")
    FOWObjectiveTriggered OnObjectiveTriggered;

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Mission")
    TObjectPtr<UBoxComponent> TriggerVolume;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission")
    FName ObjectiveId = NAME_None;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission")
    bool bPlayerOnly = true;

    UFUNCTION()
    void HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

private:
    bool bHasTriggered = false;
};