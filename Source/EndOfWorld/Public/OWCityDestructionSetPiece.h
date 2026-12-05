#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWCityDestructionSetPiece.generated.h"

class UNiagaraSystem;
class USoundBase;

UENUM(BlueprintType)
enum class EOWCityDestructionStage : uint8
{
    Intact,
    Impacted,
    Collapsed
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
    FOWCityDestructionStageChanged, EOWCityDestructionStage, NewStage, FVector, EventLocation);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOWCityDestructionCompleted);

/**
 * Authored, deterministic destruction for a major city landmark/building.
 * Designers provide intact/damaged/destroyed actor variants; this actor swaps
 * them in stages and broadcasts events for civilian reactions, objectives,
 * camera work, audio, and navigation updates.
 */
UCLASS(Blueprintable)
class ENDOFWORLD_API AOWCityDestructionSetPiece : public AActor
{
    GENERATED_BODY()

public:
    AOWCityDestructionSetPiece();

    UPROPERTY(BlueprintAssignable, Category="City Destruction")
    FOWCityDestructionStageChanged OnDestructionStageChanged;

    UPROPERTY(BlueprintAssignable, Category="City Destruction")
    FOWCityDestructionCompleted OnDestructionCompleted;

    /** Starts the authored impact/collapse sequence. Safe to call only once until reset. */
    UFUNCTION(BlueprintCallable, Category="City Destruction")
    void TriggerDestruction(FVector ImpactLocation);

    /** Restores the intact variant, useful for editor iteration and scripted resets. */
    UFUNCTION(BlueprintCallable, Category="City Destruction")
    void ResetDestruction();

    UFUNCTION(BlueprintPure, Category="City Destruction")
    EOWCityDestructionStage GetDestructionStage() const { return CurrentStage; }

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="City Destruction|Variants")
    TObjectPtr<AActor> IntactVariant;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="City Destruction|Variants")
    TObjectPtr<AActor> ImpactedVariant;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="City Destruction|Variants")
    TObjectPtr<AActor> CollapsedVariant;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="City Destruction|Timing", meta=(ClampMin="0.0"))
    float CollapseDelay = 2.5f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="City Destruction|Effects")
    TObjectPtr<UNiagaraSystem> ImpactEffect;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="City Destruction|Effects")
    TObjectPtr<UNiagaraSystem> CollapseEffect;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="City Destruction|Effects")
    TObjectPtr<USoundBase> ImpactSound;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="City Destruction|Effects")
    TObjectPtr<USoundBase> CollapseSound;

private:
    void SetVariantVisible(AActor* Variant, bool bVisible);
    void CompleteCollapse();

    UPROPERTY(VisibleInstanceOnly, Category="City Destruction")
    EOWCityDestructionStage CurrentStage = EOWCityDestructionStage::Intact;

    FVector LastImpactLocation = FVector::ZeroVector;
    FTimerHandle CollapseTimerHandle;
    bool bHasTriggered = false;
};
