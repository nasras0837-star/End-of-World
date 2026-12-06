#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWCoverPoint.generated.h"

UCLASS()
class ENDOFWORLD_API AOWCoverPoint : public AActor
{
    GENERATED_BODY()

public:
    AOWCoverPoint();

    UFUNCTION(BlueprintPure, Category="Combat|Cover")
    FVector GetCoverRightVector() const { return GetActorRightVector(); }

    UFUNCTION(BlueprintPure, Category="Combat|Cover")
    FVector GetCoverFacingVector() const { return GetActorForwardVector(); }

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Combat|Cover", meta=(ClampMin="100.0"))
    float CoverHalfWidth = 220.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Combat|Cover")
    bool bHighCover = true;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Combat|Cover")
    bool bAllowVault = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Combat|Cover")
    bool bCoverCompromised = false;

    UFUNCTION(BlueprintCallable, Category="Combat|Cover")
    void SetCoverCompromised(bool bCompromised);

    UFUNCTION(BlueprintPure, Category="Combat|Cover")
    bool IsCoverCompromised() const { return bCoverCompromised; }

    UFUNCTION(BlueprintImplementableEvent, Category="Combat|Cover")
    void OnCoverCompromisedChanged(bool bCompromised);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Combat|Cover")
    FVector PlayerOffset = FVector::ZeroVector;

    UFUNCTION(BlueprintPure, Category="Combat|Cover")
    bool CanBeClaimedBy(AActor* Occupant) const;

    UFUNCTION(BlueprintCallable, Category="Combat|Cover")
    bool TryClaimCover(AActor* Occupant);

    UFUNCTION(BlueprintCallable, Category="Combat|Cover")
    void ReleaseCover(AActor* Occupant);

    UFUNCTION(BlueprintPure, Category="Combat|Cover")
    bool IsOccupied() const { return IsValid(CurrentOccupant); }

    UFUNCTION(BlueprintImplementableEvent, Category="Combat|Cover")
    void OnCoverOccupied(AActor* Occupant, bool bOccupied);

private:
    UPROPERTY(Transient)
    TObjectPtr<AActor> CurrentOccupant;
};
