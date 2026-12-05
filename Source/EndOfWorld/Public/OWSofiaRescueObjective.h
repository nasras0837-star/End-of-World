#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWSofiaRescueObjective.generated.h"

class AOWBroodBoss;
class AOWPlayerCharacter;
class UBoxComponent;

UCLASS()
class ENDOFWORLD_API AOWSofiaRescueObjective : public AActor
{
    GENERATED_BODY()

public:
    AOWSofiaRescueObjective();

    UFUNCTION(BlueprintPure, Category="Story|Sofia Rescue")
    bool IsRescueAvailable() const { return bRescueAvailable; }

    UFUNCTION(BlueprintPure, Category="Story|Sofia Rescue")
    bool IsSofiaRescued() const { return bSofiaRescued; }

    // Call this from the end of the authored rescue animation/cinematic in Blueprint.
    UFUNCTION(BlueprintCallable, Category="Story|Sofia Rescue")
    void CompleteRescueSequence();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Story|Sofia Rescue")
    TObjectPtr<UBoxComponent> RescueTrigger;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Story|Sofia Rescue")
    TObjectPtr<AOWBroodBoss> BroodBoss;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Story|Sofia Rescue")
    TObjectPtr<AActor> SofiaActor;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Story|Sofia Rescue")
    bool bRescueAvailable = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Story|Sofia Rescue")
    bool bRescueSequenceStarted = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Story|Sofia Rescue")
    bool bSofiaRescued = false;

    UFUNCTION()
    void HandleBroodDefeated(AOWBroodBoss* DefeatedBoss);

    UFUNCTION()
    void TryStartRescue(AActor* OtherActor);

    UFUNCTION()
    void HandleTriggerOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    UFUNCTION(BlueprintImplementableEvent, Category="Story|Sofia Rescue",
        meta=(DisplayName="On Sofia Rescue Became Available"))
    void BP_OnSofiaRescueReady();

    UFUNCTION(BlueprintImplementableEvent, Category="Story|Sofia Rescue",
        meta=(DisplayName="On Sofia Rescue Sequence Started"))
    void BP_OnSofiaRescueStarted();

    UFUNCTION(BlueprintImplementableEvent, Category="Story|Sofia Rescue",
        meta=(DisplayName="On Sofia Rescue Completed"))
    void BP_OnSofiaRescueCompleted();
};