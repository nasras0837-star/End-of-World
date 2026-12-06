#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWInvasionCarrierBoss.generated.h"

class USceneComponent;
class AOWPlayerCharacter;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWCarrierBossDefeatedNative, AOWInvasionCarrierBoss*, DefeatedBoss);

UENUM(BlueprintType)
enum class EOWCarrierBossPhase : uint8
{
    ArmoredApproach UMETA(DisplayName="Armored Approach"),
    WeaponsUnleashed UMETA(DisplayName="Weapons Unleashed"),
    ExposedCore UMETA(DisplayName="Exposed Core")
};

UENUM(BlueprintType)
enum class EOWCarrierBossAttack : uint8
{
    EnergySalvo UMETA(DisplayName="Energy Salvo"),
    CoreBeam UMETA(DisplayName="Core Beam"),
    GroundShockwave UMETA(DisplayName="Ground Shockwave"),
    ReinforcementDrop UMETA(DisplayName="Reinforcement Drop")
};

UCLASS()
class ENDOFWORLD_API AOWInvasionCarrierBoss : public AActor
{
    GENERATED_BODY()

public:
    AOWInvasionCarrierBoss();

    UPROPERTY(BlueprintAssignable, Category="Boss|Carrier|Events")
    FOWCarrierBossDefeatedNative OnCarrierBossDefeatedNative;

    UFUNCTION(BlueprintCallable, Category="Boss|Carrier")
    bool StartBossEncounter();

    UFUNCTION(BlueprintPure, Category="Boss|Carrier")
    bool IsBossEncounterActive() const { return bEncounterActive; }

    UFUNCTION(BlueprintPure, Category="Boss|Carrier")
    bool IsDefeated() const { return bDefeated; }

    UFUNCTION(BlueprintPure, Category="Boss|Carrier")
    float GetHealthFraction() const { return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f; }

    UFUNCTION(BlueprintPure, Category="Boss|Carrier")
    EOWCarrierBossPhase GetCurrentPhase() const { return CurrentPhase; }

    UFUNCTION(BlueprintPure, Category="Boss|Carrier")
    bool IsWeakPointExposed() const { return bWeakPointExposed; }

    UFUNCTION(BlueprintCallable, Category="Boss|Carrier")
    void ForceExposeWeakPoint(float Duration = 5.0f);

    UFUNCTION(BlueprintImplementableEvent, Category="Boss|Carrier")
    void OnBossPhaseChanged(EOWCarrierBossPhase NewPhase);

    UFUNCTION(BlueprintImplementableEvent, Category="Boss|Carrier")
    void OnBossAttackTelegraph(EOWCarrierBossAttack Attack);

    UFUNCTION(BlueprintImplementableEvent, Category="Boss|Carrier")
    void OnBossAttackResolved(EOWCarrierBossAttack Attack, bool bHitPlayer);

    UFUNCTION(BlueprintImplementableEvent, Category="Boss|Carrier")
    void OnBossWeakPointStateChanged(bool bExposed);

    UFUNCTION(BlueprintImplementableEvent, Category="Boss|Carrier")
    void OnBossDefeated();

protected:
    virtual void BeginPlay() override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Boss|Carrier")
    TObjectPtr<USceneComponent> BossRoot;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Boss|Carrier")
    float MaxHealth = 2400.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Boss|Carrier")
    float CurrentHealth = 2400.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Boss|Carrier")
    float ArmoredDamageMultiplier = 0.15f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Boss|Carrier")
    float ExposedDamageMultiplier = 1.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Boss|Carrier")
    float WeakPointExposureDuration = 5.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Boss|Carrier")
    float AttackWindup = 1.2f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Boss|Carrier")
    float AttackInterval = 3.5f;

private:
    void BeginAttack();
    void ResolveAttack();
    void UpdatePhase();
    void CloseWeakPoint();
    void ChooseNextAttack();

    EOWCarrierBossPhase CurrentPhase = EOWCarrierBossPhase::ArmoredApproach;
    EOWCarrierBossAttack CurrentAttack = EOWCarrierBossAttack::EnergySalvo;
    bool bWeakPointExposed = false;
    bool bAttackPending = false;
    bool bDefeated = false;
    bool bEncounterActive = false;
    FTimerHandle AttackTimer;
    FTimerHandle WindupTimer;
    FTimerHandle WeakPointTimer;
};
