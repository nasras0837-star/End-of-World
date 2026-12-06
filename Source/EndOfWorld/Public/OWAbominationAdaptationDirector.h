#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWAbominationAdaptationDirector.generated.h"

class AOWCampaignDirector;

USTRUCT(BlueprintType)
struct FOWAbominationStrategyRule
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Abomination|Adaptation")
    FName StrategyId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Abomination|Adaptation", meta=(ClampMin="1"))
    int32 UsesBeforeAdaptation = 2;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Abomination|Adaptation")
    FName AdaptationResponseId = NAME_None;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOWAbominationAdaptationEvent,
    FName, StrategyId, FName, ResponseId, int32, DistinctAdaptationsCompleted);

/** Tracks repeated player tactics and signals readable creature counter-adaptations. */
UCLASS()
class ENDOFWORLD_API AOWAbominationAdaptationDirector : public AActor
{
    GENERATED_BODY()

public:
    AOWAbominationAdaptationDirector();

    UPROPERTY(BlueprintAssignable, Category="Chapter 5|Abomination|Events")
    FOWAbominationAdaptationEvent OnAdaptationTriggered;

    UFUNCTION(BlueprintCallable, Category="Chapter 5|Abomination")
    bool BeginAdaptationTracking();

    /** Call from combat telemetry when a meaningful player tactic is used. */
    UFUNCTION(BlueprintCallable, Category="Chapter 5|Abomination")
    bool RecordPlayerStrategy(FName StrategyId);

    UFUNCTION(BlueprintPure, Category="Chapter 5|Abomination")
    int32 GetDistinctAdaptationsCompleted() const { return AdaptedStrategies.Num(); }

    UFUNCTION(BlueprintPure, Category="Chapter 5|Abomination")
    bool HasAdaptedToStrategy(FName StrategyId) const { return AdaptedStrategies.Contains(StrategyId); }

protected:
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Chapter 5|Abomination|Progression")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Chapter 5|Abomination|Adaptation")
    TArray<FOWAbominationStrategyRule> StrategyRules;

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 5|Abomination|Presentation")
    void OnAbominationAdaptationStarted();

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 5|Abomination|Presentation")
    void OnAbominationAdapted(FName StrategyId, FName ResponseId);

private:
    TMap<FName, int32> StrategyUseCounts;
    TSet<FName> AdaptedStrategies;
    bool bTracking = false;
    bool bComplete = false;
};
