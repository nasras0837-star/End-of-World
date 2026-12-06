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
    }

    CurrentHealth = FMath::Max(1.0f, MaxHealth);
    CurrentPhase = 1;
    DamageAppliedThisExposure = 0.0f;
    bEncounterActive = false;
    bWeakPointExposed = false;
    bIsDefeated = false;
    GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    SetActorEnableCollision(true);
    OnColossusWeakPointStateChanged(false);
}

void AOWColossusBoss::ExposeWeakPoint(float ExposureSeconds)
{
    if (!bEncounterActive || bIsDefeated)
    {
        return;
    }

    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(ExposureTimerHandle);
    }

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
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(ExposureTimerHandle);
    }

    if (bWeakPointExposed)
    {
        bWeakPointExposed = false;
        OnColossusWeakPointStateChanged(false);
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
