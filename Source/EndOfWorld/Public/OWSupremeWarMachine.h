#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OWSupremeWarMachine.generated.h"

class AOWSupremeWarMachine;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWWarMachineDefeatedNative, AOWSupremeWarMachine*, DefeatedMachine);

UENUM(BlueprintType)
enum class EOWSupremeWarMachineType : uint8
{
    SentryDrone UMETA(DisplayName="Sentry Drone"),
    HunterMech UMETA(DisplayName="Hunter Mech"),
    SiegeWalker UMETA(DisplayName="Siege Walker"),
    Juggernaut UMETA(DisplayName="Juggernaut"),
    ArtilleryPlatform UMETA(DisplayName="Artillery Platform")
};

UCLASS()
class ENDOFWORLD_API AOWSupremeWarMachine : public ACharacter
{
    GENERATED_BODY()

public:
    AOWSupremeWarMachine();
    UPROPERTY(BlueprintAssignable, Category="Supreme War Machine|Events")
    FOWWarMachineDefeatedNative OnWarMachineDefeatedNative;

    UFUNCTION(BlueprintPure, Category="Supreme War Machine")
    EOWSupremeWarMachineType GetWarMachineType() const { return MachineType; }

    UFUNCTION(BlueprintPure, Category="Supreme War Machine|Combat")
    float GetHealthFraction() const { return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f; }

    UFUNCTION(BlueprintPure, Category="Supreme War Machine|Combat")
    bool IsDefeated() const { return bDefeated; }

protected:
    virtual void BeginPlay() override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

    void UpdateMachineBehavior();
    void TryMachineAttack();
    void ResolveMachineAttack();
    void ResetMachineAttack();
    bool HasClearLineToPlayer(const AActor* Player) const;
    void RequestMachineMove(const FVector& Goal, float AcceptanceRadius);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Supreme War Machine")
    EOWSupremeWarMachineType MachineType = EOWSupremeWarMachineType::HunterMech;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme War Machine|Combat", meta=(ClampMin="1.0"))
    float MaxHealth = 250.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Supreme War Machine|Combat")
    float CurrentHealth = 250.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme War Machine|Combat")
    float AttackDamage = 24.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme War Machine|Combat")
    float AttackRange = 300.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme War Machine|Combat")
    float PreferredRange = 1050.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme War Machine|Combat")
    float AttackWindup = 1.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme War Machine|Combat")
    float AttackCooldown = 2.4f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme War Machine|AI")
    float DetectionRange = 3200.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme War Machine|AI")
    float MoveGoalRefreshDistance = 250.0f;

    UFUNCTION(BlueprintImplementableEvent, Category="Supreme War Machine|Combat")
    void OnMachineAttackTelegraph();

    UFUNCTION(BlueprintImplementableEvent, Category="Supreme War Machine|Combat")
    void OnMachineAttackResolved(bool bHitPlayer);

    UFUNCTION(BlueprintImplementableEvent, Category="Supreme War Machine|Combat")
    void OnMachineDamaged(float AppliedDamage);

    UFUNCTION(BlueprintImplementableEvent, Category="Supreme War Machine|Combat")
    void OnMachineDefeated();

    UFUNCTION(BlueprintImplementableEvent, Category="Supreme War Machine|Presentation")
    void OnMachineMovementModeChanged(bool bRangedMode);

private:
    bool bAttackPending = false;
    bool bCanAttack = true;
    bool bDefeated = false;
    bool bHasMoveGoal = false;
    bool bHasReportedMovementMode = false;
    bool bLastRangedMode = false;
    FVector LastMoveGoal = FVector::ZeroVector;
    FTimerHandle BehaviorTimer;
    FTimerHandle AttackTimer;
    FTimerHandle AttackWindupTimer;
};
