#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OWColossusBoss.generated.h"

class AOWColossusBoss;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWColossusDefeatedSignature, AOWColossusBoss*, DefeatedBoss);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOWColossusPhaseSignature, AOWColossusBoss*, Boss, int32, NewPhase);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOWColossusAttackTelegraphSignature, FName, AttackId, float, TelegraphSeconds);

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

    UFUNCTION(BlueprintCallable, Category="Colossus|Weak Point")
    void ExposeWeakPoint(float ExposureSeconds = 5.0f);

    UFUNCTION(BlueprintCallable, Category="Colossus|Weak Point")
    void CloseWeakPoint();

    UFUNCTION(BlueprintCallable, Category="Colossus|Combat")
    void SignalAttackTelegraph(FName AttackId, float TelegraphSeconds);

    UFUNCTION(BlueprintCallable, Category="Colossus|Combat")
    void CompleteAttackRecovery();

    UFUNCTION(BlueprintPure, Category="Colossus|Combat")
    float GetCurrentHealth() const { return CurrentHealth; }

    UFUNCTION(BlueprintPure, Category="Colossus|Combat")
    int32 GetCurrentPhase() const { return CurrentPhase; }

    UFUNCTION(BlueprintPure, Category="Colossus|Combat")
    bool IsWeakPointExposed() const { return bWeakPointExposed; }

    UFUNCTION(BlueprintPure, Category="Colossus|Combat")
    bool IsEncounterActive() const { return bEncounterActive; }

    UFUNCTION(BlueprintPure, Category="Colossus|Combat")
    bool IsDefeated() const { return bIsDefeated; }

    UFUNCTION(BlueprintImplementableEvent, Category="Colossus|Presentation")
    void OnColossusAttackTelegraph(FName AttackId, float TelegraphSeconds);

    UFUNCTION(BlueprintImplementableEvent, Category="Colossus|Presentation")
    void OnColossusAttackExecutionRequested(FName AttackId, int32 CombatPhase);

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

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|Combat")
    TArray<FName> PhaseOneAttackIds = { FName(TEXT("GroundSlam")), FName(TEXT("SiegePulse")), FName(TEXT("ForwardCharge")), FName(TEXT("DebrisSweep")) };

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|Combat")
    TArray<FName> PhaseTwoAttackIds = { FName(TEXT("DoubleGroundSlam")), FName(TEXT("RakingSweep")), FName(TEXT("SiegePulseOverload")), FName(TEXT("CrushingCharge")) };

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|Combat")
    TArray<FName> PhaseThreeAttackIds = { FName(TEXT("CataclysmSlam")), FName(TEXT("CrossArenaRake")), FName(TEXT("OverloadSurge")), FName(TEXT("RuinousCharge")) };

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|Combat", meta=(ClampMin="0.1"))
    float RecoveryDelayBeforeNextAttack = 1.25f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|Combat", meta=(ClampMin="0.1"))
    float PhaseOneExposureSeconds = 3.5f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|Combat", meta=(ClampMin="0.1"))
    float PhaseTwoExposureSeconds = 2.75f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|Combat", meta=(ClampMin="0.1"))
    float PhaseThreeExposureSeconds = 2.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|Combat", meta=(ClampMin="0.1"))
    float PhaseOneTelegraphSeconds = 1.6f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|Combat", meta=(ClampMin="0.1"))
    float PhaseTwoTelegraphSeconds = 1.25f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|Combat", meta=(ClampMin="0.1"))
    float PhaseThreeTelegraphSeconds = 0.95f;

private:
    void HandleExposureExpired();
    void UpdatePhaseFromHealth();
    void BeginNextAttackCycle();
    FName ChooseNextAttackPattern() const;
    float GetCurrentPhaseExposureSeconds() const;
    float GetCurrentPhaseTelegraphSeconds() const;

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

    bool bAttackCycleInProgress = false;
    float DamageAppliedThisExposure = 0.0f;
    FName LastAttackPatternId;
    FTimerHandle ExposureTimerHandle;
    FTimerHandle AttackCycleTimerHandle;
};
