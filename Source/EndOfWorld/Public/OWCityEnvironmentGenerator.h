#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWCityEnvironmentGenerator.generated.h"

class USceneComponent;
class UStaticMesh;
class UMaterialInterface;
class UHierarchicalInstancedStaticMeshComponent;

/**
 * Editor-time modular street layout helper.
 * Assign production or graybox meshes in a Blueprint child, then tune the layout.
 * Mesh pivots should be centered on the ground plane for predictable placement.
 */
UCLASS()
class ENDOFWORLD_API AOWCityEnvironmentGenerator : public AActor
{
    GENERATED_BODY()

public:
    AOWCityEnvironmentGenerator();
    virtual void OnConstruction(const FTransform& Transform) override;

protected:
    UPROPERTY(VisibleAnywhere, Category="City")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(EditAnywhere, Category="City|Meshes")
    TObjectPtr<UStaticMesh> RoadTile;

    UPROPERTY(EditAnywhere, Category="City|Meshes")
    TObjectPtr<UStaticMesh> SidewalkTile;

    UPROPERTY(EditAnywhere, Category="City|Meshes")
    TObjectPtr<UStaticMesh> BuildingModule;

    UPROPERTY(EditAnywhere, Category="City|Meshes")
    TObjectPtr<UStaticMesh> StorefrontModule;

    UPROPERTY(EditAnywhere, Category="City|Meshes")
    TObjectPtr<UStaticMesh> OfficeBuildingModule;

    UPROPERTY(EditAnywhere, Category="City|Meshes")
    TObjectPtr<UStaticMesh> ResidentialBuildingModule;

    UPROPERTY(EditAnywhere, Category="City|Meshes")
    TObjectPtr<UStaticMesh> RubblePile;

    UPROPERTY(EditAnywhere, Category="City|Meshes")
    TObjectPtr<UStaticMesh> WreckedVehicle;

    UPROPERTY(EditAnywhere, Category="City|Meshes")
    TObjectPtr<UStaticMesh> AlienLandingStructure;

    UPROPERTY(EditAnywhere, Category="City|Meshes")
    TObjectPtr<UStaticMesh> StreetLight;

    UPROPERTY(EditAnywhere, Category="City|Meshes")
    TObjectPtr<UStaticMesh> TrafficSignal;

    UPROPERTY(EditAnywhere, Category="City|Meshes")
    TObjectPtr<UStaticMesh> UtilityPole;

    UPROPERTY(EditAnywhere, Category="City|Meshes")
    TObjectPtr<UStaticMesh> StreetSign;

    UPROPERTY(EditAnywhere, Category="City|Meshes")
    TObjectPtr<UStaticMesh> StreetFurniture;

    UPROPERTY(EditAnywhere, Category="City|Materials")
    TArray<TObjectPtr<UMaterialInterface>> RoadMaterialOverrides;

    UPROPERTY(EditAnywhere, Category="City|Materials")
    TArray<TObjectPtr<UMaterialInterface>> SidewalkMaterialOverrides;

    UPROPERTY(EditAnywhere, Category="City|Materials")
    TArray<TObjectPtr<UMaterialInterface>> BuildingMaterialOverrides;

    UPROPERTY(EditAnywhere, Category="City|Materials")
    TArray<TObjectPtr<UMaterialInterface>> RubbleMaterialOverrides;

    UPROPERTY(EditAnywhere, Category="City|Materials")
    TArray<TObjectPtr<UMaterialInterface>> VehicleMaterialOverrides;

    UPROPERTY(EditAnywhere, Category="City|Materials")
    TArray<TObjectPtr<UMaterialInterface>> AlienStructureMaterialOverrides;

    UPROPERTY(EditAnywhere, Category="City|Materials")
    TArray<TObjectPtr<UMaterialInterface>> StreetPropMaterialOverrides;

    UPROPERTY(EditAnywhere, Category="City|Layout", meta=(ClampMin="1", ClampMax="30"))
    int32 StreetTileCount = 12;

    UPROPERTY(EditAnywhere, Category="City|Layout", meta=(ClampMin="1", ClampMax="8"))
    int32 BuildingPairsPerSide = 3;

    UPROPERTY(EditAnywhere, Category="City|Layout", meta=(ClampMin="100.0"))
    float StreetTileLength = 1000.0f;

    UPROPERTY(EditAnywhere, Category="City|Layout", meta=(ClampMin="100.0"))
    float StreetWidth = 1800.0f;

    UPROPERTY(EditAnywhere, Category="City|Layout", meta=(ClampMin="100.0"))
    float SidewalkWidth = 300.0f;

    UPROPERTY(EditAnywhere, Category="City|Layout", meta=(ClampMin="100.0"))
    float BuildingDepth = 1400.0f;

    UPROPERTY(EditAnywhere, Category="City|Layout", meta=(ClampMin="100.0"))
    float BuildingFrontage = 1200.0f;

    UPROPERTY(EditAnywhere, Category="City|Layout")
    float BuildingHeightScale = 1.0f;

    UPROPERTY(EditAnywhere, Category="City|Layout")
    float RubbleChance = 0.45f;

    UPROPERTY(EditAnywhere, Category="City|Layout")
    float WreckedVehicleChance = 0.18f;

    UPROPERTY(EditAnywhere, Category="City|Layout")
    bool bAddAlienLandingStructure = true;

    UPROPERTY(EditAnywhere, Category="City|Layout", meta=(ClampMin="1", ClampMax="8"))
    int32 StreetLightSpacingInTiles = 2;

    UPROPERTY(EditAnywhere, Category="City|Layout", meta=(ClampMin="1", ClampMax="12"))
    int32 UtilityPoleSpacingInTiles = 4;

    UPROPERTY(EditAnywhere, Category="City|Layout")
    float StreetFurnitureChance = 0.35f;

    UPROPERTY(EditAnywhere, Category="City|Layout")
    int32 RandomSeed = 7123;

    UPROPERTY(EditAnywhere, Category="City|Performance", meta=(ClampMin="0"))
    int32 SmallPropStartCullDistance = 12000;

    UPROPERTY(EditAnywhere, Category="City|Performance", meta=(ClampMin="0"))
    int32 SmallPropEndCullDistance = 24000;

    UPROPERTY(EditAnywhere, Category="City|Performance")
    bool bCastShadowsFromSmallProps = false;

private:
    UPROPERTY(Transient)
    TArray<TObjectPtr<UHierarchicalInstancedStaticMeshComponent>> GeneratedComponents;

    UHierarchicalInstancedStaticMeshComponent* CreateInstances(UStaticMesh* Mesh, const FName& ComponentName,
        int32 StartCullDistance = 0, int32 EndCullDistance = 0);
    void ApplyMaterialOverrides(UHierarchicalInstancedStaticMeshComponent* Component,\n        const TArray<TObjectPtr<UMaterialInterface>>& Materials) const;\n    void AddInstance(UHierarchicalInstancedStaticMeshComponent* Component, const FVector& Location,
        const FRotator& Rotation = FRotator::ZeroRotator,
        const FVector& Scale = FVector::OneVector);
    void ClearGeneratedComponents();
};