#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWColossusArtifactPickup.generated.h"

class UBoxComponent;
class AOWCampaignDirector;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWColossusArtifactCollectedSignature, bool, bCampaignBeatAccepted);

/** Chapter 2 recovery artifact; completes WhatTheyCameFor only in sequence. */
UCLASS()
class ENDOFWORLD_API AOWColossusArtifactPickup : public AActor
{
    GENERATED_BODY()

public:
    AOWColossusArtifactPickup();

    UPROPERTY(BlueprintAssignable, Category="Colossus Artifact|Events")
    FOWColossusArtifactCollectedSignature OnArtifactCollected;

    UFUNCTION(BlueprintPure, Category="Colossus Artifact")
    bool IsCollected() const { return bCollected; }

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Colossus Artifact")
    TObjectPtr<UBoxComponent> PickupVolume;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus Artifact")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UFUNCTION(BlueprintImplementableEvent, Category="Colossus Artifact|Presentation")
    void OnArtifactPickupPresentation();

private:
    UFUNCTION()
    void HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    bool bCollected = false;
};
