#include "OWSupremeInfantry.h"

#include "AIController.h"
#include "Engine/World.h"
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
    // Give each archetype a distinct combat rhythm before its first engagement.
    if (CombatRole == EOWSupremeCombatRole::Flanker)
    {
        GetCharacterMovement()->MaxWalkSpeed = 430.0f;
        AttackRange = FMath::Max(AttackRange, 220.0f);
        AttackWindup = FMath::Min(AttackWindup, 0.4f);
        AttackCooldown = FMath::Min(AttackCooldown, 1.35f);
    }
    else if (CombatRole == EOWSupremeCombatRole::Bulwark)
    {
        GetCharacterMovement()->MaxWalkSpeed = 205.0f;
        MaxHealth = FMath::Max(MaxHealth, 190.0f);
        AttackDamage = FMath::Max(AttackDamage, 24.0f);
        AttackRange = FMath::Max(AttackRange, 205.0f);
        AttackWindup = FMath::Max(AttackWindup, 1.0f);
        AttackCooldown = FMath::Max(AttackCooldown, 2.2f);
    }
    else if (CombatRole == EOWSupremeCombatRole::RangedSuppressor)
    {
        GetCharacterMovement()->MaxWalkSpeed = 280.0f;
    }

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
    if (AAIController* AI = Cast<AAIController>(GetController())) StopCombatMovement(AI);
    GetCharacterMovement()->DisableMovement();
    GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    OnNukeThermalBladeExecuted();
    SetLifeSpan(3.0f);
}


void AOWSupremeInfantry::RequestCombatMoveToActor(AAIController* AI, AActor* Target, float AcceptanceRadius)
{
    if (!IsValid(AI) || !IsValid(Target)) return;
    const FVector Goal = Target->GetActorLocation();
    const bool bNeedsRepath = !bHasMoveRequest || LastMoveActor.Get() != Target ||
        FVector::DistSquared(LastMoveLocation, Goal) > FMath::Square(MovementGoalRefreshDistance);
    if (!bNeedsRepath) return;
    AI->MoveToActor(Target, AcceptanceRadius);
    LastMoveActor = Target;
    LastMoveLocation = Goal;
    bHasMoveRequest = true;
}

void AOWSupremeInfantry::RequestCombatMoveToLocation(AAIController* AI, const FVector& Goal, float AcceptanceRadius)
{
    if (!IsValid(AI)) return;
    const bool bNeedsRepath = !bHasMoveRequest || LastMoveActor.IsValid() ||
        FVector::DistSquared(LastMoveLocation, Goal) > FMath::Square(MovementGoalRefreshDistance);
    if (!bNeedsRepath) return;
    AI->MoveToLocation(Goal, AcceptanceRadius);
    LastMoveActor.Reset();
    LastMoveLocation = Goal;
    bHasMoveRequest = true;
}

void AOWSupremeInfantry::StopCombatMovement(AAIController* AI)
{
    if (IsValid(AI)) AI->StopMovement();
    LastMoveActor.Reset();
    bHasMoveRequest = false;
}

bool AOWSupremeInfantry::HasClearAttackLineToPlayer(const AActor* Player) const
{
    if (!IsValid(Player) || !GetWorld()) return false;
    const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 70.0f);
    const FVector End = Player->GetActorLocation() + FVector(0.0f, 0.0f, 60.0f);
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(SupremeAttackLineOfSight), true, this);
    Params.AddIgnoredActor(this);
    return GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params)
        && Hit.GetActor() == Player;
}

void AOWSupremeInfantry::UpdateCombatBehavior()
{
    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(
        UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!IsValid(Player) || !GetController() || bAttackPending || bExecutionPending)
    {
        return;
    }

    if (Player->IsDowned() || Player->IsKilled())
    {
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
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
    if (AAIController* AI = Cast<AAIController>(GetController()))
    {
        if (CombatRole == EOWSupremeCombatRole::Flanker)
        {
            if (Distance <= AttackRange && HasClearAttackLineToPlayer(Player))
            {
                StopCombatMovement(AI);
                TryAttackPlayer();
            }
            else
            {
                FVector Radial = (GetActorLocation() - Player->GetActorLocation()).GetSafeNormal2D();
                if (Radial.IsNearlyZero()) Radial = -Player->GetActorForwardVector().GetSafeNormal2D();
                const float OrbitSign = (GetUniqueID() % 2 == 0) ? 1.0f : -1.0f;
                Radial = Radial.RotateAngleAxis(OrbitSign * 68.0f, FVector::UpVector);
                const FVector FlankPoint = Player->GetActorLocation() + Radial * FlankOrbitDistance;
                RequestCombatMoveToLocation(AI, FlankPoint, 65.0f);
            }
            return;
        }

        if (bRanged)
        {
            const bool bHasClearLine = HasClearAttackLineToPlayer(Player);
            const FVector AwayFromPlayer = (GetActorLocation() - Player->GetActorLocation()).GetSafeNormal2D();
            const FVector Side = FVector::CrossProduct(FVector::UpVector, AwayFromPlayer).GetSafeNormal();
            const float SideSign = (GetUniqueID() % 2 == 0) ? 1.0f : -1.0f;
            if (!bHasClearLine && Distance <= PreferredCombatRange * 1.25f)
            {
                const FVector Reposition = Player->GetActorLocation()
                    + AwayFromPlayer * PreferredCombatRange
                    + Side * (RangedLateralRepositionDistance * SideSign);
                RequestCombatMoveToLocation(AI, Reposition, 100.0f);
            }
            else if (Distance > PreferredCombatRange + 140.0f)
            {
                RequestCombatMoveToActor(AI, Player, PreferredCombatRange * 0.9f);
            }
            else if (Distance < PreferredCombatRange - 180.0f)
            {
                const FVector Standoff = Player->GetActorLocation() + AwayFromPlayer * PreferredCombatRange;
                RequestCombatMoveToLocation(AI, Standoff, 110.0f);
            }
            else if (bHasClearLine)
            {
                StopCombatMovement(AI);
                TryAttackPlayer();
            }
            return;
        }

        if (Distance > AttackRange * 0.85f)
            RequestCombatMoveToActor(AI, Player, AttackRange * 0.75f);
        else if (Distance <= AttackRange && HasClearAttackLineToPlayer(Player))
        {
            StopCombatMovement(AI);
            TryAttackPlayer();
        }
        else
            RequestCombatMoveToActor(AI, Player, AttackRange * 0.7f);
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

    if (Player->IsDowned() || Player->IsKilled())
    {
        return;
    }

    const FVector ToPlayer = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal();
    const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
    const bool bRanged = CombatRole == EOWSupremeCombatRole::RangedSuppressor;
    if ((!bRanged && Distance > AttackRange) ||
        (bRanged && Distance > PreferredCombatRange * 1.25f))
    {
        return;
    }

    // Face the target before the telegraph so the windup communicates the attack direction.
    const FRotator DesiredRotation = FRotationMatrix::MakeFromX(
        FVector(ToPlayer.X, ToPlayer.Y, 0.0f)).Rotator();
    SetActorRotation(DesiredRotation);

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

    if (IsValid(Player) && !Player->IsDowned() && !Player->IsKilled() && GetWorld())
    {
        const FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
        const float Distance = ToPlayer.Size();
        const FVector Direction = ToPlayer.GetSafeNormal();
        const FVector FlatDirection = FVector(Direction.X, Direction.Y, 0.0f).GetSafeNormal();
        const FVector FlatForward = FVector(GetActorForwardVector().X,
            GetActorForwardVector().Y, 0.0f).GetSafeNormal();
        const float FacingDot = FVector::DotProduct(FlatForward, FlatDirection);

        const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 70.0f);
        const FVector End = Player->GetActorLocation() + FVector(0.0f, 0.0f, 60.0f);
        FHitResult Hit;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(SupremeAttackLineOfSight), true, this);
        Params.AddIgnoredActor(this);
        const bool bHasClearLine = GetWorld()->LineTraceSingleByChannel(
            Hit, Start, End, ECC_Visibility, Params) && Hit.GetActor() == Player;

        if (CombatRole != EOWSupremeCombatRole::RangedSuppressor)
        {
            // Melee must still be in range, facing Mike, and unobstructed when the
            // telegraphed strike resolves. Moving or dodging can beat the attack.
            if (Distance <= AttackRange && FacingDot >= 0.35f && bHasClearLine)
            {
                UGameplayStatics::ApplyDamage(Player, AttackDamage, GetController(), this,
                    UDamageType::StaticClass());
                bHitPlayer = true;
            }
        }
        else if (Distance <= PreferredCombatRange * 1.25f && bHasClearLine)
        {
            UGameplayStatics::ApplyDamage(Player, AttackDamage, GetController(), this,
                UDamageType::StaticClass());
            bHitPlayer = true;
        }
    }

    OnAttackResolved(bHitPlayer);
    GetWorldTimerManager().SetTimer(AttackTimer, this,
        &AOWSupremeInfantry::ResetAttack, FMath::Max(0.1f, AttackCooldown), false);
}

void AOWSupremeInfantry::ResetAttack()
{
    bCanAttack = true;
}

float AOWSupremeInfantry::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    if (bExecutionPending || CurrentHealth <= 0.0f) return 0.0f;
    const float AppliedDamage = Super::TakeDamage(
        DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    CurrentHealth = FMath::Clamp(CurrentHealth - AppliedDamage, 0.0f, MaxHealth);
    if (AppliedDamage > 0.0f) OnEnemyDamaged(AppliedDamage);
    if (CurrentHealth <= 0.0f)
    {
        GetWorldTimerManager().ClearTimer(BehaviorTimer);
        GetWorldTimerManager().ClearTimer(AttackTimer);
        GetWorldTimerManager().ClearTimer(AttackWindupTimer);
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
        GetCharacterMovement()->DisableMovement();
        GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        OnEnemyDefeated();
        SetLifeSpan(3.0f);
    }
    return AppliedDamage;
}