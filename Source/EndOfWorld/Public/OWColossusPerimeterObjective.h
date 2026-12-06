#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWColossusPerimeterObjective.generated.h"

class UBoxComponent;
class UPrimitiveComponent;
class AOWCampaignDirector;
class AOWEncounterDirector;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOWColossusPerimeterEvent);

/**
 * Starts the Chapter 2 perimeter defense when Mike enters the defense line.
 * The BrokenPerimeter beat completes only after the assigned encounter clears.
 */
UCLASS()
class ENDOFWORLD_API AOWColossusPerimeterObjective : public AActor
{
    GENERATED_BODY()

public:
    AOWColossusPerimeterObjective();

    UPROPERTY(BlueprintAssignable, Category="Colossus Perimeter|Events")
    FOWColossusPerimeterEvent OnPerimeterDefenseStarted;

    UPROPERTY(BlueprintAssignable, Category="Colossus Perimeter|Events")
    FOWColossusPerimeterEvent OnPerimeterSecured;

    UPROPERTY(BlueprintAssignable, Category="Colossus Perimeter|Events")
    FOWColossusPerimeterEvent OnPerimeterStartRejected;

    UFUNCTION(BlueprintCallable, Category="Colossus Perimeter")
    bool BeginPerimeterDefense();

    UFUNCTION(BlueprintPure, Category="Colossus Perimeter")
    bool IsDefenseActive() const { return bDefenseActive; }

    UFUNCTION(BlueprintPure, Category="Colossus Perimeter")
    bool IsPerimeterSecured() const { return bPerimeterSecured; }

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Colossus Perimeter")
    TObjectPtr<UBoxComponent> StartVolume;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus Perimeter")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus Perimeter")
    TObjectPtr<AOWEncounterDirector> PerimeterEncounter;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus Perimeter")
    FName RequiredBeatId = FName(TEXT("BrokenPerimeter"));

    UFUNCTION()
    void HandleStartVolumeOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    UFUNCTION()
    void HandleEncounterCompleted();

private:
    bool bDefenseActive = false;
    bool bPerimeterSecured = false;
};
