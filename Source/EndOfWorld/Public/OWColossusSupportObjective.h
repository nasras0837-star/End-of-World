#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWColossusSupportObjective.generated.h"

class AOWColossusBoss;
class AOWCampaignDirector;
class AOWColossusSupportEmitter;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWColossusSupportProgressSignature, int32, RemainingEmitters);

/**
 * Requires the player to destroy every assigned support emitter before the
 * Colossus' weak point can be exposed. Place and configure in the Chapter 2 map.
 */
UCLASS()
class ENDOFWORLD_API AOWColossusSupportObjective : public AActor
{
    GENERATED_BODY()

public:
    AOWColossusSupportObjective();

    UPROPERTY(BlueprintAssignable, Category="Colossus Objective|Events")
    FOWColossusSupportProgressSignature OnSupportEmitterCountChanged;

    UPROPERTY(BlueprintAssignable, Category="Colossus Objective|Events")
    FOWColossusSupportProgressSignature OnSupportNetworkDisabled;

    UFUNCTION(BlueprintCallable, Category="Colossus Objective")
    bool BeginSupportObjective();

    UFUNCTION(BlueprintPure, Category="Colossus Objective")
    int32 GetRemainingEmitterCount() const;

    UFUNCTION(BlueprintPure, Category="Colossus Objective")
    bool IsComplete() const { return bComplete; }

protected:
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus Objective")
    TObjectPtr<AOWColossusBoss> Colossus;

    /** Campaign director must be on Chapter 2 / BreakTheArmor before this objective starts. */
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus Objective|Progression")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus Objective|Progression")
    FName CampaignBeatId = FName(TEXT("BreakTheArmor"));

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus Objective")
    TArray<TObjectPtr<AOWColossusSupportEmitter>> RequiredEmitters;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus Objective", meta=(ClampMin="0.1"))
    float WeakPointExposureSeconds = 7.0f;

private:
    UFUNCTION()
    void HandleEmitterDisabled(AOWColossusSupportEmitter* Emitter);
    void CompleteSupportNetwork();

    UPROPERTY()
    TSet<TObjectPtr<AOWColossusSupportEmitter>> DisabledEmitters;

    bool bStarted = false;
    bool bComplete = false;
};
