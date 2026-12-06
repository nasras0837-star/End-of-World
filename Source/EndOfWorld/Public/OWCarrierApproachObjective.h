#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWCarrierApproachObjective.generated.h"

class AOWEncounterDirector;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWCarrierApproachCompleted, class AOWCarrierApproachObjective*, Objective);

UCLASS()
class ENDOFWORLD_API AOWCarrierApproachObjective : public AActor
{
    GENERATED_BODY()
public:
    AOWCarrierApproachObjective();

    UPROPERTY(BlueprintAssignable, Category="Mission|Carrier Approach")
    FOWCarrierApproachCompleted OnApproachCompleted;

    UFUNCTION(BlueprintCallable, Category="Mission|Carrier Approach|Setup")
    bool ConfigureApproach(const TArray<AActor*>& InCheckpoints, AOWEncounterDirector* InGuardEncounter);
    UFUNCTION(BlueprintCallable, Category="Mission|Carrier Approach")
    bool BeginApproach();

    /** Called when Mike reaches the currently active approach marker. */
    UFUNCTION(BlueprintCallable, Category="Mission|Carrier Approach")
    bool TryAdvanceAtCheckpoint(int32 CheckpointIndex);

    UFUNCTION(BlueprintPure, Category="Mission|Carrier Approach")
    bool IsGuardEncounterCleared() const;

    UFUNCTION(BlueprintPure, Category="Mission|Carrier Approach")
    int32 GetCurrentCheckpointIndex() const { return CurrentCheckpointIndex; }

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Carrier Approach")
    void OnCarrierApproachStarted(int32 CheckpointCount);

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Carrier Approach")
    void OnCarrierApproachCheckpointCleared(int32 ClearedIndex, int32 NextIndex);

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Carrier Approach")
    void OnCarrierApproachGuardEncounterCleared();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Carrier Approach")
    TArray<TObjectPtr<AActor>> ApproachCheckpoints;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Carrier Approach")
    TObjectPtr<AOWEncounterDirector> CarrierGuardEncounter;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Carrier Approach", meta=(ClampMin="0.0"))
    float CheckpointRadius = 1800.0f;

private:
    UFUNCTION()
    void HandleGuardEncounterCompleted();

    int32 CurrentCheckpointIndex = 0;
    bool bApproachActive = false;
    bool bApproachCompleted = false;
    bool bGuardEncounterCleared = false;
};
