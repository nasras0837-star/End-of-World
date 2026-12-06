#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWChapterOneCivilian.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class AOWCivilianRescueObjective;

/** Simple Chapter 1 rescue civilian using Mike's shared in-range interaction input. Replace its blockout mesh in a Blueprint subclass. */
UCLASS()
class ENDOFWORLD_API AOWChapterOneCivilian : public AActor
{
    GENERATED_BODY()
public:
    AOWChapterOneCivilian();
    UFUNCTION(BlueprintCallable, Category="Mission|Rescue")
    void ConfigureRescueObjective(AOWCivilianRescueObjective* InObjective);
    UFUNCTION(BlueprintCallable, Category="Mission|Rescue|Interaction")
    bool TryRescue();
    UFUNCTION(BlueprintPure, Category="Mission|Rescue")
    bool IsRescued() const { return bRescued; }
protected:
    virtual void BeginPlay() override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Civilian")
    TObjectPtr<UStaticMeshComponent> CivilianMesh;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Civilian")
    TObjectPtr<UBoxComponent> InteractionVolume;
    UFUNCTION(BlueprintImplementableEvent, Category="Civilian|Interaction")
    void OnPlayerCanRescue(bool bCanRescue);
    UFUNCTION(BlueprintImplementableEvent, Category="Civilian|Interaction")
    void OnCivilianRescued();
private:
    UFUNCTION()
    void HandleInteractionBegin(UPrimitiveComponent* Component, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);
    UFUNCTION()
    void HandleInteractionEnd(UPrimitiveComponent* Component, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex);
    UPROPERTY()
    TObjectPtr<AOWCivilianRescueObjective> RescueObjective;
    bool bPlayerInRange = false;
    bool bRescued = false;
};