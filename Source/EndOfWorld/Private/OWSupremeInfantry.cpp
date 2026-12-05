#include "OWSupremeInfantry.h"

#include "AIController.h"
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
        BehaviorTimer, this, &AOWSupremeInfantry::UpdateCombatBehavior, 0.35f, true);
}

void AOWSupremeInfantry::UpdateCombatBehavior()
{
    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(
        UGameplayStatics::GetPlayerCharacter(this, 0));

    if (!IsValid(Player) || !GetController())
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

    if (AAIController* AI = Cast<AAIController>(GetController()))
    {
        if (Distance > AttackRange * 0.85f)
        {
            AI->MoveToActor(Player, AttackRange * 0.75f);
        }
        else
        {
            AI->StopMovement();
            TryAttackPlayer();
        }
    }
}

void AOWSupremeInfantry::TryAttackPlayer()
{
    if (!bCanAttack)
    {
        return;
    }

    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(
        UGameplayStatics::GetPlayerCharacter(this, 0));

    if (!IsValid(Player) ||
        FVector::Dist(GetActorLocation(), Player->GetActorLocation()) > AttackRange)
    {
        return;
    }

    bCanAttack = false;
    UGameplayStatics::ApplyDamage(Player, AttackDamage, GetController(), this,
        UDamageType::StaticClass());

    GetWorldTimerManager().SetTimer(
        AttackTimer, [this]() { bCanAttack = true; }, AttackCooldown, false);
}

float AOWSupremeInfantry::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    const float AppliedDamage = Super::TakeDamage(
        DamageAmount, DamageEvent, EventInstigator, DamageCauser);

    CurrentHealth = FMath::Clamp(CurrentHealth - AppliedDamage, 0.0f, MaxHealth);
    if (CurrentHealth <= 0.0f)
    {
        GetWorldTimerManager().ClearTimer(BehaviorTimer);
        GetWorldTimerManager().ClearTimer(AttackTimer);
        Destroy();
    }

    return AppliedDamage;
}