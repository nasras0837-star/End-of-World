#include "OWLethalSquadMember.h"
#include "OWSupremeInfantry.h"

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

void AOWLethalSquadMember::UpdateSquadBehavior()
{
    ACharacter* Player = UGameplayStatics::GetPlayerCharacter(this, 0);
    AAIController* AI = Cast<AAIController>(GetController());
    if (!IsValid(Player) || !AI) return;

    if (SquadCommand == EOWSquadCommand::HoldPosition)
    {
        GetWorldTimerManager().ClearTimer(FireTimer);
        AI->StopMovement();
        return;
    }

    if (SquadCommand == EOWSquadCommand::EngageTarget)
    {
        if (!IsValid(ExplicitTarget)) { SquadCommand = EOWSquadCommand::FollowPlayer; return; }
        CurrentTarget = ExplicitTarget;
    }
    else if (!IsValid(CurrentTarget))
    {
        FindCombatTarget();
    }

    if (IsValid(CurrentTarget))
    {
        const float Distance = FVector::Dist(GetActorLocation(), CurrentTarget->GetActorLocation());
        if (Distance > CombatRange * 0.9f)
            AI->MoveToActor(CurrentTarget, CombatRange * 0.75f);
        else
        {
            AI->StopMovement();
            if (!GetWorldTimerManager().IsTimerActive(FireTimer))
                GetWorldTimerManager().SetTimer(FireTimer, this,
                    &AOWLethalSquadMember::FireAtTarget, FireInterval, true, 0.0f);
        }
        if (Distance > TargetSearchRadius && SquadCommand != EOWSquadCommand::EngageTarget)
            CurrentTarget = nullptr;
        return;
    }

    GetWorldTimerManager().ClearTimer(FireTimer);
    const FVector Desired = Player->GetActorTransform().TransformPosition(GetFollowOffset());
    if (FVector::DistSquared(GetActorLocation(), Desired) > FMath::Square(FollowDistance))
        AI->MoveToLocation(Desired, 90.0f);
    else
        AI->StopMovement();
}

void AOWLethalSquadMember::FindCombatTarget()
{
    TArray<AActor*> Enemies;
    UGameplayStatics::GetAllActorsOfClass(this, AOWSupremeInfantry::StaticClass(), Enemies);
    float BestDistance = FMath::Square(TargetSearchRadius);
    AActor* Best = nullptr;
    for (AActor* Candidate : Enemies)
    {
        if (!IsValid(Candidate)) continue;
        const float Distance = FVector::DistSquared(GetActorLocation(), Candidate->GetActorLocation());
        if (Distance < BestDistance) { BestDistance = Distance; Best = Candidate; }
    }
    CurrentTarget = Best;
}

void AOWLethalSquadMember::FireAtTarget()
{
    if (!IsValid(CurrentTarget) || !GetWorld())
    {
        GetWorldTimerManager().ClearTimer(FireTimer);
        return;
    }

    if (FVector::Dist(GetActorLocation(), CurrentTarget->GetActorLocation()) > CombatRange)
    {
        GetWorldTimerManager().ClearTimer(FireTimer);
        return;
    }

    const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 65.0f);
    const FVector End = CurrentTarget->GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(LETHALSquadFire), true, this);
    Params.AddIgnoredActor(this);
    const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params)
        && Hit.GetActor() == CurrentTarget;
    if (bHit)
        UGameplayStatics::ApplyPointDamage(CurrentTarget, WeaponDamage,
            (End - Start).GetSafeNormal(), Hit, GetController(), this, UDamageType::StaticClass());
    OnSquadWeaponFired(CurrentTarget, bHit ? Hit.ImpactPoint : End, bHit);
}
