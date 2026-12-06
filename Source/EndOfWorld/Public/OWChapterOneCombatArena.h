#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWChapterOneCombatArena.generated.h"

class UArrowComponent;
class UBoxComponent;
class UChildActorComponent;
class AOWCoverPoint;
class USceneComponent;

/**
 * Lightweight, editable greybox for Chapter 1 combat-layout iteration.
 * Generates collision cover, an elevated flank platform and directional spawn markers.
 * Replace or disable the blockout after production environment geometry is ready.
 */
UCLASS()
class ENDOFWORLD_API AOWChapterOneCombatArena : public AActor
{
    GENERATED_BODY()

public:
    AOWChapterOneCombatArena();
    virtual void OnConstruction(const FTransform& Transform) override;

    UFUNCTION(BlueprintPure, Category="Arena|Markers")
    bool GetSpawnMarkerTransform(FName MarkerName, FTransform& OutTransform) const;

protected:
    UPROPERTY(VisibleAnywhere, Category="Arena")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(EditAnywhere, Category="Arena|Layout", meta=(ClampMin="2000.0"))
    float ArenaLength = 8000.0f;

    UPROPERTY(EditAnywhere, Category="Arena|Layout", meta=(ClampMin="2500.0"))
    float ArenaWidth = 5200.0f;

    UPROPERTY(EditAnywhere, Category="Arena|Layout", meta=(ClampMin="100.0"))
    float CoverHeight = 180.0f;

    UPROPERTY(EditAnywhere, Category="Arena|Layout", meta=(ClampMin="50.0"))
    float CoverThickness = 90.0f;

    UPROPERTY(EditAnywhere, Category="Arena|Layout", meta=(ClampMin="100.0"))
    float ElevatedRouteHeight = 420.0f;

    UPROPERTY(EditAnywhere, Category="Arena|Layout")
    bool bGenerateElevatedFlankRoute = true;

    UPROPERTY(EditAnywhere, Category="Arena|Layout")
    bool bGenerateRearApproachMarkers = true;

private:
    UPROPERTY(Transient)
    TArray<TObjectPtr<UBoxComponent>> GeneratedBlockout;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UArrowComponent>> GeneratedMarkers;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UChildActorComponent>> GeneratedCoverPoints;

    void ClearGeneratedComponents();
    UBoxComponent* AddBlockoutBox(FName Name, const FVector& Location,
        const FVector& HalfExtent, const FRotator& Rotation = FRotator::ZeroRotator);
    UArrowComponent* AddMarker(FName Name, const FVector& Location, float Yaw);
    UChildActorComponent* AddCoverPoint(FName Name, const FVector& Location, float Yaw,
        float HalfWidth, const FVector& ProtectedOffset);
};
