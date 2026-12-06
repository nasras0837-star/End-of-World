#include "OWColossusBoss.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"

AOWColossusBoss::AOWColossusBoss()
{
    PrimaryActorTick.bCanEverTick = false;
    GetCharacterMovement()->MaxWalkSpeed = 260.0f;
}

void AOWColossusBoss::BeginPlay()
{
    Super::BeginPlay();
    ResetEncounter();
}

bool AOWColossusBoss::StartEncounter()
{
    if (bIsDefeated || bEncounterActive)
    {
        return false;
    }

    bEncounterActive = true;
    CloseWeakPoint();
    return true;
}

void AOWColossusBoss::ResetEncounter()
{
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(ExposureTimerHandle);
        World->GetTimerManager().ClearTimer(AttackCycleTimerHandle);
    }

    CurrentHealth = FMath::Max(1.0f, MaxHealth);
    CurrentPhase = 1;
    DamageAppliedThisExposure = 0.0f;
    LastAttackPatternId = NAME_None;
    bAttackCycleInProgress = false;
    bEncounterActive = false;
    bWeakPointExposed = false;
    bIsDefeated = false;
    GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    SetActorEnableCollision(true);
    OnColossusWeakPointStateChanged(false);
}

void AOWColossusBoss::ExposeWeakPoint(float ExposureSeconds)
{
    if (!bEncounterActive || bIsDefeated || bAttackCycleInProgress)
    {
        return;
    }

    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(ExposureTimerHandle);
        World->GetTimerManager().ClearTimer(AttackCycleTimerHandle);
    }

    bAttackCycleInProgress = false;
    DamageAppliedThisExposure = 0.0f;
    bWeakPointExposed = true;
    OnColossusWeakPointStateChanged(true);

    const float Duration = ExposureSeconds > 0.0f ? ExposureSeconds : DefaultExposureSeconds;
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().SetTimer(
            ExposureTimerHandle, this, &AOWColossusBoss::HandleExposureExpired,
            FMath::Max(0.1f, Duration), false);
    }
}

void AOWColossusBoss::CloseWeakPoint()
{
    const bool bWasExposed = bWeakPointExposed;
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(ExposureTimerHandle);
    }

    if (bWasExposed)
    {
        bWeakPointExposed = false;
        OnColossusWeakPointStateChanged(false);

        if (bEncounterActive && !bIsDefeated && !bAttackCycleInProgress)
        {
            bAttackCycleInProgress = true;
            if (UWorld* World = GetWorld())
            {
                World->GetTimerManager().SetTimer(
                    AttackCycleTimerHandle, this, &AOWColossusBoss::BeginNextAttackCycle,
                    FMath::Max(0.1f, RecoveryDelayBeforeNextAttack), false);
            }
        }
    }
}

void AOWColossusBoss::HandleExposureExpired()
{
    CloseWeakPoint();
}

void AOWColossusBoss::SignalAttackTelegraph(FName AttackId, float TelegraphSeconds)
{
    if (bEncounterActive && !bIsDefeated && !AttackId.IsNone())
    {
        const float SafeTelegraphSeconds = FMath::Max(0.0f, TelegraphSeconds);
        OnColossusAttackTelegraphNative.Broadcast(AttackId, SafeTelegraphSeconds);
        OnColossusAttackTelegraph(AttackId, SafeTelegraphSeconds);
    }
}

FName AOWColossusBoss::ChooseNextAttackPattern() const
{
    const TArray<FName>* PhasePatterns = &PhaseOneAttackIds;
    if (CurrentPhase == 2)
    {
        PhasePatterns = &PhaseTwoAttackIds;
    }
    else if (CurrentPhase >= 3)
    {
        PhasePatterns = &PhaseThreeAttackIds;
    }

    TArray<FName> AvailablePatterns;
    for (const FName PatternId : *PhasePatterns)
    {
        if (!PatternId.IsNone() && PatternId != LastAttackPatternId)
        {
            AvailablePatterns.Add(PatternId);
        }
    }

    if (AvailablePatterns.IsEmpty())
    {
        for (const FName PatternId : *PhasePatterns)
        {
            if (!PatternId.IsNone())
            {
                AvailablePatterns.Add(PatternId);
            }
        }
    }

    if (AvailablePatterns.IsEmpty())
    {
        return NAME_None;
    }

    return AvailablePatterns[FMath::RandRange(0, AvailablePatterns.Num() - 1)];
}

void AOWColossusBoss::BeginNextAttackCycle()
{
    if (!bEncounterActive || bIsDefeated || bWeakPointExposed || !bAttackCycleInProgress)
    {
        return;
    }

    const FName AttackId = ChooseNextAttackPattern();
    if (AttackId.IsNone())
    {
        bAttackCycleInProgress = false;
        UE_LOG(LogTemp, Error, TEXT("Colossus has no valid AttackPatternIds; next attack cycle was not started."));
        return;
    }

    LastAttackPatternId = AttackId;
    SignalAttackTelegraph(AttackId, GetCurrentPhaseTelegraphSeconds());
    OnColossusAttackExecutionRequested(AttackId, CurrentPhase);
}

void AOWColossusBoss::CompleteAttackRecovery()
{
    if (!bEncounterActive || bIsDefeated || !bAttackCycleInProgress || bWeakPointExposed)
    {
        return;
    }

    bAttackCycleInProgress = false;
    ExposeWeakPoint(GetCurrentPhaseExposureSeconds());
}


float AOWColossusBoss::GetCurrentPhaseExposureSeconds() const
{
    if (CurrentPhase >= 3)
    {
        return PhaseThreeExposureSeconds;
    }
    return CurrentPhase == 2 ? PhaseTwoExposureSeconds : PhaseOneExposureSeconds;
}

float AOWColossusBoss::GetCurrentPhaseTelegraphSeconds() const
{
    if (CurrentPhase >= 3)
    {
        return PhaseThreeTelegraphSeconds;
    }
    return CurrentPhase == 2 ? PhaseTwoTelegraphSeconds : PhaseOneTelegraphSeconds;
}

float AOWColossusBoss::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    if (!bEncounterActive || !bWeakPointExposed || bIsDefeated || DamageAmount <= 0.0f)
    {
        return 0.0f;
    }

    const float ExposureBudget = FMath::Max(1.0f, MaxDamagePerExposure);
    const float RemainingExposureDamage = FMath::Max(0.0f, ExposureBudget - DamageAppliedThisExposure);
    const float AppliedDamage = FMath::Min3(DamageAmount, CurrentHealth, RemainingExposureDamage);
    if (AppliedDamage <= 0.0f)
    {
        CloseWeakPoint();
        return 0.0f;
    }

    CurrentHealth = FMath::Max(0.0f, CurrentHealth - AppliedDamage);
    DamageAppliedThisExposure += AppliedDamage;
    CloseWeakPoint();

    if (CurrentHealth <= 0.0f)
    {
        bIsDefeated = true;
        bEncounterActive = false;
        bAttackCycleInProgress = false;
        if (UWorld* World = GetWorld())
        {
            World->GetTimerManager().ClearTimer(AttackCycleTimerHandle);
        }
        GetCharacterMovement()->DisableMovement();
        SetActorEnableCollision(false);
        OnColossusDefeated.Broadcast(this);
        return AppliedDamage;
    }

    UpdatePhaseFromHealth();
    return AppliedDamage;
}

void AOWColossusBoss::UpdatePhaseFromHealth()
{
    const float HealthRatio = CurrentHealth / FMath::Max(1.0f, MaxHealth);
    const int32 NewPhase = HealthRatio > 0.66f ? 1 : (HealthRatio > 0.33f ? 2 : 3);
    if (NewPhase != CurrentPhase)
    {
        CurrentPhase = NewPhase;
        OnColossusPhaseChanged.Broadcast(this, CurrentPhase);
    }
}
