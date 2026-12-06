#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWColossusArenaPhaseController.generated.h"

class AOWColossusBoss;
class AOWCityDestructionSetPiece;

/**
 * Drives authored arena state changes from the Colossus health phase delegate.
 * Designers assign route/cover actors and deterministic destruction set pieces.
 */
UCLASS(Blueprintable)
class ENDOFWORLD_API AOWColossusArenaPhaseController : public AActor
{
    GENERATED_BODY()

public:
    AOWColossusArenaPhaseController();

    UFUNCTION(BlueprintCallable, Category="Colossus|Arena")
    void BindToColossus(AOWColossusBoss* Boss);

    UFUNCTION(BlueprintCallable, Category="Colossus|Arena")
    void ApplyArenaPhase(int32 NewPhase);

    UFUNCTION(BlueprintImplementableEvent, Category="Colossus|Arena|Presentation")
    void OnArenaPhaseApplied(int32 PreviousPhase, int32 NewPhase);

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus|Arena")
    TObjectPtr<AOWColossusBoss> ColossusBoss;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus|Arena|Phase 2")
    TArray<TObjectPtr<AOWCityDestructionSetPiece>> PhaseTwoDestructionSetPieces;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus|Arena|Phase 2")
    TArray<TObjectPtr<AActor>> PhaseTwoEnableActors;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus|Arena|Phase 2")
    TArray<TObjectPtr<AActor>> PhaseTwoDisableActors;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus|Arena|Phase 3")
    TArray<TObjectPtr<AOWCityDestructionSetPiece>> PhaseThreeDestructionSetPieces;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus|Arena|Phase 3")
    TArray<TObjectPtr<AActor>> PhaseThreeEnableActors;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus|Arena|Phase 3")
    TArray<TObjectPtr<AActor>> PhaseThreeDisableActors;

private:
    UFUNCTION()
    void HandleColossusPhaseChanged(AOWColossusBoss* Boss, int32 NewPhase);

    void SetActorsEnabled(const TArray<TObjectPtr<AActor>>& Actors, bool bEnabled);
    void TriggerSetPieces(const TArray<TObjectPtr<AOWCityDestructionSetPiece>>& SetPieces);

    int32 LastAppliedPhase = 1;
};
