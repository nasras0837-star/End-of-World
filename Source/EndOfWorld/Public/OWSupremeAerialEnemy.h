#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OWSupremeAerialEnemy.generated.h"

class AOWSupremeAerialEnemy;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWAerialEnemyDefeatedNative, AOWSupremeAerialEnemy*, DefeatedEnemy);

UENUM(BlueprintType)
enum class EOWSupremeAerialEnemyType : uint8
{
    ScoutDrone UMETA(DisplayName="Scout Drone"),
    Interceptor UMETA(DisplayName="Interceptor"),
    Striker UMETA(DisplayName="Striker"),
    Bomber UMETA(DisplayName="Bomber"),
    Gunship UMETA(DisplayName="Gunship")
};

UCLASS()
class ENDOFWORLD_API AOWSupremeAerialEnemy : public ACharacter
{
    GENERATED_BODY()

public:
    AOWSupremeAerialEnemy();

    UPROPERTY(BlueprintAssignable, Category="Supreme Aerial Enemy|Events")
    FOWAerialEnemyDefeatedNative OnAerialEnemyDefeatedNative;

    UFUNCTION(BlueprintPure, Category="Supreme Aerial Enemy")
    EOWSupremeAerialEnemyType GetAerialEnemyType() const { return EnemyType; }

    UFUNCTION(BlueprintPure, Category="Supreme Aerial Enemy|Combat")
    float GetHealthFraction() const { return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f; }

    UFUNCTION(BlueprintPure, Category="Supreme Aerial Enemy|Combat")
    bool IsDefeated() const { return bDefeated; }

protected:
    virtual void BeginPlay() override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

    void UpdateFlightBehavior();
    void TryAerialAttack();
    void ResolveAerialAttack();
    void ResetAerialAttack();
    void MoveInAir(const FVector& DesiredLocation);
    bool HasClearLineToPlayer(const AActor* Player) const;
    FVector GetDesiredOrbitLocation(const AActor* Player) const;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Supreme Aerial Enemy")
    EOWSupremeAerialEnemyType EnemyType = EOWSupremeAerialEnemyType::Interceptor;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme Aerial Enemy|Flight", meta=(ClampMin="100.0"))
    float FlightSpeed = 650.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme Aerial Enemy|Flight", meta=(ClampMin="100.0"))
    float PreferredAltitude = 900.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme Aerial Enemy|Flight", meta=(ClampMin="100.0"))
    float OrbitRadius = 1050.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme Aerial Enemy|Flight", meta=(ClampMin="0.0"))
    float MovementAcceleration = 1.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme Aerial Enemy|Combat", meta=(ClampMin="1.0"))
    float MaxHealth = 180.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Supreme Aerial Enemy|Combat")
    float CurrentHealth = 180.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme Aerial Enemy|Combat")
    float AttackDamage = 18.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme Aerial Enemy|Combat")
    float AttackRange = 1800.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme Aerial Enemy|Combat")
    float AttackWindup = 1.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme Aerial Enemy|Combat")
    float AttackCooldown = 2.5f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme Aerial Enemy|AI")
    float DetectionRange = 4200.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Supreme Aerial Enemy|AI")
    float MovementDeadZone = 140.0f;

    UFUNCTION(BlueprintImplementableEvent, Category="Supreme Aerial Enemy|Flight")
    void OnFlightModeStarted();

    UFUNCTION(BlueprintImplementableEvent, Category="Supreme Aerial Enemy|Flight")
    void OnFlightModeChanged(float Altitude, float Speed);

    UFUNCTION(BlueprintImplementableEvent, Category="Supreme Aerial Enemy|Combat")
    void OnAerialAttackTelegraph();

    UFUNCTION(BlueprintImplementableEvent, Category="Supreme Aerial Enemy|Combat")
    void OnAerialAttackResolved(bool bHitPlayer);

    UFUNCTION(BlueprintImplementableEvent, Category="Supreme Aerial Enemy|Combat")
    void OnAerialEnemyDamaged(float AppliedDamage);

    UFUNCTION(BlueprintImplementableEvent, Category="Supreme Aerial Enemy|Combat")
    void OnAerialEnemyDefeated();

private:
    bool bAttackPending = false;
    bool bCanAttack = true;
    bool bDefeated = false;
    float OrbitDirection = 1.0f;
    float CurrentAltitude = 0.0f;
    FTimerHandle FlightTimer;
    FTimerHandle AttackTimer;
    FTimerHandle AttackWindupTimer;
};
