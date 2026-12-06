#include "OWCoverPoint.h"

AOWCoverPoint::AOWCoverPoint()
{
    PrimaryActorTick.bCanEverTick = false;
    SetActorEnableCollision(false);
}

bool AOWCoverPoint::CanBeClaimedBy(AActor* Occupant) const
{
    return IsValid(Occupant) && (!IsValid(CurrentOccupant) || CurrentOccupant == Occupant);
}

bool AOWCoverPoint::TryClaimCover(AActor* Occupant)
{
    if (!CanBeClaimedBy(Occupant)) return false;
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

void AOWCoverPoint::SetCoverCompromised(bool bCompromised)
{
    if (bCoverCompromised == bCompromised) return;
    bCoverCompromised = bCompromised;
    OnCoverCompromisedChanged(bCoverCompromised);
}
