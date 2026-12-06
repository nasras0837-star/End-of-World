#include "OWInvasionCarrierBoss.h"

#include "Components/SceneComponent.h"
#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "OWPlayerCharacter.h"
#include "TimerManager.h"

AOWInvasionCarrierBoss::AOWInvasionCarrierBoss()
{
    PrimaryActorTick.bCanEverTick = false;
    BossRoot = CreateDefaultSubobject<USceneComponent>(TEXT("BossRoot"));
    SetRootComponent(BossRoot);

    // Collision-only graybox target so existing player weapon traces can damage the carrier.
    // Replace this volume with authored carrier mesh and weak-point collision during content production.
    UBoxComponent* DamageVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("CarrierDamageVolume"));
    DamageVolume->SetupAttachment(BossRoot);
    DamageVolume->SetBoxExtent(FVector(900.0f, 360.0f, 240.0f));
    DamageVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    DamageVolume->SetCollisionObjectType(ECC_WorldDynamic);
    DamageVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    DamageVolume->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
    DamageVolume->SetGenerateOverlapEvents(false);
}

void AOWInvasionCarrierBoss::BeginPlay()
{
    Super::BeginPlay();
    CurrentHealth = MaxHealth;
}

bool AOWInvasionCarrierBoss::StartBossEncounter()
{
    if (bDefeated || bEncounterActive || !GetWorld()) return false;
    bEncounterActive = true;
    CurrentHealth = MaxHealth;
    CurrentPhase = EOWCarrierBossPhase::ArmoredApproach;
    bWeakPointExposed = false;
    bAttackPending = false;
    OnBossPhaseChanged(CurrentPhase);
    OnBossWeakPointStateChanged(false);
    GetWorldTimerManager().SetTimer(AttackTimer, this,
        &AOWInvasionCarrierBoss::BeginAttack, FMath::Max(0.1f, AttackInterval), false);
    return true;
}

void AOWInvasionCarrierBoss::ChooseNextAttack()
{
    TArray<EOWCarrierBossAttack> Choices;
    Choices.Add(EOWCarrierBossAttack::EnergySalvo);
    Choices.Add(EOWCarrierBossAttack::GroundShockwave);
    if (CurrentPhase != EOWCarrierBossPhase::ArmoredApproach)
    {
        Choices.Add(EOWCarrierBossAttack::CoreBeam);
        Choices.Add(EOWCarrierBossAttack::ReinforcementDrop);
    }
    if (Choices.Num() > 1 && Choices.Contains(CurrentAttack))
        Choices.Remove(CurrentAttack);
    CurrentAttack = Choices[FMath::RandRange(0, Choices.Num() - 1)];
}

void AOWInvasionCarrierBoss::BeginAttack()
{
    if (!bEncounterActive || bDefeated || bAttackPending) return;
    ChooseNextAttack();
    bAttackPending = true;
    OnBossAttackTelegraph(CurrentAttack);
    GetWorldTimerManager().SetTimer(WindupTimer, this,
        &AOWInvasionCarrierBoss::ResolveAttack, FMath::Max(0.2f, AttackWindup), false);
}

void AOWInvasionCarrierBoss::ResolveAttack()
{
    if (!bEncounterActive || bDefeated) return;
    bAttackPending = false;
    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(
        UGameplayStatics::GetPlayerCharacter(this, 0));
    bool bHitPlayer = false;

    if (IsValid(Player) && GetWorld())
    {
        const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
        if (CurrentAttack == EOWCarrierBossAttack::GroundShockwave && Distance <= 700.0f)
        {
            UGameplayStatics::ApplyDamage(Player, 38.0f, nullptr, this, UDamageType::StaticClass());
            bHitPlayer = true;
        }
        else if (CurrentAttack == EOWCarrierBossAttack::EnergySalvo ||
            CurrentAttack == EOWCarrierBossAttack::CoreBeam)
        {
            const float Range = CurrentAttack == EOWCarrierBossAttack::CoreBeam ? 4200.0f : 2500.0f;
            if (Distance <= Range)
            {
                const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 180.0f);
                const FVector End = Player->GetActorLocation() + FVector(0.0f, 0.0f, 60.0f);
                FHitResult Hit;
                FCollisionQueryParams Params(SCENE_QUERY_STAT(CarrierBossAttack), true, this);
                if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params)
                    && Hit.GetActor() == Player)
                {
                    const float Damage = CurrentAttack == EOWCarrierBossAttack::CoreBeam ? 48.0f : 24.0f;
                    UGameplayStatics::ApplyDamage(Player, Damage, nullptr, this, UDamageType::StaticClass());
                    bHitPlayer = true;
                }
            }
        }
    }

    OnBossAttackResolved(CurrentAttack, bHitPlayer);
    if (CurrentPhase != EOWCarrierBossPhase::ArmoredApproach)
        ForceExposeWeakPoint(WeakPointExposureDuration);
    GetWorldTimerManager().SetTimer(AttackTimer, this,
        &AOWInvasionCarrierBoss::BeginAttack, AttackInterval, false);
}

void AOWInvasionCarrierBoss::ForceExposeWeakPoint(float Duration)
{
    if (bDefeated || !bEncounterActive) return;
    bWeakPointExposed = true;
    OnBossWeakPointStateChanged(true);
    GetWorldTimerManager().SetTimer(WeakPointTimer, this,
        &AOWInvasionCarrierBoss::CloseWeakPoint, FMath::Max(0.1f, Duration), false);
}

void AOWInvasionCarrierBoss::CloseWeakPoint()
{
    if (!bWeakPointExposed) return;
    bWeakPointExposed = false;
    OnBossWeakPointStateChanged(false);
}

void AOWInvasionCarrierBoss::UpdatePhase()
{
    const float HealthFraction = GetHealthFraction();
    EOWCarrierBossPhase NewPhase = EOWCarrierBossPhase::ArmoredApproach;
    if (HealthFraction <= 0.30f)
        NewPhase = EOWCarrierBossPhase::ExposedCore;
    else if (HealthFraction <= 0.65f)
        NewPhase = EOWCarrierBossPhase::WeaponsUnleashed;

    if (NewPhase != CurrentPhase)
    {
        CurrentPhase = NewPhase;
        OnBossPhaseChanged(CurrentPhase);
        if (CurrentPhase != EOWCarrierBossPhase::ArmoredApproach)
            ForceExposeWeakPoint(WeakPointExposureDuration);
    }
}

float AOWInvasionCarrierBoss::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    if (!bEncounterActive || bDefeated || DamageAmount <= 0.0f) return 0.0f;
    const float Multiplier = bWeakPointExposed
        ? ExposedDamageMultiplier : ArmoredDamageMultiplier;
    const float AppliedDamage = Super::TakeDamage(DamageAmount * Multiplier,
        DamageEvent, EventInstigator, DamageCauser);
    CurrentHealth = FMath::Clamp(CurrentHealth - AppliedDamage, 0.0f, MaxHealth);
    UpdatePhase();

    if (CurrentHealth <= 0.0f)
    {
        bDefeated = true;
        GetWorldTimerManager().ClearTimer(AttackTimer);
        GetWorldTimerManager().ClearTimer(WindupTimer);
        GetWorldTimerManager().ClearTimer(WeakPointTimer);
        bEncounterActive = false;
        OnBossDefeated();
        OnCarrierBossDefeatedNative.Broadcast(this);
        SetLifeSpan(8.0f);
    }
    return AppliedDamage;
}
