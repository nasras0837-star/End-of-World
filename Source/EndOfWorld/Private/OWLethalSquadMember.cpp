#include "OWLethalSquadMember.h"
#include "OWSupremeInfantry.h"
#include "OWPlayerCharacter.h"
#include "OWCoverPoint.h"

#include "AIController.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AOWLethalSquadMember::AOWLethalSquadMember()
{
    PrimaryActorTick.bCanEverTick = false;
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    GetCharacterMovement()->MaxWalkSpeed = 470.0f;
}

void AOWLethalSquadMember::BeginPlay()
{
    Super::BeginPlay();
    SetRole(SquadRole);
    GetWorldTimerManager().SetTimer(
        BehaviorTimer, this, &AOWLethalSquadMember::UpdateSquadBehavior, 0.35f, true);
}

void AOWLethalSquadMember::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    GetWorldTimerManager().ClearTimer(ReviveTimer);
    ReleaseCurrentCover();
    if (AOWPlayerCharacter* Mike = Cast<AOWPlayerCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0))) Mike->ReleaseReviver(this);
    Super::EndPlay(EndPlayReason);
}

void AOWLethalSquadMember::SetAwaitingAssembly(bool bAwaiting)
{
    bAwaitingAssembly = bAwaiting;
    if (bAwaitingAssembly)
    {
        SquadCommand = EOWSquadCommand::HoldPosition;
        CurrentTarget = nullptr;
        GetWorldTimerManager().ClearTimer(FireTimer);
    }
    else
    {
        SquadCommand = EOWSquadCommand::FollowPlayer;
        ExplicitTarget = nullptr;
        bHasMoveRequest = false;
    }
}

void AOWLethalSquadMember::SetRole(EOWLethalRole NewRole)
{
    SquadRole = NewRole;
    switch (SquadRole)
    {
    case EOWLethalRole::AndreBreacher:
        WeaponDamage = 22.0f; CombatRange = 900.0f; FireInterval = 1.0f; break;
    case EOWLethalRole::MarcelloHunter:
        WeaponDamage = 48.0f; CombatRange = 2600.0f; FireInterval = 1.5f; break;
    case EOWLethalRole::HankHeavySupport:
        WeaponDamage = 16.0f; CombatRange = 1900.0f; FireInterval = 0.22f; break;
    case EOWLethalRole::SofiaPrecision:
        WeaponDamage = 62.0f; CombatRange = 3000.0f; FireInterval = 1.8f; break;
    case EOWLethalRole::MarshallCommand:
        WeaponDamage = 20.0f; CombatRange = 1700.0f; FireInterval = 1.0f; break;
    case EOWLethalRole::NoraStrategist:
        WeaponDamage = 38.0f; CombatRange = 2300.0f; FireInterval = 0.9f; break;
    default: break;
    }
}

void AOWLethalSquadMember::SetTacticalOrder(EOWSquadTacticalOrder NewOrder, AActor* NewTarget, FVector WorldPosition)
{
    GetWorldTimerManager().ClearTimer(FireTimer);
    TacticalOrder = NewOrder;
    TacticalTarget = NewTarget;
    bTacticalInteractionReported = false;
    TacticalWorldPosition = WorldPosition;
    bHasTacticalWorldPosition = (NewOrder == EOWSquadTacticalOrder::Defend);
    if ((NewOrder == EOWSquadTacticalOrder::PrecisionMark || NewOrder == EOWSquadTacticalOrder::Suppress) && IsValidCombatTarget(NewTarget))
    {
        CurrentTarget = NewTarget;
    }
    if (NewOrder == EOWSquadTacticalOrder::None) ClearTacticalOrder();
}

void AOWLethalSquadMember::ClearTacticalOrder()
{
    GetWorldTimerManager().ClearTimer(FireTimer);
    TacticalOrder = EOWSquadTacticalOrder::None;
    TacticalTarget = nullptr;
    bHasTacticalWorldPosition = false;
    bTacticalInteractionReported = false;
}

void AOWLethalSquadMember::SetSquadCommand(EOWSquadCommand NewCommand, AActor* NewTarget)
{
    SquadCommand = NewCommand;
    ExplicitTarget = NewTarget;
    if (NewCommand != EOWSquadCommand::EngageTarget) CurrentTarget = nullptr;
    OnSquadCommandChanged(NewCommand);
}

FVector AOWLethalSquadMember::GetFollowOffset() const
{
    const float Side = (static_cast<int32>(SquadRole) % 2 == 0) ? -1.0f : 1.0f;
    const float Back = 180.0f + 55.0f * static_cast<float>(static_cast<int32>(SquadRole) / 2);
    return FVector(-Back, Side * FollowDistance, 0.0f);
}

float AOWLethalSquadMember::GetPreferredEngagementRadius() const
{
    switch (SquadRole)
    {
    case EOWLethalRole::AndreBreacher: return 260.0f;
    case EOWLethalRole::MarcelloHunter: return 1050.0f;
    case EOWLethalRole::HankHeavySupport: return 760.0f;
    case EOWLethalRole::SofiaPrecision: return 1250.0f;
    case EOWLethalRole::MarshallCommand: return 820.0f;
    case EOWLethalRole::NoraStrategist: return 680.0f;
    default: return 700.0f;
    }
}

FVector AOWLethalSquadMember::GetCombatPosition(const AActor* Target, const AActor* Player) const
{
    if (!IsValid(Target)) return GetActorLocation();

    FVector AwayFromTarget = IsValid(Player)
        ? (Player->GetActorLocation() - Target->GetActorLocation()).GetSafeNormal2D()
        : (GetActorLocation() - Target->GetActorLocation()).GetSafeNormal2D();
    if (AwayFromTarget.IsNearlyZero()) AwayFromTarget = -Target->GetActorForwardVector().GetSafeNormal2D();

    // Stable role-based arcs keep teammates from stacking on one firing point.
    const float RoleAngle = static_cast<float>(static_cast<int32>(SquadRole)) * 52.0f;
    const FVector SlotDirection = AwayFromTarget.RotateAngleAxis(RoleAngle, FVector::UpVector);
    const float DesiredRadius = FMath::Min(GetPreferredEngagementRadius(), CombatRange * 0.78f);
    return Target->GetActorLocation() + SlotDirection * DesiredRadius;
}

void AOWLethalSquadMember::RequestMoveToActor(AAIController* AI, AActor* Target, float AcceptanceRadius)
{
    if (!IsValid(AI) || !IsValid(Target)) return;
    const FVector Goal = Target->GetActorLocation();
    const bool bNeedsRepath = !bHasMoveRequest || LastMoveActor != Target ||
        FVector::DistSquared(LastMoveLocation, Goal) > FMath::Square(180.0f);
    if (bNeedsRepath)
    {
        AI->MoveToActor(Target, AcceptanceRadius);
        LastMoveActor = Target;
        LastMoveLocation = Goal;
        bHasMoveRequest = true;
    }
}

void AOWLethalSquadMember::RequestMoveToLocation(AAIController* AI, const FVector& Goal, float AcceptanceRadius)
{
    if (!IsValid(AI)) return;
    const bool bNeedsRepath = !bHasMoveRequest || LastMoveActor != nullptr ||
        FVector::DistSquared(LastMoveLocation, Goal) > FMath::Square(140.0f);
    if (bNeedsRepath)
    {
        AI->MoveToLocation(Goal, AcceptanceRadius);
        LastMoveActor = nullptr;
        LastMoveLocation = Goal;
        bHasMoveRequest = true;
    }
}

bool AOWLethalSquadMember::IsValidCombatTarget(const AActor* Target) const
{
    const AOWSupremeInfantry* Infantry = Cast<AOWSupremeInfantry>(Target);
    return IsValid(Infantry) && !Infantry->IsActorBeingDestroyed() && Infantry->GetHealthFraction() > 0.0f;
}

bool AOWLethalSquadMember::HasLineOfSightTo(const AActor* Target, const FVector& ObserverLocation) const
{
    if (!IsValid(Target) || !GetWorld()) return false;
    const FVector Start = ObserverLocation + FVector(0.0f, 0.0f, 65.0f);
    const FVector End = Target->GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(LETHALCoverVisibility), true, this);
    Params.AddIgnoredActor(this);
    return !GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params)
        || Hit.GetActor() == Target;
}

bool AOWLethalSquadMember::IsForwardCoverRole() const
{
    return SquadRole == EOWLethalRole::AndreBreacher || SquadRole == EOWLethalRole::NoraStrategist;
}

int32 AOWLethalSquadMember::CountNearbySquadMembersHoldingCover(const AActor* Threat) const
{
    if (!GetWorld() || !IsValid(Threat)) return 0;
    TArray<AActor*> SquadActors;
    UGameplayStatics::GetAllActorsOfClass(this, AOWLethalSquadMember::StaticClass(), SquadActors);
    int32 SupportCount = 0;
    for (AActor* Actor : SquadActors)
    {
        const AOWLethalSquadMember* Teammate = Cast<AOWLethalSquadMember>(Actor);
        if (!IsValid(Teammate) || Teammate == this || !IsValid(Teammate->CurrentCoverPoint)) continue;
        const FVector TeammateCoverLocation = Teammate->CurrentCoverPoint->GetActorLocation()
            + Teammate->CurrentCoverPoint->PlayerOffset;
        if (FVector::Dist2D(Teammate->GetActorLocation(), TeammateCoverLocation) > 180.0f) continue;
        if (FVector::Dist2D(TeammateCoverLocation, Threat->GetActorLocation()) > CoverSupportRadius) continue;
        ++SupportCount;
    }
    return SupportCount;
}

AOWCoverPoint* AOWLethalSquadMember::FindBestCoverPoint(const AActor* Threat, FVector& OutSafeLocation, const AOWCoverPoint* AvoidCover) const
{
    if (!IsValid(Threat) || !GetWorld()) return nullptr;

    TArray<AActor*> CoverActors;
    UGameplayStatics::GetAllActorsOfClass(this, AOWCoverPoint::StaticClass(), CoverActors);
    AOWCoverPoint* BestCover = nullptr;
    float BestScore = TNumericLimits<float>::Max();
    const bool bHasCoverSupport = CountNearbySquadMembersHoldingCover(Threat) > 0;
    const bool bAdvanceRole = IsForwardCoverRole();

    for (AActor* Actor : CoverActors)
    {
        AOWCoverPoint* Candidate = Cast<AOWCoverPoint>(Actor);
        if (!IsValid(Candidate) || Candidate == AvoidCover || Candidate->IsCoverCompromised() ||
            !Candidate->CanBeClaimedBy(const_cast<AOWLethalSquadMember*>(this))) continue;

        const FVector SafeLocation = Candidate->GetActorLocation() + Candidate->PlayerOffset;
        const float Distance = FVector::Dist2D(GetActorLocation(), SafeLocation);
        if (Distance > 1700.0f) continue;

        const FVector ToThreat = (Threat->GetActorLocation() - Candidate->GetActorLocation()).GetSafeNormal2D();
        const float Facing = FVector::DotProduct(Candidate->GetCoverFacingVector().GetSafeNormal2D(), ToThreat);
        if (Facing < 0.25f) continue;

        FHitResult CoverHit;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(LETHALCoverCandidate), true, this);
        Params.AddIgnoredActor(this);
        Params.AddIgnoredActor(Threat);
        const FVector ThreatEye = Threat->GetActorLocation() + FVector(0.0f, 0.0f, 65.0f);
        const FVector ProtectedPoint = SafeLocation + FVector(0.0f, 0.0f, 65.0f);
        const bool bBlocked = GetWorld()->LineTraceSingleByChannel(
            CoverHit, ThreatEye, ProtectedPoint, ECC_Visibility, Params);
        if (!bBlocked) continue;

        float Score = Distance + (1.0f - Facing) * 420.0f;
        const AActor* Player = UGameplayStatics::GetPlayerCharacter(this, 0);
        if (IsValid(Player))
        {
            const float MikeSeparation = FVector::Dist2D(Player->GetActorLocation(), SafeLocation);
            if (MikeSeparation < MinimumMikeSeparationAtCover)
                Score += (MinimumMikeSeparationAtCover - MikeSeparation) * 2.2f;
        }
        const float ThreatSeparation = FVector::Dist2D(Threat->GetActorLocation(), SafeLocation);
        if (ThreatSeparation < CoverPressureDistance)
            Score += (CoverPressureDistance - ThreatSeparation) * 3.0f;

        // Andre/Nora advance toward a new covered lane only when another
        // teammate is already settled in a nearby cover position.
        if (bAdvanceRole && bHasCoverSupport)
            Score -= FMath::Min(ThreatSeparation, 1400.0f) * ForwardAdvanceBias;
        else if (bAdvanceRole && !bHasCoverSupport && ThreatSeparation < 1050.0f)
            Score += (1050.0f - ThreatSeparation) * 0.85f;
        else if (!bAdvanceRole && ThreatSeparation < 1050.0f)
            Score += (1050.0f - ThreatSeparation) * 0.45f;

        if (Candidate->bHighCover) Score -= 90.0f;
        if (Candidate == CurrentCoverPoint) Score -= 180.0f;
        if (Score < BestScore)
        {
            BestScore = Score;
            BestCover = Candidate;
            OutSafeLocation = SafeLocation;
        }
    }
    return BestCover;
}

bool AOWLethalSquadMember::IsCurrentCoverSafeAgainst(const AActor* Threat) const
{
    if (!IsValid(CurrentCoverPoint) || !IsValid(Threat) || CurrentCoverPoint->IsCoverCompromised()) return false;
    const FVector SafeLocation = CurrentCoverPoint->GetActorLocation() + CurrentCoverPoint->PlayerOffset;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(LETHALCurrentCoverSafety), true, this);
    Params.AddIgnoredActor(this);
    Params.AddIgnoredActor(Threat);
    const FVector ThreatEye = Threat->GetActorLocation() + FVector(0.0f, 0.0f, 65.0f);
    const FVector ProtectedPoint = SafeLocation + FVector(0.0f, 0.0f, 65.0f);
    return GetWorld() && GetWorld()->LineTraceSingleByChannel(Hit, ThreatEye, ProtectedPoint, ECC_Visibility, Params);
}

void AOWLethalSquadMember::ReleaseCurrentCover()
{
    if (IsValid(CurrentCoverPoint))
    {
        CurrentCoverPoint->ReleaseCover(this);
        OnSquadCoverStateChanged(CurrentCoverPoint, false);
    }
    CurrentCoverPoint = nullptr;
    bCoverStateReported = false;
}

void AOWLethalSquadMember::StopSquadMovement(AAIController* AI)
{
    if (IsValid(AI)) AI->StopMovement();
    LastMoveActor = nullptr;
    bHasMoveRequest = false;
}

void AOWLethalSquadMember::UpdateSquadBehavior()
{
    if (bAwaitingAssembly) return;
    ACharacter* Player = UGameplayStatics::GetPlayerCharacter(this, 0);
    AAIController* AI = Cast<AAIController>(GetController());
    if (!IsValid(Player) || !AI) return;
    if (AOWPlayerCharacter* Mike = Cast<AOWPlayerCharacter>(Player); IsValid(Mike) && Mike->IsDowned())
    {
        ReleaseCurrentCover();
        AssistDownedMike(Mike);
        return;
    }
    GetWorldTimerManager().ClearTimer(ReviveTimer);

    if (TacticalOrder == EOWSquadTacticalOrder::Rescue && IsValid(TacticalTarget))
    {
        ReleaseCurrentCover();
        if (FVector::Dist(GetActorLocation(), TacticalTarget->GetActorLocation()) > 180.0f)
            RequestMoveToActor(AI, TacticalTarget, 130.0f);
        else
        {
            StopSquadMovement(AI);
            if (!bTacticalInteractionReported)
            {
                bTacticalInteractionReported = true;
                OnSquadTacticalInteractionReached(TacticalOrder, TacticalTarget);
            }
        }
        return;
    }

    if (TacticalOrder == EOWSquadTacticalOrder::Defend && bHasTacticalWorldPosition)
    {
        const float DistanceToPost = FVector::Dist(GetActorLocation(), TacticalWorldPosition);
        if (DistanceToPost > 110.0f) RequestMoveToLocation(AI, TacticalWorldPosition, 75.0f);
        else StopSquadMovement(AI);
        if (!IsValidCombatTarget(CurrentTarget)) FindCombatTarget();
        if (IsValidCombatTarget(CurrentTarget) && FVector::Dist(GetActorLocation(), CurrentTarget->GetActorLocation()) <= CombatRange)
        {
            if (!GetWorldTimerManager().IsTimerActive(FireTimer))
                GetWorldTimerManager().SetTimer(FireTimer, this, &AOWLethalSquadMember::FireAtTarget, FireInterval, true, 0.0f);
        }
        else GetWorldTimerManager().ClearTimer(FireTimer);
        return;
    }

    if (TacticalOrder == EOWSquadTacticalOrder::Flank && IsValidCombatTarget(TacticalTarget))
    {
        CurrentTarget = TacticalTarget;
        const FVector ToTarget = (TacticalTarget->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
        const FVector Side = FVector::CrossProduct(FVector::UpVector, ToTarget).GetSafeNormal();
        const float SideSign = (GetUniqueID() % 2 == 0) ? 1.0f : -1.0f;
        const FVector FlankPoint = TacticalTarget->GetActorLocation() + Side * 420.0f * SideSign;
        if (FVector::Dist(GetActorLocation(), FlankPoint) > 120.0f) RequestMoveToLocation(AI, FlankPoint, 90.0f);
        else StopSquadMovement(AI);
        if (FVector::Dist(GetActorLocation(), TacticalTarget->GetActorLocation()) <= CombatRange && !GetWorldTimerManager().IsTimerActive(FireTimer))
            GetWorldTimerManager().SetTimer(FireTimer, this, &AOWLethalSquadMember::FireAtTarget, FireInterval, true, 0.0f);
        return;
    }

    if (TacticalOrder == EOWSquadTacticalOrder::Breach && IsValidCombatTarget(TacticalTarget))
    {
        CurrentTarget = TacticalTarget;
        if (FVector::Dist(GetActorLocation(), TacticalTarget->GetActorLocation()) > 260.0f)
            RequestMoveToActor(AI, TacticalTarget, 190.0f);
        else
        {
            StopSquadMovement(AI);
            if (!GetWorldTimerManager().IsTimerActive(FireTimer))
                GetWorldTimerManager().SetTimer(FireTimer, this, &AOWLethalSquadMember::FireAtTarget, FireInterval, true, 0.0f);
        }
        return;
    }

    if (TacticalOrder == EOWSquadTacticalOrder::PrecisionMark && IsValidCombatTarget(TacticalTarget))
        CurrentTarget = TacticalTarget;

    if (SquadCommand == EOWSquadCommand::HoldPosition)
    {
        GetWorldTimerManager().ClearTimer(FireTimer);
        StopSquadMovement(AI);
        return;
    }

    if (SquadCommand == EOWSquadCommand::EngageTarget)
    {
        if (!IsValidCombatTarget(ExplicitTarget))
        {
            SquadCommand = EOWSquadCommand::FollowPlayer;
            ExplicitTarget = nullptr;
            CurrentTarget = nullptr;
        }
        else
        {
            CurrentTarget = ExplicitTarget;
        }
    }
    if (IsValid(CurrentTarget) && !IsValidCombatTarget(CurrentTarget))
    {
        CurrentTarget = nullptr;
        GetWorldTimerManager().ClearTimer(FireTimer);
    }
    if (SquadCommand != EOWSquadCommand::EngageTarget && !IsValid(CurrentTarget))
    {
        FindCombatTarget();
    }

    if (IsValid(CurrentTarget))
    {
        const float Distance = FVector::Dist(GetActorLocation(), CurrentTarget->GetActorLocation());
        FVector CoverLocation = FVector::ZeroVector;
        const float ThreatDistance = FVector::Dist2D(GetActorLocation(), CurrentTarget->GetActorLocation());
        const bool bUnderClosePressure = ThreatDistance < CoverPressureDistance;
        const bool bCurrentCoverSafe = IsCurrentCoverSafeAgainst(CurrentTarget);
        AOWCoverPoint* AbandonedCover = nullptr;
        if (IsValid(CurrentCoverPoint) && (!bCurrentCoverSafe || bUnderClosePressure))
        {
            AbandonedCover = CurrentCoverPoint;
            ReleaseCurrentCover();
        }
        const bool bCurrentlyProtected = IsValid(CurrentCoverPoint) && bCurrentCoverSafe;
        if (!bCurrentlyProtected && (HasLineOfSightTo(CurrentTarget, GetActorLocation()) || bUnderClosePressure))
        {
            FVector CandidateLocation = FVector::ZeroVector;
            AOWCoverPoint* CandidateCover = FindBestCoverPoint(CurrentTarget, CandidateLocation, AbandonedCover);
            if (IsValid(CandidateCover) && CandidateCover != CurrentCoverPoint && CandidateCover->TryClaimCover(this))
            {
                ReleaseCurrentCover();
                CurrentCoverPoint = CandidateCover;
                CoverLocation = CandidateLocation;
            }
        }
        if (IsValid(CurrentCoverPoint))
        {
            CoverLocation = CurrentCoverPoint->GetActorLocation() + CurrentCoverPoint->PlayerOffset;
            const float CoverDistance = FVector::Dist2D(GetActorLocation(), CoverLocation);
            if (CoverDistance > 145.0f)
            {
                GetWorldTimerManager().ClearTimer(FireTimer);
                RequestMoveToLocation(AI, CoverLocation, 85.0f);
                return;
            }

            StopSquadMovement(AI);
            if (!bCoverStateReported)
            {
                bCoverStateReported = true;
                OnSquadCoverStateChanged(CurrentCoverPoint, true);
            }
            const FVector ToThreat = (CurrentTarget->GetActorLocation()
                - CurrentCoverPoint->GetActorLocation()).GetSafeNormal2D();
            const float PeekSide = FVector::DotProduct(
                ToThreat, CurrentCoverPoint->GetCoverRightVector()) >= 0.0f ? 1.0f : -1.0f;
            const FVector PeekStart = GetActorLocation()
                + CurrentCoverPoint->GetCoverRightVector()
                    * (CurrentCoverPoint->CoverHalfWidth * 0.82f * PeekSide);
            const bool bPeekHasLine = HasLineOfSightTo(CurrentTarget, PeekStart);
            if (bPeekHasLine && Distance <= CombatRange)
            {
                OnSquadCoverPeekRequested(CurrentTarget);
                if (!GetWorldTimerManager().IsTimerActive(FireTimer))
                    GetWorldTimerManager().SetTimer(FireTimer, this,
                        &AOWLethalSquadMember::FireAtTarget, FireInterval, true, 0.0f);
            }
            else
            {
                GetWorldTimerManager().ClearTimer(FireTimer);
                OnSquadCoverPeekRequested(CurrentTarget);
            }
            return;
        }

        const FVector FiringPosition = GetCombatPosition(CurrentTarget, Player);
        const float PositionError = FVector::Dist2D(GetActorLocation(), FiringPosition);

        // No authored cover point is reachable/available: preserve the role-based
        // firing lane, but never repeatedly repath while already travelling.
        if (PositionError > 190.0f)
        {
            GetWorldTimerManager().ClearTimer(FireTimer);
            RequestMoveToLocation(AI, FiringPosition, 110.0f);
        }
        else
        {
            StopSquadMovement(AI);
            if (Distance <= CombatRange && !GetWorldTimerManager().IsTimerActive(FireTimer))
                GetWorldTimerManager().SetTimer(FireTimer, this,
                    &AOWLethalSquadMember::FireAtTarget, FireInterval, true, 0.0f);
        }

        if (Distance > TargetSearchRadius && SquadCommand != EOWSquadCommand::EngageTarget)
        {
            CurrentTarget = nullptr;
            GetWorldTimerManager().ClearTimer(FireTimer);
        }
        return;
    }

    GetWorldTimerManager().ClearTimer(FireTimer);
    ReleaseCurrentCover();
    const FVector Desired = Player->GetActorTransform().TransformPosition(GetFollowOffset());
    if (FVector::DistSquared(GetActorLocation(), Desired) > FMath::Square(FollowDistance))
        RequestMoveToLocation(AI, Desired, 90.0f);
    else
        StopSquadMovement(AI);
}

void AOWLethalSquadMember::AssistDownedMike(AActor* PlayerActor)
{
    AOWPlayerCharacter* Mike = Cast<AOWPlayerCharacter>(PlayerActor);
    AAIController* AI = Cast<AAIController>(GetController());
    if (!IsValid(Mike) || !AI) return;
    GetWorldTimerManager().ClearTimer(FireTimer);
    const float Distance = FVector::Dist(GetActorLocation(), Mike->GetActorLocation());
    if (Distance > ReviveInteractionRange)
    {
        RequestMoveToActor(AI, Mike, ReviveInteractionRange * 0.65f);
        return;
    }
    StopSquadMovement(AI);
    if (Mike->TryClaimReviver(this))
    {
        if (!GetWorldTimerManager().IsTimerActive(ReviveTimer))
        {
            OnSquadMemberRevivingMike(true);
            GetWorldTimerManager().SetTimer(ReviveTimer, this,
                &AOWLethalSquadMember::FinishMikeRevive, FMath::Max(0.5f, ReviveChannelDuration), false);
        }
    }
    else
    {
        OnSquadMemberProtectingMike();
        const FVector GuardOffset = FVector(0.0f, (static_cast<int32>(SquadRole) % 2 == 0) ? 150.0f : -150.0f, 0.0f);
        RequestMoveToLocation(AI, Mike->GetActorLocation() + GuardOffset, 75.0f);
    }
}

void AOWLethalSquadMember::FinishMikeRevive()
{
    AOWPlayerCharacter* Mike = Cast<AOWPlayerCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    if (IsValid(Mike) && Mike->CompleteSquadRevive(this)) OnSquadMemberRevivingMike(false);
    else if (IsValid(Mike)) Mike->ReleaseReviver(this);
}

float AOWLethalSquadMember::ScoreAutonomousCombatTarget(
    const AOWSupremeInfantry* Candidate, const AActor* Player) const
{
    if (!IsValid(Candidate)) return -TNumericLimits<float>::Max();

    const float SquadDistance = FVector::Dist(GetActorLocation(), Candidate->GetActorLocation());
    if (SquadDistance > TargetSearchRadius) return -TNumericLimits<float>::Max();

    const float MikeDistance = IsValid(Player)
        ? FVector::Dist(Player->GetActorLocation(), Candidate->GetActorLocation())
        : SquadDistance;
    const float SquadProximity = 1.0f - FMath::Clamp(SquadDistance / TargetSearchRadius, 0.0f, 1.0f);
    const float MikeProximity = 1.0f - FMath::Clamp(MikeDistance / TargetSearchRadius, 0.0f, 1.0f);

    // Prefer threats near Mike, but preserve each teammate's combat identity so
    // the whole squad does not always converge on the exact same nearest enemy.
    float Score = (SquadProximity * 1.6f) + (MikeProximity * 2.0f);
    if (Candidate->IsAttackTelegraphActive()) Score += 2.25f;
    if (Candidate->GetHealthFraction() <= 0.35f) Score += 0.35f;

    const EOWSupremeCombatRole EnemyRole = Candidate->GetCombatRole();
    switch (SquadRole)
    {
    case EOWLethalRole::AndreBreacher:
        if (EnemyRole == EOWSupremeCombatRole::MeleeAssault ||
            EnemyRole == EOWSupremeCombatRole::Bulwark) Score += 1.1f;
        break;
    case EOWLethalRole::MarcelloHunter:
    case EOWLethalRole::SofiaPrecision:
        if (EnemyRole == EOWSupremeCombatRole::RangedSuppressor ||
            EnemyRole == EOWSupremeCombatRole::Flanker) Score += 1.1f;
        break;
    case EOWLethalRole::HankHeavySupport:
        if (EnemyRole == EOWSupremeCombatRole::RangedSuppressor ||
            EnemyRole == EOWSupremeCombatRole::Bulwark) Score += 0.9f;
        break;
    case EOWLethalRole::NoraStrategist:
        if (EnemyRole == EOWSupremeCombatRole::Flanker) Score += 0.8f;
        break;
    default:
        break;
    }

    return Score;
}

void AOWLethalSquadMember::FindCombatTarget()
{
    TArray<AActor*> Enemies;
    UGameplayStatics::GetAllActorsOfClass(this, AOWSupremeInfantry::StaticClass(), Enemies);
    const AActor* Player = UGameplayStatics::GetPlayerCharacter(this, 0);
    float BestScore = -TNumericLimits<float>::Max();
    AActor* Best = nullptr;

    for (AActor* Candidate : Enemies)
    {
        if (!IsValidCombatTarget(Candidate)) continue;
        const AOWSupremeInfantry* Infantry = Cast<AOWSupremeInfantry>(Candidate);
        const float Score = ScoreAutonomousCombatTarget(Infantry, Player);
        if (Score > BestScore)
        {
            BestScore = Score;
            Best = Candidate;
        }
    }

    CurrentTarget = Best;
}

void AOWLethalSquadMember::FireAtTarget()
{
    if (!IsValidCombatTarget(CurrentTarget) || !GetWorld())
    {
        GetWorldTimerManager().ClearTimer(FireTimer);
        return;
    }

    if (FVector::Dist(GetActorLocation(), CurrentTarget->GetActorLocation()) > CombatRange)
    {
        GetWorldTimerManager().ClearTimer(FireTimer);
        return;
    }

    FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 65.0f);
    if (IsValid(CurrentCoverPoint))
    {
        const FVector ToThreat = (CurrentTarget->GetActorLocation()
            - CurrentCoverPoint->GetActorLocation()).GetSafeNormal2D();
        const float PeekSide = FVector::DotProduct(
            ToThreat, CurrentCoverPoint->GetCoverRightVector()) >= 0.0f ? 1.0f : -1.0f;
        Start += CurrentCoverPoint->GetCoverRightVector()
            * (CurrentCoverPoint->CoverHalfWidth * 0.82f * PeekSide);
    }
    const FVector End = CurrentTarget->GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(LETHALSquadFire), true, this);
    Params.AddIgnoredActor(this);
    const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params)
        && Hit.GetActor() == CurrentTarget;
    float TacticalDamage = WeaponDamage;
    float TacticalInterval = FireInterval;
    if (TacticalOrder == EOWSquadTacticalOrder::Suppress)
    {
        TacticalDamage *= 0.65f;
        TacticalInterval *= 0.55f;
    }
    else if (TacticalOrder == EOWSquadTacticalOrder::PrecisionMark)
    {
        TacticalDamage *= 1.5f;
        TacticalInterval *= 1.25f;
    }
    if (bHit)
        UGameplayStatics::ApplyPointDamage(CurrentTarget, TacticalDamage,
            (End - Start).GetSafeNormal(), Hit, GetController(), this, UDamageType::StaticClass());
    OnSquadWeaponFired(CurrentTarget, bHit ? Hit.ImpactPoint : End, bHit);
    if (TacticalOrder == EOWSquadTacticalOrder::Suppress || TacticalOrder == EOWSquadTacticalOrder::PrecisionMark)
    {
        GetWorldTimerManager().ClearTimer(FireTimer);
        GetWorldTimerManager().SetTimer(FireTimer, this, &AOWLethalSquadMember::FireAtTarget,
            FMath::Max(0.08f, TacticalInterval), true);
    }
}
