#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWHelicopterFireSupportObjective.generated.h"

class AOWSupremeAerialEnemy;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWHelicopterSupportCompleted, class AOWHelicopterFireSupportObjective*, Objective);

UCLASS()
class ENDOFWORLD_API AOWHelicopterFireSupportObjective : public AActor
{
    GENERATED_BODY()
public:
    AOWHelicopterFireSupportObjective();
    UPROPERTY(BlueprintAssignable, Category="Mission|Helicopter")
    FOWHelicopterSupportCompleted OnSupportRunCompleted;
    UFUNCTION(BlueprintCallable, Category="Mission|Helicopter|Setup")
    bool ConfigureRequiredTargets(const TArray<AOWSupremeAerialEnemy*>& InTargets);
    UFUNCTION(BlueprintCallable, Category="Mission|Helicopter")
    bool BeginSupportRun();
    UFUNCTION(BlueprintPure, Category="Mission|Helicopter")
    int32 GetTargetsRemaining() const { return FMath::Max(0, RequiredTargets.Num() - DefeatedTargets.Num()); }
    UFUNCTION(BlueprintPure, Category="Mission|Helicopter")
    bool IsSupportRunActive() const { return bRunActive; }
    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Helicopter")
    void OnSupportRunStarted(int32 TotalTargets);
    UFUNCTION(BlueprintImplementableEvent, Category="Mission|Helicopter")
    void OnSupportTargetDestroyed(int32 RemainingTargets);
protected:
    virtual void BeginPlay() override;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Mission|Helicopter")
    TArray<TObjectPtr<AOWSupremeAerialEnemy>> RequiredTargets;
private:
    UFUNCTION()
    void HandleTargetDefeated(AOWSupremeAerialEnemy* DefeatedTarget);
    UPROPERTY()
    TSet<TObjectPtr<AOWSupremeAerialEnemy>> DefeatedTargets;
    bool bRunActive = false;
    bool bRunCompleted = false;
};
