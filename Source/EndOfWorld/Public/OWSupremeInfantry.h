#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OWSupremeInfantry.generated.h"

UCLASS()
class ENDOFWORLD_API AOWSupremeInfantry : public ACharacter
{
    GENERATED_BODY()

public:
    AOWSupremeInfantry();

protected:
    virtual void BeginPlay() override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

    void UpdateCombatBehavior();
    void TryAttackPlayer();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|Combat")
    float MaxHealth = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Supreme|Combat")
    float CurrentHealth = 100.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|Combat")
    float AttackDamage = 12.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|Combat")
    float AttackRange = 170.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|Combat")
    float AttackCooldown = 1.4f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|AI")
    float ChaseRange = 2200.0f;

    bool bCanAttack = true;
    FTimerHandle BehaviorTimer;
    FTimerHandle AttackTimer;
};