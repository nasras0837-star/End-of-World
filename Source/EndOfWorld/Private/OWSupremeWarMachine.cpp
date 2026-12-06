#include "OWSupremeWarMachine.h"

#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "OWPlayerCharacter.h"
#include "TimerManager.h"

AOWSupremeWarMachine::AOWSupremeWarMachine()
{
    PrimaryActorTick.bCanEverTick = false;
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    GetCharacterMovement()->MaxWalkSpeed = 260.0f;
}

void AOWSupremeWarMachine::BeginPlay()
{
    Super::BeginPlay();

    switch (MachineType)
    {
    case EOWSupremeWarMachineType::SentryDrone:
        GetCharacterMovement()->MaxWalkSpeed = 520.0f;
        MaxHealth = FMath::Max(MaxHealth, 110.0f);
        AttackDamage = FMath::Max(AttackDamage, 12.0f);
        PreferredRange = FMath::Max(PreferredRange, 900.0f);
        AttackCooldown = FMath::Min(AttackCooldown, 1.15f);
        break;
    case EOWSupremeWarMachineType::HunterMech:
        GetCharacterMovement()->MaxWalkSpeed = 390.0f;
        MaxHealth = FMath::Max(MaxHealth, 340.0f);
        AttackDamage = FMath::Max(AttackDamage, 24.0f);
        AttackRange = FMath::Max(AttackRange, 300.0f);
        break;
    case EOWSupremeWarMachineType::SiegeWalker:
        GetCharacterMovement()->MaxWalkSpeed = 145.0f;
        MaxHealth = FMath::Max(MaxHealth, 1150.0f);
        AttackDamage = FMath::Max(AttackDamage, 48.0f);
        PreferredRange = FMath::Max(PreferredRange, 1650.0f);
        AttackWindup = FMath::Max(AttackWindup, 1.7f);
        AttackCooldown = FMath::Max(AttackCooldown, 3.4f);
        break;
    case EOWSupremeWarMachineType::Juggernaut:
        GetCharacterMovement()->MaxWalkSpeed = 185.0f;
        MaxHealth = FMath::Max(MaxHealth, 1750.0f);
        AttackDamage = FMath::Max(AttackDamage, 58.0f);
        AttackRange = FMath::Max(AttackRange, 360.0f);
        AttackWindup = FMath::Max(AttackWindup, 1.55f);
        AttackCooldown = FMath::Max(AttackCooldown, 3.0f);
        break;
    case EOWSupremeWarMachineType::ArtilleryPlatform:
        GetCharacterMovement()->MaxWalkSpeed = 95.0f;
        MaxHealth = FMath::Max(MaxHealth, 2200.0f);
        AttackDamage = FMath::Max(AttackDamage, 68.0f);
        PreferredRange = FMath::Max(PreferredRange, 2100.0f);
        AttackWindup = FMath::Max(AttackWindup, 2.1f);
        AttackCooldown = FMath::Max(AttackCooldown, 4.0f);
        break;
    default:
        break;
    }

    CurrentHealth = MaxHealth;
    GetWorldTimerManager().SetTimer(BehaviorTimer, this,
        &AOWSupremeWarMachine::UpdateMachineBehavior, 0.4f, true);
}

float AOWSupremeWarMachine::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    const float AppliedDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    if (bDefeated || AppliedDamage <= 0.0f) return 0.0f;

    CurrentHealth = FMath::Max(0.0f, CurrentHealth - AppliedDamage);
    OnMachineDamaged(AppliedDamage);
    if (CurrentHealth <= 0.0f)
    {
        bDefeated = true;
        GetWorldTimerManager().ClearTimer(BehaviorTimer);
        GetWorldTimerManager().ClearTimer(AttackTimer);
        GetWorldTimerManager().ClearTimer(AttackWindupTimer);
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
        GetCharacterMovement()->DisableMovement();
        GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        OnMachineDefeated();
        OnWarMachineDefeatedNative.Broadcast(this);
        SetLifeSpan(5.0f);
    }
    return AppliedDamage;
}

void AOWSupremeWarMachine::RequestMachineMove(const FVector& Goal, float AcceptanceRadius)
{
    AAIController* AI = Cast<AAIController>(GetController());
    if (!IsValid(AI)) return;
    if (bHasMoveGoal && FVector::DistSquared(LastMoveGoal, Goal) <= FMath::Square(MoveGoalRefreshDistance)) return;
    AI->MoveToLocation(Goal, AcceptanceRadius);
    LastMoveGoal = Goal;
    bHasMoveGoal = true;
}

bool AOWSupremeWarMachine::HasClearLineToPlayer(const AActor* Player) const
{
    if (!IsValid(Player) || !GetWorld()) return false;
    const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 90.0f);
    const FVector End = Player->GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(SupremeMachineAttackLOS), true, this);
    Params.AddIgnoredActor(this);
    return GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params)
        && Hit.GetActor() == Player;
}

void AOWSupremeWarMachine::UpdateMachineBehavior()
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

    const bool bRanged = MachineType == EOWSupremeWarMachineType::SentryDrone ||
        MachineType == EOWSupremeWarMachineType::SiegeWalker ||
        MachineType == EOWSupremeWarMachineType::ArtilleryPlatform;

    if (bRanged)
    {
        if (Distance < PreferredRange * 0.65f)
        {
            const FVector Away = (GetActorLocation() - Player->GetActorLocation()).GetSafeNormal2D();
            RequestMachineMove(Player->GetActorLocation() + Away * PreferredRange, 180.0f);
        }
        else if (Distance > PreferredRange * 1.15f || !HasClearLineToPlayer(Player))
        {
            const FVector Away = (GetActorLocation() - Player->GetActorLocation()).GetSafeNormal2D();
            const FVector Side = FVector::CrossProduct(FVector::UpVector, Away).GetSafeNormal();
            const float Sign = (GetUniqueID() % 2 == 0) ? 1.0f : -1.0f;
            RequestMachineMove(Player->GetActorLocation() + Away * PreferredRange + Side * 380.0f * Sign, 160.0f);
        }
        else
        {
            if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
            bHasMoveGoal = false;
            TryMachineAttack();
        }
        if (!bHasReportedMovementMode || !bLastRangedMode)
        {
            bHasReportedMovementMode = true;
            bLastRangedMode = true;
            OnMachineMovementModeChanged(true);
        }
        return;
    }

    if (!bHasReportedMovementMode || bLastRangedMode)
    {
        bHasReportedMovementMode = true;
        bLastRangedMode = false;
        OnMachineMovementModeChanged(false);
    }
    if (Distance > AttackRange * 0.85f)
    {
        RequestMachineMove(Player->GetActorLocation(), 130.0f);
    }
    else if (HasClearLineToPlayer(Player))
    {
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
        bHasMoveGoal = false;
        TryMachineAttack();
    }
}

void AOWSupremeWarMachine::TryMachineAttack()
{
    if (!bCanAttack || bAttackPending || bDefeated) return;
    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(
        UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!IsValid(Player) || Player->IsDowned() || Player->IsKilled() ||
        !HasClearLineToPlayer(Player)) return;

    const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
    const bool bRanged = MachineType == EOWSupremeWarMachineType::SentryDrone ||
        MachineType == EOWSupremeWarMachineType::SiegeWalker ||
        MachineType == EOWSupremeWarMachineType::ArtilleryPlatform;
    if ((!bRanged && Distance > AttackRange * 1.1f) ||
        (bRanged && Distance > PreferredRange * 1.2f)) return;

    const FVector Direction = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
    SetActorRotation(FRotationMatrix::MakeFromX(Direction).Rotator());
    bCanAttack = false;
    bAttackPending = true;
    OnMachineAttackTelegraph();
    GetWorldTimerManager().SetTimer(AttackWindupTimer, this,
        &AOWSupremeWarMachine::ResolveMachineAttack, FMath::Max(0.2f, AttackWindup), false);
}

void AOWSupremeWarMachine::ResolveMachineAttack()
{
    bAttackPending = false;
    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(
        UGameplayStatics::GetPlayerCharacter(this, 0));
    bool bHit = false;
    if (IsValid(Player) && !Player->IsDowned() && !Player->IsKilled() &&
        HasClearLineToPlayer(Player))
    {
        const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
        const bool bRanged = MachineType == EOWSupremeWarMachineType::SentryDrone ||
            MachineType == EOWSupremeWarMachineType::SiegeWalker ||
            MachineType == EOWSupremeWarMachineType::ArtilleryPlatform;
        if ((bRanged && Distance <= PreferredRange * 1.2f) ||
            (!bRanged && Distance <= AttackRange * 1.1f))
        {
            UGameplayStatics::ApplyDamage(Player, AttackDamage, GetController(), this,
                UDamageType::StaticClass());
            bHit = true;
        }
    }
    OnMachineAttackResolved(bHit);
    GetWorldTimerManager().SetTimer(AttackTimer, this,
        &AOWSupremeWarMachine::ResetMachineAttack, FMath::Max(0.1f, AttackCooldown), false);
}

void AOWSupremeWarMachine::ResetMachineAttack()
{
    bCanAttack = true;
}
