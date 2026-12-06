#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OWColossusBoss.generated.h"

class AOWColossusBoss;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWColossusDefeatedSignature, AOWColossusBoss*, DefeatedBoss);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOWColossusPhaseSignature, AOWColossusBoss*, Boss, int32, NewPhase);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOWColossusAttackTelegraphSignature, FName, AttackId, float, TelegraphSeconds);

/**
 * Chapter 2 living-siege boss foundation.
 * Damage is accepted only during authored weak-point windows and is capped
 * per window so disabling the support network creates an opening, not a kill.
 * Blueprint owns attack cycles, repeat exposures, animation and presentation.
 */
UCLASS()
class ENDOFWORLD_API AOWColossusBoss : public ACharacter
{
    GENERATED_BODY()

public:
    AOWColossusBoss();

    UPROPERTY(BlueprintAssignable, Category="Colossus|Events")
    FOWColossusDefeatedSignature OnColossusDefeated;

    UPROPERTY(BlueprintAssignable, Category="Colossus|Events")
    FOWColossusPhaseSignature OnColossusPhaseChanged;

    UPROPERTY(BlueprintAssignable, Category="Colossus|Events")
    FOWColossusAttackTelegraphSignature OnColossusAttackTelegraphNative;

    UFUNCTION(BlueprintCallable, Category="Colossus|Encounter")
    bool StartEncounter();

    UFUNCTION(BlueprintCallable, Category="Colossus|Encounter")
    void ResetEncounter();

    /** Call again from later authored boss attack/stagger cycles to create further damage windows. */
    UFUNCTION(BlueprintCallable, Category="Colossus|Weak Point")
    void ExposeWeakPoint(float ExposureSeconds = 5.0f);

    UFUNCTION(BlueprintCallable, Category="Colossus|Weak Point")
    void CloseWeakPoint();

    UFUNCTION(BlueprintCallable, Category="Colossus|Combat")
    void SignalAttackTelegraph(FName AttackId, float TelegraphSeconds);

    UFUNCTION(BlueprintPure, Category="Colossus|Combat")
    float GetCurrentHealth() const { return CurrentHealth; }

    UFUNCTION(BlueprintPure, Category="Colossus|Combat")
    bool IsWeakPointExposed() const { return bWeakPointExposed; }

    UFUNCTION(BlueprintPure, Category="Colossus|Combat")
    bool IsEncounterActive() const { return bEncounterActive; }

    UFUNCTION(BlueprintPure, Category="Colossus|Combat")
    bool IsDefeated() const { return bIsDefeated; }

    UFUNCTION(BlueprintImplementableEvent, Category="Colossus|Presentation")
    void OnColossusAttackTelegraph(FName AttackId, float TelegraphSeconds);

    UFUNCTION(BlueprintImplementableEvent, Category="Colossus|Presentation")
    void OnColossusWeakPointStateChanged(bool bIsExposed);

protected:
    virtual void BeginPlay() override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|Combat", meta=(ClampMin="1.0"))
    float MaxHealth = 9000.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|Combat", meta=(ClampMin="1.0"))
    float MaxDamagePerExposure = 1800.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|Combat", meta=(ClampMin="0.1"))
    float DefaultExposureSeconds = 5.0f;

private:
    void HandleExposureExpired();
    void UpdatePhaseFromHealth();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Colossus|Combat", meta=(AllowPrivateAccess="true"))
    float CurrentHealth = 9000.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Colossus|Combat", meta=(AllowPrivateAccess="true"))
    int32 CurrentPhase = 1;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Colossus|Combat", meta=(AllowPrivateAccess="true"))
    bool bEncounterActive = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Colossus|Combat", meta=(AllowPrivateAccess="true"))
    bool bWeakPointExposed = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Colossus|Combat", meta=(AllowPrivateAccess="true"))
    bool bIsDefeated = false;

    float DamageAppliedThisExposure = 0.0f;
    FTimerHandle ExposureTimerHandle;
};
