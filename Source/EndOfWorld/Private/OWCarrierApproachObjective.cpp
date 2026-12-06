#include "OWCarrierApproachObjective.h"

#include "OWEncounterDirector.h"
#include "Kismet/GameplayStatics.h"

AOWCarrierApproachObjective::AOWCarrierApproachObjective()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AOWCarrierApproachObjective::BeginPlay()
{
    Super::BeginPlay();
    if (IsValid(CarrierGuardEncounter))
        CarrierGuardEncounter->OnEncounterCompletedNative.AddDynamic(this,
            &AOWCarrierApproachObjective::HandleGuardEncounterCompleted);
}

bool AOWCarrierApproachObjective::ConfigureApproach(const TArray<AActor*>& InCheckpoints,
    AOWEncounterDirector* InGuardEncounter)
{
    if (HasActorBegunPlay() || bApproachActive || bApproachCompleted ||
        InCheckpoints.Num() < 2 || !IsValid(InGuardEncounter)) return false;
    TSet<AActor*> UniqueCheckpoints;
    for (AActor* Checkpoint : InCheckpoints)
    {
        if (!IsValid(Checkpoint) || UniqueCheckpoints.Contains(Checkpoint)) return false;
        UniqueCheckpoints.Add(Checkpoint);
    }
    ApproachCheckpoints.Reset();
    for (AActor* Checkpoint : InCheckpoints) ApproachCheckpoints.Add(Checkpoint);
    CarrierGuardEncounter = InGuardEncounter;
    return true;
}

bool AOWCarrierApproachObjective::BeginApproach()
{
    if (bApproachActive || bApproachCompleted || ApproachCheckpoints.IsEmpty() ||
        !IsValid(CarrierGuardEncounter)) return false;
    CurrentCheckpointIndex = 0;
    bGuardEncounterCleared = false;
    bApproachActive = true;
    OnCarrierApproachStarted(ApproachCheckpoints.Num());
    if (!CarrierGuardEncounter->StartEncounter())
    {
        bApproachActive = false;
        return false;
    }
    return true;
}

bool AOWCarrierApproachObjective::IsGuardEncounterCleared() const
{
    return bGuardEncounterCleared;
}

bool AOWCarrierApproachObjective::TryAdvanceAtCheckpoint(int32 CheckpointIndex)
{
    if (!bApproachActive || bApproachCompleted ||
        CheckpointIndex != CurrentCheckpointIndex ||
        !ApproachCheckpoints.IsValidIndex(CheckpointIndex) ||
        (CheckpointIndex == ApproachCheckpoints.Num() - 1 && !bGuardEncounterCleared))
        return false;

    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    AActor* Checkpoint = ApproachCheckpoints[CheckpointIndex];
    if (!IsValid(Player) || !IsValid(Checkpoint) ||
        FVector::DistSquared(Player->GetActorLocation(), Checkpoint->GetActorLocation()) >
        FMath::Square(CheckpointRadius)) return false;

    ++CurrentCheckpointIndex;
    if (CurrentCheckpointIndex >= ApproachCheckpoints.Num())
    {
        bApproachActive = false;
        bApproachCompleted = true;
        OnCarrierApproachCheckpointCleared(CheckpointIndex, INDEX_NONE);
        OnApproachCompleted.Broadcast(this);
        return true;
    }

    OnCarrierApproachCheckpointCleared(CheckpointIndex, CurrentCheckpointIndex);
    return true;
}

void AOWCarrierApproachObjective::HandleGuardEncounterCompleted()
{
    if (!bApproachActive || bGuardEncounterCleared) return;
    bGuardEncounterCleared = true;
    OnCarrierApproachGuardEncounterCleared();
}
