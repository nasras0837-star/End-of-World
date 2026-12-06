#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWEvacuationRescuePoint.generated.h"

class UBoxComponent;
class UPrimitiveComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWEvacueeSecuredEvent, FName, RescuePointId);

/** A player-activated rescue location used by Chapter 2's evacuation route. */
UCLASS()
class ENDOFWORLD_API AOWEvacuationRescuePoint : public AActor
{
    GENERATED_BODY()

public:
    AOWEvacuationRescuePoint();

    UPROPERTY(BlueprintAssignable, Category="Evacuation|Events")
    FOWEvacueeSecuredEvent OnEvacueeSecured;

    UFUNCTION(BlueprintPure, Category="Evacuation")
    FName GetRescuePointId() const { return RescuePointId; }

    UFUNCTION(BlueprintPure, Category="Evacuation")
    bool IsSecured() const { return bSecured; }

    UFUNCTION(BlueprintCallable, Category="Evacuation")
    void ActivateRescuePoint();

    UFUNCTION(BlueprintCallable, Category="Evacuation")
    void ResetRescuePoint();

    UFUNCTION(BlueprintImplementableEvent, Category="Evacuation|Presentation")
    void OnRescuePresentationStarted();

    UFUNCTION(BlueprintImplementableEvent, Category="Evacuation|Presentation")
    void OnRescueCompleted();

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Evacuation")
    TObjectPtr<UBoxComponent> RescueVolume;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Evacuation")
    FName RescuePointId = NAME_None;

    UFUNCTION()
    void HandleRescueOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

private:
    bool bSecured = false;
};
