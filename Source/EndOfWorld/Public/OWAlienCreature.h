#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OWAlienCreature.generated.h"

UENUM(BlueprintType)
enum class EOWAlienCreatureType : uint8
{
    Stalker UMETA(DisplayName="Stalker"),
    Pouncer UMETA(DisplayName="Pouncer"),
    Spitter UMETA(DisplayName="Spitter"),
    Ravager UMETA(DisplayName="Ravager"),
    Swarmer UMETA(DisplayName="Swarmer")
};

UCLASS()
class ENDOFWORLD_API AOWAlienCreature : public ACharacter
{
    GENERATED_BODY()

public:
    AOWAlienCreature();

    UFUNCTION(BlueprintPure, Category="Alien Creature")
    EOWAlienCreatureType GetCreatureType() const { return CreatureType; }

    UFUNCTION(BlueprintPure, Category="Alien Creature")
    float GetHealthFraction() const { return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f; }

    UFUNCTION(BlueprintPure, Category="Alien Creature|Control")
    bool IsSupremeControlled() const { return bSupremeControlled; }

    UFUNCTION(BlueprintCallable, Category="Alien Creature|Control")
    void SetSupremeControlled(bool bControlled);

protected:
    virtual void BeginPlay() override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

    void UpdateCreatureBehavior();
    void TryCreatureAttack();
    void ResolveCreatureAttack();
    void ResetCreatureAttack();
    void RequestCreatureMove(const FVector& Goal, float AcceptanceRadius);
    bool HasClearLineToPlayer(const AActor* Player) const;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Alien Creature")
    EOWAlienCreatureType CreatureType = EOWAlienCreatureType::Stalker;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Alien Creature|Control")
    bool bSupremeControlled = true;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Alien Creature|Combat", meta=(ClampMin="1.0"))
    float MaxHealth = 90.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Alien Creature|Combat")
    float CurrentHealth = 90.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Alien Creature|Combat")
    float AttackDamage = 16.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Alien Creature|Combat")
    float AttackRange = 180.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Alien Creature|Combat")
    float PreferredRange = 850.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Alien Creature|Combat")
    float AttackWindup = 0.8f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Alien Creature|Combat")
    float AttackCooldown = 2.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Alien Creature|AI")
    float DetectionRange = 2600.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Alien Creature|AI")
    float MoveGoalRefreshDistance = 200.0f;

    UFUNCTION(BlueprintImplementableEvent, Category="Alien Creature|Combat")
    void OnCreatureAttackTelegraph();

    UFUNCTION(BlueprintImplementableEvent, Category="Alien Creature|Combat")
    void OnCreatureAttackResolved(bool bHitPlayer);

    UFUNCTION(BlueprintImplementableEvent, Category="Alien Creature|Combat")
    void OnCreatureDamaged(float AppliedDamage);

    UFUNCTION(BlueprintImplementableEvent, Category="Alien Creature|Combat")
    void OnCreatureDefeated();

    UFUNCTION(BlueprintImplementableEvent, Category="Alien Creature|Control")
    void OnSupremeControlChanged(bool bControlled);

private:
    bool bAttackPending = false;
    bool bCanAttack = true;
    bool bDefeated = false;
    bool bHasMoveGoal = false;
    FVector LastMoveGoal = FVector::ZeroVector;
    FTimerHandle BehaviorTimer;
    FTimerHandle AttackTimer;
    FTimerHandle AttackWindupTimer;
};
