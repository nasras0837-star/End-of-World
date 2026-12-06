#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWCivilianRescueObjective.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWCivilianRescueCompleted, AOWCivilianRescueObjective*, Objective);

/**
 * Chapter 1 civilian rescue controller. Assign civilian actors in the level,
 * call RescueCivilian from their Blueprint interaction after the rescue action
 * succeeds, and advance only after the required number are rescued.
 */
UCLASS()
class ENDOFWORLD_API AOWCivilianRescueObjective : public AActor
{
    GENERATED_BODY()

public:
    AOWCivilianRescueObjective();

    UPROPERTY(BlueprintAssignable, Category="Mission|Rescue|Events")
    FOWCivilianRescueCompleted OnRescueCompleted;

    UFUNCTION(BlueprintCallable, Category="Mission|Rescue|Setup")
    bool ConfigureCiviliansToRescue(const TArray<AActor*>& InCivilians, int32 InRequiredCount = 3);

    UFUNCTION(BlueprintCallable, Category="Mission|Rescue")
    bool BeginRescueObjective();

    UFUNCTION(BlueprintCallable, Category="Mission|Rescue")
    bool RescueCivilian(AActor* Civilian);

    UFUNCTION(BlueprintPure, Category="Mission|Rescue")
    int32 GetRescuedCount() const { return RescuedCivilians.Num(); }

    UFUNCTION(BlueprintPure, Category="Mission|Rescue")
    int32 GetRequiredRescueCount() const { return RequiredRescueCount; }

    UFUNCTION(BlueprintPure, Category="Mission|Rescue")
    bool IsRescueComplete() const { return bRescueComplete; }

protected:
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Rescue")
    TArray<TObjectPtr<AActor>> CiviliansToRescue;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Rescue", meta=(ClampMin="1"))
    int32 RequiredRescueCount = 3;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Rescue")
    bool bRequirePlayerNearby = true;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Rescue", meta=(ClampMin="100.0"))
    float PlayerInteractionRadius = 450.0f;

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Rescue")
    void OnRescueObjectiveStarted(int32 RequiredCount);

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Rescue")
    void OnCivilianRescued(AActor* Civilian, int32 RescuedCount, int32 RequiredCount);

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Rescue")
    void OnAllRequiredCiviliansRescued();

private:
    UPROPERTY(Transient)
    TSet<TObjectPtr<AActor>> RescuedCivilians;

    bool bObjectiveStarted = false;
    bool bRescueComplete = false;
};
