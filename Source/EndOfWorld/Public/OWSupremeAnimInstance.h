#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "OWSupremeInfantry.h"
#include "OWSupremeAnimInstance.generated.h"

/** Native state bridge for Supreme infantry Animation Blueprints. */
UCLASS(Blueprintable, Abstract)
class ENDOFWORLD_API UOWSupremeAnimInstance : public UAnimInstance
{
    GENERATED_BODY()

public:
    virtual void NativeUpdateAnimation(float DeltaSeconds) override;

    UPROPERTY(BlueprintReadOnly, Category="Animation|Locomotion")
    float GroundSpeed = 0.0f;
    UPROPERTY(BlueprintReadOnly, Category="Animation|Locomotion")
    float MovementDirection = 0.0f;
    UPROPERTY(BlueprintReadOnly, Category="Animation|Locomotion")
    float VerticalSpeed = 0.0f;
    UPROPERTY(BlueprintReadOnly, Category="Animation|Locomotion")
    bool bIsMoving = false;
    UPROPERTY(BlueprintReadOnly, Category="Animation|Locomotion")
    bool bIsFalling = false;
    UPROPERTY(BlueprintReadOnly, Category="Animation|Combat")
    bool bIsAttackTelegraphing = false;
    UPROPERTY(BlueprintReadOnly, Category="Animation|Combat")
    bool bIsExecutionPending = false;
    UPROPERTY(BlueprintReadOnly, Category="Animation|Combat")
    float HealthFraction = 1.0f;
    UPROPERTY(BlueprintReadOnly, Category="Animation|Combat")
    EOWSupremeCombatRole CombatRole = EOWSupremeCombatRole::MeleeAssault;

private:
    UPROPERTY(Transient)
    TObjectPtr<AOWSupremeInfantry> CachedEnemy;
};
