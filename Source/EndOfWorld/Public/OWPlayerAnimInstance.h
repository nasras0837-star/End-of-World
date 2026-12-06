#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "OWPlayerCharacter.h"
#include "OWPlayerAnimInstance.generated.h"

UENUM(BlueprintType)
enum class EOWLocomotionState : uint8
{
    Idle,
    Moving,
    Sprinting,
    Airborne,
    Downed,
    Dead
};

/**
 * Native animation data bridge for Mike Fate.
 * Assign this class as the parent of the player Animation Blueprint.
 */
UCLASS(Blueprintable, Abstract)
class ENDOFWORLD_API UOWPlayerAnimInstance : public UAnimInstance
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
    bool bShouldMove = false;

    UPROPERTY(BlueprintReadOnly, Category="Animation|Locomotion")
    bool bIsAccelerating = false;

    UPROPERTY(BlueprintReadOnly, Category="Animation|Locomotion")
    bool bIsFalling = false;

    UPROPERTY(BlueprintReadOnly, Category="Animation|Locomotion")
    bool bIsCrouched = false;

    UPROPERTY(BlueprintReadOnly, Category="Animation|Locomotion")
    bool bIsSprinting = false;

    UPROPERTY(BlueprintReadOnly, Category="Animation|Locomotion")
    EOWLocomotionState LocomotionState = EOWLocomotionState::Idle;

    UPROPERTY(BlueprintReadOnly, Category="Animation|Combat")
    bool bIsInCover = false;

    UPROPERTY(BlueprintReadOnly, Category="Animation|Combat")
    bool bIsPeekingFromCover = false;

    UPROPERTY(BlueprintReadOnly, Category="Animation|Combat")
    bool bIsInHighCover = false;

    UPROPERTY(BlueprintReadOnly, Category="Animation|Combat")
    bool bIsBlocking = false;

    UPROPERTY(BlueprintReadOnly, Category="Animation|Combat")
    bool bIsAiming = false;

    UPROPERTY(BlueprintReadOnly, Category="Animation|Combat")
    bool bIsDowned = false;

    UPROPERTY(BlueprintReadOnly, Category="Animation|Combat")
    bool bIsKilled = false;

    UPROPERTY(BlueprintReadOnly, Category="Animation|Combat")
    EOWWeaponType ActiveWeaponType = EOWWeaponType::NukeThermalAssaultRifle;

private:
    UPROPERTY(Transient)
    TObjectPtr<AOWPlayerCharacter> CachedPlayer;
};
