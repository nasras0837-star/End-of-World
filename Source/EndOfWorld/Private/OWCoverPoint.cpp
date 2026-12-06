#include "OWCoverPoint.h"

AOWCoverPoint::AOWCoverPoint()
{
    PrimaryActorTick.bCanEverTick = false;
    SetActorEnableCollision(false);
}

bool AOWCoverPoint::TryClaimCover(AActor* Occupant)
{
    if (!IsValid(Occupant) || (IsValid(CurrentOccupant) && CurrentOccupant != Occupant))
        return false;
    CurrentOccupant = Occupant;
    OnCoverOccupied(Occupant, true);
    return true;
}

void AOWCoverPoint::ReleaseCover(AActor* Occupant)
{
    if (CurrentOccupant != Occupant) return;
    CurrentOccupant = nullptr;
    OnCoverOccupied(Occupant, false);
}
