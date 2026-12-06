#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWHoldTheLineObjective.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWHoldTheLineCompleted, class AOWHoldTheLineObjective*, Objective);

/**
 * Tracks an evacuation-corridor defense. Registered hostile actors contest the
 * perimeter while they remain inside the configured radius. Progress pauses
 * under pressure rather than silently completing through an active breach.
 */
UCLASS()
class ENDOFWORLD_API AOWHoldTheLineObjective : public AActor
{
    GENERATED_BODY()
public:
    AOWHoldTheLineObjective();

    UFUNCTION(BlueprintCallable, Category="Mission|Defense")
    bool BeginDefense();

    UFUNCTION(BlueprintCallable, Category="Mission|Defense")
    bool RegisterThreat(AActor* Threat);

    UFUNCTION(BlueprintCallable, Category="Mission|Defense")
    bool UnregisterThreat(AActor* Threat);

    UFUNCTION(BlueprintPure, Category="Mission|Defense")
    float GetRemainingDefenseTime() const { return FMath::Max(0.0f, DefenseDuration - DefenseElapsed); }

    UFUNCTION(BlueprintPure, Category="Mission|Defense")
    bool IsDefenseActive() const { return bDefenseActive; }

    UPROPERTY(BlueprintAssignable, Category="Mission|Defense|Events")
    FOWHoldTheLineCompleted OnDefenseCompleted;

protected:
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Defense", meta=(ClampMin="10.0"))
    float DefenseDuration = 90.0f;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Defense", meta=(ClampMin="100.0"))
    float DefenseRadius = 1800.0f;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Defense")
    FText DefenseCallout = FText::FromString(TEXT("Hold the evacuation corridor"));

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Defense")
    void OnDefenseStarted(float DurationSeconds);

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Defense")
    void OnDefenseProgressChanged(float RemainingSeconds, int32 ContestingThreats);

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Defense")
    void OnDefenseCompletedPresentation();

private:
    int32 CountContestingThreats();
    UPROPERTY(Transient)
    TArray<TObjectPtr<AActor>> RegisteredThreats;
    float DefenseElapsed = 0.0f;
    float ProgressBroadcastAccumulator = 0.0f;
    bool bDefenseActive = false;
    bool bDefenseComplete = false;
};
