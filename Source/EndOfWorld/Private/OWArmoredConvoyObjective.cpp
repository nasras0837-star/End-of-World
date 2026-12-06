#include "OWArmoredConvoyObjective.h"

#include "OWSupremeWarMachine.h"
#include "OWSupremeAerialEnemy.h"
#include "Kismet/GameplayStatics.h"

AOWArmoredConvoyObjective::AOWArmoredConvoyObjective()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AOWArmoredConvoyObjective::BeginPlay()
{
    Super::BeginPlay();
    for (AOWSupremeWarMachine* Threat : RequiredGroundThreats)
        if (IsValid(Threat))
            Threat->OnWarMachineDefeatedNative.AddDynamic(this, &AOWArmoredConvoyObjective::HandleGroundThreatDefeated);
    for (AOWSupremeAerialEnemy* Threat : RequiredAirThreats)
        if (IsValid(Threat))
            Threat->OnAerialEnemyDefeatedNative.AddDynamic(this, &AOWArmoredConvoyObjective::HandleAirThreatDefeated);
}

bool AOWArmoredConvoyObjective::BeginConvoyRoute()
{
    if (bRouteActive || bRouteCompleted || RouteCheckpoints.IsEmpty()) return false;
    CurrentCheckpointIndex = 0;
    bRouteActive = true;
    for (AOWSupremeWarMachine* Threat : RequiredGroundThreats)
        if (IsValid(Threat) && Threat->IsDefeated()) DefeatedThreats.Add(Threat);
    for (AOWSupremeAerialEnemy* Threat : RequiredAirThreats)
        if (IsValid(Threat) && Threat->IsDefeated()) DefeatedThreats.Add(Threat);
    OnConvoyRouteStarted(RouteCheckpoints.Num());
    OnConvoyAmbushThreatsRemaining(GetThreatsRemaining());
    return true;
}

int32 AOWArmoredConvoyObjective::GetThreatsRemaining() const
{
    int32 Remaining = 0;
    for (AOWSupremeWarMachine* Threat : RequiredGroundThreats)
        if (IsValid(Threat) && !DefeatedThreats.Contains(Threat)) ++Remaining;
    for (AOWSupremeAerialEnemy* Threat : RequiredAirThreats)
        if (IsValid(Threat) && !DefeatedThreats.Contains(Threat)) ++Remaining;
    return Remaining;
}

bool AOWArmoredConvoyObjective::TryAdvanceAtCheckpoint(int32 CheckpointIndex)
{
    if (!bRouteActive || bRouteCompleted || CheckpointIndex != CurrentCheckpointIndex ||
        !RouteCheckpoints.IsValidIndex(CheckpointIndex) || GetThreatsRemaining() > 0) return false;

    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    AActor* Checkpoint = RouteCheckpoints[CheckpointIndex];
    if (!IsValid(Player) || !IsValid(Checkpoint) ||
        FVector::DistSquared(Player->GetActorLocation(), Checkpoint->GetActorLocation()) >
        FMath::Square(PlayerCheckpointRadius)) return false;

    ++CurrentCheckpointIndex;
    if (CurrentCheckpointIndex >= RouteCheckpoints.Num())
    {
        bRouteActive = false;
        bRouteCompleted = true;
        OnConvoyCheckpointCleared(CheckpointIndex, INDEX_NONE);
        OnConvoyRouteCompleted.Broadcast(this);
        return true;
    }
    OnConvoyCheckpointCleared(CheckpointIndex, CurrentCheckpointIndex);
    return true;
}

void AOWArmoredConvoyObjective::HandleGroundThreatDefeated(AOWSupremeWarMachine* DefeatedThreat)
{
    if (!bRouteActive || !IsValid(DefeatedThreat) || !RequiredGroundThreats.Contains(DefeatedThreat)) return;
    DefeatedThreats.Add(DefeatedThreat);
    OnConvoyAmbushThreatsRemaining(GetThreatsRemaining());
}

void AOWArmoredConvoyObjective::HandleAirThreatDefeated(AOWSupremeAerialEnemy* DefeatedThreat)
{
    if (!bRouteActive || !IsValid(DefeatedThreat) || !RequiredAirThreats.Contains(DefeatedThreat)) return;
    DefeatedThreats.Add(DefeatedThreat);
    OnConvoyAmbushThreatsRemaining(GetThreatsRemaining());
}
