#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWArmoredConvoyObjective.generated.h"

class AOWSupremeWarMachine;
class AOWSupremeAerialEnemy;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWArmoredConvoyCompleted, class AOWArmoredConvoyObjective*, Objective);

UCLASS()
class ENDOFWORLD_API AOWArmoredConvoyObjective : public AActor
{
    GENERATED_BODY()
public:
    AOWArmoredConvoyObjective();

    UPROPERTY(BlueprintAssignable, Category="Mission|Convoy")
    FOWArmoredConvoyCompleted OnConvoyRouteCompleted;

    UFUNCTION(BlueprintCallable, Category="Mission|Convoy|Setup")
    bool ConfigureRoute(const TArray<AActor*>& InCheckpoints, const TArray<AOWSupremeWarMachine*>& InGroundThreats, const TArray<AOWSupremeAerialEnemy*>& InAirThreats);
    UFUNCTION(BlueprintCallable, Category="Mission|Convoy")
    bool BeginConvoyRoute();

    /** Call when the convoy reaches the next authored route checkpoint. Progress is blocked until assigned ambush threats are destroyed. */
    UFUNCTION(BlueprintCallable, Category="Mission|Convoy")
    bool TryAdvanceAtCheckpoint(int32 CheckpointIndex);

    UFUNCTION(BlueprintPure, Category="Mission|Convoy")
    int32 GetCurrentCheckpointIndex() const { return CurrentCheckpointIndex; }

    UFUNCTION(BlueprintPure, Category="Mission|Convoy")
    int32 GetThreatsRemaining() const;

    UFUNCTION(BlueprintPure, Category="Mission|Convoy")
    bool IsConvoyRouteActive() const { return bRouteActive; }

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Convoy")
    void OnConvoyRouteStarted(int32 CheckpointCount);

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Convoy")
    void OnConvoyCheckpointCleared(int32 ClearedCheckpoint, int32 NextCheckpoint);

    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Convoy")
    void OnConvoyAmbushThreatsRemaining(int32 RemainingThreats);

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Convoy")
    TArray<TObjectPtr<AActor>> RouteCheckpoints;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Convoy")
    TArray<TObjectPtr<AOWSupremeWarMachine>> RequiredGroundThreats;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Convoy")
    TArray<TObjectPtr<AOWSupremeAerialEnemy>> RequiredAirThreats;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Convoy", meta=(ClampMin="0.0"))
    float PlayerCheckpointRadius = 2200.0f;

private:
    UFUNCTION()
    void HandleGroundThreatDefeated(AOWSupremeWarMachine* DefeatedThreat);

    UFUNCTION()
    void HandleAirThreatDefeated(AOWSupremeAerialEnemy* DefeatedThreat);

    UPROPERTY()
    TSet<TObjectPtr<AActor>> DefeatedThreats;

    int32 CurrentCheckpointIndex = 0;
    bool bRouteActive = false;
    bool bRouteCompleted = false;
};
