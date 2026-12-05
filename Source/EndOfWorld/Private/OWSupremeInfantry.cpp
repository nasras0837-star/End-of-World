#include "OWSupremeInfantry.h"

#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "OWPlayerCharacter.h"
#include "TimerManager.h"

AOWSupremeInfantry::AOWSupremeInfantry()
{
    PrimaryActorTick.bCanEverTick = false;
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    GetCharacterMovement()->MaxWalkSpeed = 340.0f;
}

void AOWSupremeInfantry::BeginPlay()
{
    Super::BeginPlay();
    CurrentHealth = MaxHealth;
    GetWorldTimerManager().SetTimer(
        BehaviorTimer, this, &AOWSupremeInfantry::UpdateCombatBehavior, 0.3f, true);
}

void AOWSupremeInfantry::ExecuteNukeThermalBlade()
{
    if (bExecutionPending || CurrentHealth <= 0.0f) return;
    bExecutionPending = true;
    CurrentHealth = 0.0f;
    GetWorldTimerManager().ClearTimer(BehaviorTimer);
    GetWorldTimerManager().ClearTimer(AttackTimer);
    GetWorldTimerManager().ClearTimer(AttackWindupTimer);
    if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
    GetCharacterMovement()->DisableMovement();
    GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    OnNukeThermalBladeExecuted();
    SetLifeSpan(3.0f);
}

void AOWSupremeInfantry::UpdateCombatBehavior()
{
    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(
        UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!IsValid(Player) || !GetController() || bAttackPending || bExecutionPending)
    {
        return;
    }

    const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
    if (Distance > ChaseRange)
    {
        if (AAIController* AI = Cast<AAIController>(GetController()))
        {
            AI->StopMovement();
        }
        return;
    }

    const bool bRanged = CombatRole == EOWSupremeCombatRole::RangedSuppressor;
    const float DesiredRange = bRanged ? PreferredCombatRange : AttackRange * 0.8f;
    if (AAIController* AI = Cast<AAIController>(GetController()))
    {
        if (Distance > DesiredRange)
        {
            AI->MoveToActor(Player, DesiredRange * 0.8f);
        }
        else if (bRanged || Distance <= AttackRange)
        {
            AI->StopMovement();
            TryAttackPlayer();
        }
        else
        {
            AI->MoveToActor(Player, AttackRange * 0.8f);
        }
    }
}

void AOWSupremeInfantry::TryAttackPlayer()
{
    if (!bCanAttack || bAttackPending || !GetWorld())
    {
        return;
    }

    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(
        UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!IsValid(Player))
    {
        return;
    }

    const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
    const bool bRanged = CombatRole == EOWSupremeCombatRole::RangedSuppressor;
    if ((!bRanged && Distance > AttackRange) || (bRanged && Distance > PreferredCombatRange * 1.25f))
    {
        return;
    }

    bCanAttack = false;
    bAttackPending = true;
    OnAttackTelegraph();
    GetWorldTimerManager().SetTimer(AttackWindupTimer, this,
        &AOWSupremeInfantry::ResolveAttack, FMath::Max(0.1f, AttackWindup), false);
}

void AOWSupremeInfantry::ResolveAttack()
{
    bAttackPending = false;
    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(
        UGameplayStatics::GetPlayerCharacter(this, 0));
    bool bHitPlayer = false;

    if (IsValid(Player))
    {
        const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
        if (CombatRole == EOWSupremeCombatRole::MeleeAssault)
        {
            if (Distance <= AttackRange)
            {
                UGameplayStatics::ApplyDamage(Player, AttackDamage, GetController(), this,
                    UDamageType::StaticClass());
                bHitPlayer = true;
            }
        }
        else if (Distance <= PreferredCombatRange * 1.25f && GetWorld())
        {
            const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 70.0f);
            const FVector End = Player->GetActorLocation() + FVector(0.0f, 0.0f, 60.0f);
            FHitResult Hit;
            FCollisionQueryParams Params(SCENE_QUERY_STAT(SupremeRangedAttack), true, this);
            Params.AddIgnoredActor(this);
            if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params)
                && Hit.GetActor() == Player)
            {
                UGameplayStatics::ApplyDamage(Player, AttackDamage, GetController(), this,
                    UDamageType::StaticClass());
                bHitPlayer = true;
            }
        }
    }

    OnAttackResolved(bHitPlayer);
    GetWorldTimerManager().SetTimer(AttackTimer, this,
        &AOWSupremeInfantry::ResetAttack, AttackCooldown, false);
}

void AOWSupremeInfantry::ResetAttack()
{
    bCanAttack = true;
}

float AOWSupremeInfantry::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    if (bExecutionPending) return 0.0f;
    const float AppliedDamage = Super::TakeDamage(
        DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    CurrentHealth = FMath::Clamp(CurrentHealth - AppliedDamage, 0.0f, MaxHealth);
    if (CurrentHealth <= 0.0f)
    {
        GetWorldTimerManager().ClearTimer(BehaviorTimer);
        GetWorldTimerManager().ClearTimer(AttackTimer);
        GetWorldTimerManager().ClearTimer(AttackWindupTimer);
        Destroy();
    }
    return AppliedDamage;
}