#include "OWAlienCreature.h"

#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "OWPlayerCharacter.h"
#include "TimerManager.h"

AOWAlienCreature::AOWAlienCreature()
{
    PrimaryActorTick.bCanEverTick = false;
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    GetCharacterMovement()->MaxWalkSpeed = 360.0f;
}

void AOWAlienCreature::BeginPlay()
{
    Super::BeginPlay();

    switch (CreatureType)
    {
    case EOWAlienCreatureType::Stalker:
        GetCharacterMovement()->MaxWalkSpeed = 420.0f;
        MaxHealth = FMath::Max(MaxHealth, 105.0f);
        AttackWindup = FMath::Min(AttackWindup, 0.55f);
        break;
    case EOWAlienCreatureType::Pouncer:
        GetCharacterMovement()->MaxWalkSpeed = 510.0f;
        AttackRange = FMath::Max(AttackRange, 230.0f);
        AttackDamage = FMath::Max(AttackDamage, 25.0f);
        AttackWindup = FMath::Max(AttackWindup, 0.9f);
        break;
    case EOWAlienCreatureType::Spitter:
        GetCharacterMovement()->MaxWalkSpeed = 245.0f;
        PreferredRange = FMath::Max(PreferredRange, 1050.0f);
        AttackRange = PreferredRange * 1.2f;
        AttackDamage = FMath::Max(AttackDamage, 14.0f);
        break;
    case EOWAlienCreatureType::Ravager:
        GetCharacterMovement()->MaxWalkSpeed = 285.0f;
        MaxHealth = FMath::Max(MaxHealth, 220.0f);
        AttackDamage = FMath::Max(AttackDamage, 30.0f);
        AttackRange = FMath::Max(AttackRange, 220.0f);
        AttackWindup = FMath::Max(AttackWindup, 1.15f);
        AttackCooldown = FMath::Max(AttackCooldown, 2.3f);
        break;
    case EOWAlienCreatureType::Swarmer:
        GetCharacterMovement()->MaxWalkSpeed = 465.0f;
        MaxHealth = FMath::Min(MaxHealth, 55.0f);
        AttackDamage = FMath::Min(AttackDamage, 8.0f);
        AttackCooldown = FMath::Min(AttackCooldown, 1.0f);
        break;
    default:
        break;
    }

    CurrentHealth = MaxHealth;
    GetWorldTimerManager().SetTimer(BehaviorTimer, this,
        &AOWAlienCreature::UpdateCreatureBehavior, 0.35f, true);
}

void AOWAlienCreature::SetSupremeControlled(bool bControlled)
{
    if (bSupremeControlled == bControlled) return;
    bSupremeControlled = bControlled;
    OnSupremeControlChanged(bSupremeControlled);
}

float AOWAlienCreature::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    const float AppliedDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    if (bDefeated || AppliedDamage <= 0.0f) return 0.0f;

    CurrentHealth = FMath::Max(0.0f, CurrentHealth - AppliedDamage);
    OnCreatureDamaged(AppliedDamage);
    if (CurrentHealth <= 0.0f)
    {
        bDefeated = true;
        GetWorldTimerManager().ClearTimer(BehaviorTimer);
        GetWorldTimerManager().ClearTimer(AttackTimer);
        GetWorldTimerManager().ClearTimer(AttackWindupTimer);
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
        GetCharacterMovement()->DisableMovement();
        GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        OnCreatureDefeated();
        SetLifeSpan(3.0f);
    }
    return AppliedDamage;
}

void AOWAlienCreature::RequestCreatureMove(const FVector& Goal, float AcceptanceRadius)
{
    AAIController* AI = Cast<AAIController>(GetController());
    if (!IsValid(AI)) return;
    if (bHasMoveGoal && FVector::DistSquared(LastMoveGoal, Goal) <= FMath::Square(MoveGoalRefreshDistance)) return;
    AI->MoveToLocation(Goal, AcceptanceRadius);
    LastMoveGoal = Goal;
    bHasMoveGoal = true;
}

bool AOWAlienCreature::HasClearLineToPlayer(const AActor* Player) const
{
    if (!IsValid(Player) || !GetWorld()) return false;
    const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    const FVector End = Player->GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(AlienCreatureAttackLOS), true, this);
    Params.AddIgnoredActor(this);
    return GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params)
        && Hit.GetActor() == Player;
}

void AOWAlienCreature::UpdateCreatureBehavior()
{
    if (bDefeated || bAttackPending || !GetController()) return;
    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(
        UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!IsValid(Player) || Player->IsDowned() || Player->IsKilled()) return;

    const float Distance = FVector::Dist2D(GetActorLocation(), Player->GetActorLocation());
    if (Distance > DetectionRange)
    {
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
        bHasMoveGoal = false;
        return;
    }

    if (CreatureType == EOWAlienCreatureType::Spitter)
    {
        if (Distance < PreferredRange * 0.7f)
        {
            const FVector Away = (GetActorLocation() - Player->GetActorLocation()).GetSafeNormal2D();
            RequestCreatureMove(Player->GetActorLocation() + Away * PreferredRange, 130.0f);
        }
        else if (Distance > PreferredRange * 1.1f || !HasClearLineToPlayer(Player))
        {
            const FVector Away = (GetActorLocation() - Player->GetActorLocation()).GetSafeNormal2D();
            const FVector Side = FVector::CrossProduct(FVector::UpVector, Away).GetSafeNormal();
            const float Sign = (GetUniqueID() % 2 == 0) ? 1.0f : -1.0f;
            RequestCreatureMove(Player->GetActorLocation() + Away * PreferredRange + Side * 300.0f * Sign, 120.0f);
        }
        else
        {
            if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
            bHasMoveGoal = false;
            TryCreatureAttack();
        }
        return;
    }

    if (CreatureType == EOWAlienCreatureType::Stalker)
    {
        const float Sign = (GetUniqueID() % 2 == 0) ? 1.0f : -1.0f;
        FVector Radial = -Player->GetActorForwardVector().GetSafeNormal2D();
        Radial = Radial.RotateAngleAxis(Sign * 78.0f, FVector::UpVector);
        RequestCreatureMove(Player->GetActorLocation() + Radial * 210.0f, 70.0f);
        if (Distance <= AttackRange && HasClearLineToPlayer(Player)) TryCreatureAttack();
        return;
    }

    if (Distance > AttackRange * 0.85f)
    {
        RequestCreatureMove(Player->GetActorLocation(), CreatureType == EOWAlienCreatureType::Pouncer ? 110.0f : 90.0f);
    }
    else if (HasClearLineToPlayer(Player))
    {
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
        bHasMoveGoal = false;
        TryCreatureAttack();
    }
}

void AOWAlienCreature::TryCreatureAttack()
{
    if (!bCanAttack || bAttackPending || bDefeated) return;
    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(
        UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!IsValid(Player) || Player->IsDowned() || Player->IsKilled() ||
        !HasClearLineToPlayer(Player)) return;

    const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
    const bool bRanged = CreatureType == EOWAlienCreatureType::Spitter;
    if ((!bRanged && Distance > AttackRange * 1.15f) ||
        (bRanged && Distance > PreferredRange * 1.2f)) return;

    const FVector Direction = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
    SetActorRotation(FRotationMatrix::MakeFromX(Direction).Rotator());
    bCanAttack = false;
    bAttackPending = true;
    OnCreatureAttackTelegraph();
    GetWorldTimerManager().SetTimer(AttackWindupTimer, this,
        &AOWAlienCreature::ResolveCreatureAttack, FMath::Max(0.15f, AttackWindup), false);
}

void AOWAlienCreature::ResolveCreatureAttack()
{
    bAttackPending = false;
    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(
        UGameplayStatics::GetPlayerCharacter(this, 0));
    bool bHit = false;
    if (IsValid(Player) && !Player->IsDowned() && !Player->IsKilled() && HasClearLineToPlayer(Player))
    {
        const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
        const bool bRanged = CreatureType == EOWAlienCreatureType::Spitter;
        if ((bRanged && Distance <= PreferredRange * 1.2f) ||
            (!bRanged && Distance <= AttackRange * 1.15f))
        {
            UGameplayStatics::ApplyDamage(Player, AttackDamage, GetController(), this,
                UDamageType::StaticClass());
            bHit = true;
        }
    }
    OnCreatureAttackResolved(bHit);
    GetWorldTimerManager().SetTimer(AttackTimer, this,
        &AOWAlienCreature::ResetCreatureAttack, FMath::Max(0.1f, AttackCooldown), false);
}

void AOWAlienCreature::ResetCreatureAttack()
{
    bCanAttack = true;
}
