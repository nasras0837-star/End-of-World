#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OWSupremeInfantry.generated.h"

class AAIController;
class AOWCoverPoint;

UENUM(BlueprintType)
enum class EOWSupremeCombatRole : uint8
{
    MeleeAssault UMETA(DisplayName="Melee Assault"),
    RangedSuppressor UMETA(DisplayName="Ranged Suppressor"),
    Flanker UMETA(DisplayName="Flanker"),
    Bulwark UMETA(DisplayName="Bulwark"),
    ShockTrooper UMETA(DisplayName="Shock Trooper"),
    Sentinel UMETA(DisplayName="Sentinel"),
    Warden UMETA(DisplayName="Warden")
};

UCLASS()
class ENDOFWORLD_API AOWSupremeInfantry : public ACharacter
{
    GENERATED_BODY()

public:
    AOWSupremeInfantry();

    UFUNCTION(BlueprintCallable, Category="Supreme|Combat|Nuke Thermal Blade")
    float GetHealthFraction() const { return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f; }

    UFUNCTION(BlueprintCallable, Category="Supreme|Combat|Nuke Thermal Blade")
    bool IsExecutionPending() const { return bExecutionPending; }
    UFUNCTION(BlueprintPure, Category="Supreme|Combat")
    bool IsAttackTelegraphActive() const { return bAttackPending; }
    UFUNCTION(BlueprintPure, Category="Supreme|Combat")
    EOWSupremeCombatRole GetCombatRole() const { return CombatRole; }

    UFUNCTION(BlueprintCallable, Category="Supreme|Combat|Nuke Thermal Blade")
    void ExecuteNukeThermalBlade();

protected:
    virtual void BeginPlay() override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

    void UpdateCombatBehavior();
    void TryAttackPlayer();
    void ResolveAttack();
    void ResetAttack();
    void RequestCombatMoveToActor(AAIController* AI, AActor* Target, float AcceptanceRadius);
    void RequestCombatMoveToLocation(AAIController* AI, const FVector& Goal, float AcceptanceRadius);
    void StopCombatMovement(AAIController* AI);
    bool HasClearAttackLineToPlayer(const AActor* Player) const;
    FVector GetAttackTraceStart(const AActor* Player) const;
    AOWCoverPoint* FindBestEnemyCoverPoint(const AActor* Threat) const;
    void ReleaseEnemyCover();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Supreme|Combat")
    EOWSupremeCombatRole CombatRole = EOWSupremeCombatRole::MeleeAssault;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|Combat")
    float MaxHealth = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Supreme|Combat")
    float CurrentHealth = 100.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|Combat")
    float AttackDamage = 12.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|Combat")
    float AttackRange = 170.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|Combat")
    float PreferredCombatRange = 850.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|Combat")
    float AttackCooldown = 1.8f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|Combat")
    float AttackWindup = 0.65f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|AI")
    float ChaseRange = 2200.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|AI", meta=(ClampMin="100.0"))
    float FlankOrbitDistance = 190.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|AI", meta=(ClampMin="100.0"))
    float RangedLateralRepositionDistance = 420.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|AI", meta=(ClampMin="50.0"))
    float MovementGoalRefreshDistance = 180.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme|AI", meta=(ClampMin="100.0"))
    float ShockChargeSpeed = 520.0f;

    UFUNCTION(BlueprintImplementableEvent, Category="Supreme|Combat")
    void OnAttackTelegraph();

    UFUNCTION(BlueprintImplementableEvent, Category="Supreme|Combat")
    void OnAttackResolved(bool bHitPlayer);

    UFUNCTION(BlueprintImplementableEvent, Category="Supreme|Animation")
    void OnEnemyDamaged(float AppliedDamage);
    UFUNCTION(BlueprintImplementableEvent, Category="Supreme|Animation")
    void OnEnemyDefeated();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Supreme|Combat|Nuke Thermal Blade")
    bool bExecutionPending = false;

    UFUNCTION(BlueprintImplementableEvent, Category="Supreme|Combat|Nuke Thermal Blade")
    void OnNukeThermalBladeExecuted();

    bool bCanAttack = true;
    bool bAttackPending = false;
    FTimerHandle BehaviorTimer;
    FTimerHandle AttackTimer;
    FTimerHandle AttackWindupTimer;
    TWeakObjectPtr<AActor> LastMoveActor;
    FVector LastMoveLocation = FVector::ZeroVector;
    bool bHasMoveRequest = false;
    UPROPERTY(Transient)
    TObjectPtr<AOWCoverPoint> CurrentCoverPoint;
};