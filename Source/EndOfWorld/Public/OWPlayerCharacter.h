#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OWPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class ENDOfWORLD_API AOWPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AOWPlayerCharacter();

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void Fire();
    void Melee();
    void Dodge();
    void StartBlock();
    void StopBlock();
    void StartSprint();
    void StopSprint();
    void ResetDodge();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Ranged")
    float WeaponDamage = 25.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Ranged")
    float WeaponRange = 12000.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Melee")
    float MeleeDamage = 45.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Melee")
    float MeleeRange = 190.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Defense")
    float BlockDamageMultiplier = 0.25f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Defense")
    float DodgeStrength = 950.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Defense")
    float DodgeCooldown = 1.1f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Player")
    float MaxHealth = 250.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Player")
    float CurrentHealth = 250.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat|Defense")
    bool bIsBlocking = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Player")
    bool bIsSprinting = false;

    bool bCanDodge = true;
    FTimerHandle DodgeTimerHandle;
};