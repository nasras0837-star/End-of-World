#include "OWSupremeInfantry.h"

#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "OWPlayerCharacter.h"
#include "OWCoverPoint.h"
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
    else if (CombatRole == EOWSupremeCombatRole::ShockTrooper)
    {
        GetCharacterMovement()->MaxWalkSpeed = ShockChargeSpeed;
        AttackRange = FMath::Max(AttackRange, 250.0f);
        AttackDamage = FMath::Max(AttackDamage, 28.0f);
        AttackWindup = FMath::Max(AttackWindup, 0.85f);
        AttackCooldown = FMath::Max(AttackCooldown, 2.0f);
    }
    else if (CombatRole == EOWSupremeCombatRole::Sentinel)
    {
        GetCharacterMovement()->MaxWalkSpeed = 220.0f;
        PreferredCombatRange = FMath::Max(PreferredCombatRange, 1150.0f);
        AttackDamage = FMath::Max(AttackDamage, 18.0f);
        AttackCooldown = FMath::Max(AttackCooldown, 2.0f);
    }
    else if (CombatRole == EOWSupremeCombatRole::Warden)
    {
        GetCharacterMovement()->MaxWalkSpeed = 185.0f;
        MaxHealth = FMath::Max(MaxHealth, 260.0f);
        AttackDamage = FMath::Max(AttackDamage, 26.0f);
        AttackRange = FMath::Max(AttackRange, 220.0f);
        AttackWindup = FMath::Max(AttackWindup, 1.15f);
        AttackCooldown = FMath::Max(AttackCooldown, 2.4f);
    }

    CurrentHealth = MaxHealth;
    GetWorldTimerManager().SetTimer(
        BehaviorTimer, this, &AOWSupremeInfantry::UpdateCombatBehavior, 0.3f, true);
}

void AOWSupremeInfantry::ReleaseEnemyCover()
{
    if (IsValid(CurrentCoverPoint)) CurrentCoverPoint->ReleaseCover(this);
    CurrentCoverPoint = nullptr;
}

void AOWSupremeInfantry::ExecuteNukeThermalBlade()
{
    if (bExecutionPending || CurrentHealth <= 0.0f) return;
    ReleaseEnemyCover();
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


FVector AOWSupremeInfantry::GetAttackTraceStart(const AActor* Player) const
{
    if (IsValid(CurrentCoverPoint) && IsValid(Player))
    {
        const FVector SafeLocation = CurrentCoverPoint->GetActorLocation() + CurrentCoverPoint->PlayerOffset;
        const FVector ToThreat = (Player->GetActorLocation() - CurrentCoverPoint->GetActorLocation()).GetSafeNormal2D();
        const float PeekSide = FVector::DotProduct(ToThreat, CurrentCoverPoint->GetCoverRightVector()) >= 0.0f ? 1.0f : -1.0f;
        return SafeLocation + CurrentCoverPoint->GetCoverRightVector()
            * (CurrentCoverPoint->CoverHalfWidth * 0.82f * PeekSide) + FVector(0.0f, 0.0f, 70.0f);
    }
    return GetActorLocation() + FVector(0.0f, 0.0f, 70.0f);
}

AOWCoverPoint* AOWSupremeInfantry::FindBestEnemyCoverPoint(const AActor* Threat) const
{
    if (!IsValid(Threat) || !GetWorld()) return nullptr;
    TArray<AActor*> CoverActors;
    UGameplayStatics::GetAllActorsOfClass(this, AOWCoverPoint::StaticClass(), CoverActors);
    AOWCoverPoint* Best = nullptr;
    float BestScore = TNumericLimits<float>::Max();
    for (AActor* Actor : CoverActors)
    {
        AOWCoverPoint* Candidate = Cast<AOWCoverPoint>(Actor);
        if (!IsValid(Candidate) || Candidate->IsCoverCompromised() ||
            !Candidate->CanBeClaimedBy(const_cast<AOWSupremeInfantry*>(this))) continue;
        const FVector SafeLocation = Candidate->GetActorLocation() + Candidate->PlayerOffset;
        const float TravelDistance = FVector::Dist2D(GetActorLocation(), SafeLocation);
        const float ThreatDistance = FVector::Dist2D(Threat->GetActorLocation(), SafeLocation);
        if (TravelDistance > 1700.0f || ThreatDistance < 520.0f) continue;
        const FVector ToThreat = (Threat->GetActorLocation() - Candidate->GetActorLocation()).GetSafeNormal2D();
        if (FVector::DotProduct(Candidate->GetCoverFacingVector().GetSafeNormal2D(), ToThreat) < 0.25f) continue;
        FHitResult Hit;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(SupremeCoverSearch), true, this);
        Params.AddIgnoredActor(this);
        Params.AddIgnoredActor(Threat);
        const FVector ThreatEye = Threat->GetActorLocation() + FVector(0.0f, 0.0f, 65.0f);
        const FVector ProtectedPoint = SafeLocation + FVector(0.0f, 0.0f, 65.0f);
        if (!GetWorld()->LineTraceSingleByChannel(Hit, ThreatEye, ProtectedPoint, ECC_Visibility, Params)) continue;
        const float Score = TravelDistance + FMath::Abs(ThreatDistance - PreferredCombatRange) * 0.35f
            - (Candidate->bHighCover ? 80.0f : 0.0f);
        if (Score < BestScore) { BestScore = Score; Best = Candidate; }
    }
    return Best;
}

bool AOWSupremeInfantry::HasClearAttackLineToPlayer(const AActor* Player) const
{
    if (!IsValid(Player) || !GetWorld()) return false;
    const FVector Start = GetAttackTraceStart(Player);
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
        if (AAIController* AI = Cast<AAIController>(GetController())) StopCombatMovement(AI);
        ReleaseEnemyCover();
        return;
    }

    const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
    if (Distance > ChaseRange)
    {
        if (AAIController* AI = Cast<AAIController>(GetController())) StopCombatMovement(AI);
        ReleaseEnemyCover();
        return;
    }

    const bool bRanged = CombatRole == EOWSupremeCombatRole::RangedSuppressor || CombatRole == EOWSupremeCombatRole::Sentinel;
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
                const float OrbitSign = (GetUniqueID() % 2 == 0) ? 1.0f : -1.0f;
                FVector Radial = -Player->GetActorForwardVector().GetSafeNormal2D();
                if (Radial.IsNearlyZero()) Radial = FVector::BackwardVector;
                Radial = Radial.RotateAngleAxis(OrbitSign * 68.0f, FVector::UpVector);
                const FVector FlankPoint = Player->GetActorLocation() + Radial * FlankOrbitDistance;
                RequestCombatMoveToLocation(AI, FlankPoint, 65.0f);
            }
            return;
        }

        if (bRanged)
        {
            if (IsValid(CurrentCoverPoint))
            {
                const FVector SafeLocation = CurrentCoverPoint->GetActorLocation() + CurrentCoverPoint->PlayerOffset;
                FHitResult SafetyHit;
                FCollisionQueryParams SafetyParams(SCENE_QUERY_STAT(SupremeCoverSafety), true, this);
                SafetyParams.AddIgnoredActor(this);
                SafetyParams.AddIgnoredActor(Player);
                const bool bStillProtected = !CurrentCoverPoint->IsCoverCompromised()
                    && Distance >= 520.0f
                    && GetWorld()->LineTraceSingleByChannel(SafetyHit,
                        Player->GetActorLocation() + FVector(0.0f, 0.0f, 65.0f),
                        SafeLocation + FVector(0.0f, 0.0f, 65.0f), ECC_Visibility, SafetyParams);
                if (!bStillProtected) ReleaseEnemyCover();
            }
            if (!IsValid(CurrentCoverPoint))
            {
                if (AOWCoverPoint* Candidate = FindBestEnemyCoverPoint(Player))
                {
                    if (Candidate->TryClaimCover(this)) CurrentCoverPoint = Candidate;
                }
            }
            if (IsValid(CurrentCoverPoint))
            {
                const FVector CoverLocation = CurrentCoverPoint->GetActorLocation() + CurrentCoverPoint->PlayerOffset;
                if (FVector::Dist2D(GetActorLocation(), CoverLocation) > 135.0f)
                {
                    RequestCombatMoveToLocation(AI, CoverLocation, 90.0f);
                    return;
                }
                StopCombatMovement(AI);
                if (HasClearAttackLineToPlayer(Player)) TryAttackPlayer();
                return;
            }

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

    if (Player->IsDowned() || Player->IsKilled() || !HasClearAttackLineToPlayer(Player))
    {
        return;
    }

    const FVector ToPlayer = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal();
    const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
    const bool bRanged = CombatRole == EOWSupremeCombatRole::RangedSuppressor || CombatRole == EOWSupremeCombatRole::Sentinel;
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

        const FVector Start = GetAttackTraceStart(Player);
        const FVector End = Player->GetActorLocation() + FVector(0.0f, 0.0f, 60.0f);
        FHitResult Hit;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(SupremeAttackLineOfSight), true, this);
        Params.AddIgnoredActor(this);
        const bool bHasClearLine = GetWorld()->LineTraceSingleByChannel(
            Hit, Start, End, ECC_Visibility, Params) && Hit.GetActor() == Player;

        if (CombatRole != EOWSupremeCombatRole::RangedSuppressor && CombatRole != EOWSupremeCombatRole::Sentinel)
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
        if (AAIController* AI = Cast<AAIController>(GetController())) StopCombatMovement(AI);
        ReleaseEnemyCover();
        GetCharacterMovement()->DisableMovement();
        GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        OnEnemyDefeated();
        SetLifeSpan(3.0f);
    }
    return AppliedDamage;
}