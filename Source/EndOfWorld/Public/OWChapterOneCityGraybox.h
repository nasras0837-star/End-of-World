#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWChapterOneCityGraybox.generated.h"
class UArrowComponent;
class USceneComponent;
class UStaticMesh;
class UStaticMeshComponent;

/** Connected Chapter 1 street-to-transit graybox built from the engine basic cube. Local +X is forward. */
UCLASS()
class ENDOFWORLD_API AOWChapterOneCityGraybox : public AActor
{
    GENERATED_BODY()
public:
    AOWChapterOneCityGraybox();
    virtual void OnConstruction(const FTransform& Transform) override;
    UFUNCTION(BlueprintPure, Category="Chapter 1|Graybox")
    bool GetMarkerTransform(FName MarkerName, FTransform& OutTransform) const;
protected:
    UPROPERTY(VisibleAnywhere, Category="Graybox")
    TObjectPtr<USceneComponent> SceneRoot;
    UPROPERTY(EditAnywhere, Category="Graybox|Layout", meta=(ClampMin="0.1"))
    float LayoutScale = 1.0f;
    UPROPERTY(EditAnywhere, Category="Graybox|Layout")
    bool bBuildOpeningStreet = true;
    UPROPERTY(EditAnywhere, Category="Graybox|Layout")
    bool bBuildImpactCorridor = true;
    UPROPERTY(EditAnywhere, Category="Graybox|Layout")
    bool bBuildTransitRescue = true;
private:
    UPROPERTY(Transient)
    TArray<TObjectPtr<UStaticMeshComponent>> GeneratedGeometry;
    UPROPERTY(Transient)
    TArray<TObjectPtr<UArrowComponent>> GeneratedMarkers;
    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;
    UStaticMeshComponent* AddBlock(FName Name, const FVector& Center, const FVector& HalfExtent,
        const FRotator& Rotation = FRotator::ZeroRotator);
    UArrowComponent* AddMarker(FName Name, const FVector& Location, float Yaw);
    void ClearGenerated();
    void BuildOpeningStreet();
    void BuildImpactCorridor();
    void BuildTransitRescue();
};
