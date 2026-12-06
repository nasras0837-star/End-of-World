#include "OWLethalAssemblyObjective.h"

#include "OWLethalSquadMember.h"

AOWLethalAssemblyObjective::AOWLethalAssemblyObjective()
{
    PrimaryActorTick.bCanEverTick = false;
}

bool AOWLethalAssemblyObjective::BeginAssemblyObjective()
{
    if (bObjectiveStarted || bAssemblyComplete || RequiredMemberCount < 1 ||
        RequiredMembers.Num() < RequiredMemberCount)
    {
        return false;
    }

    for (AOWLethalSquadMember* Member : RequiredMembers)
    {
        if (!IsValid(Member))
        {
            UE_LOG(LogTemp, Warning, TEXT("LETHAL assembly objective has an invalid squad member reference."));
            return false;
        }
    }

    bObjectiveStarted = true;
    OnAssemblyObjectiveStarted(RequiredMemberCount);
    return true;
}

bool AOWLethalAssemblyObjective::RegisterMemberAtRallyPoint(AOWLethalSquadMember* Member)
{
    if (!bObjectiveStarted || bAssemblyComplete || !IsValid(Member) ||
        !RequiredMembers.Contains(Member) || AssembledMembers.Contains(Member) ||
        FVector::DistSquared(GetActorLocation(), Member->GetActorLocation()) >
            FMath::Square(RallyRadius))
    {
        return false;
    }

    AssembledMembers.Add(Member);
    const int32 Count = AssembledMembers.Num();
    OnSquadMemberReachedRallyPoint(Member, Count);

    if (Count >= RequiredMemberCount)
    {
        bAssemblyComplete = true;
        OnAllRequiredSquadMembersAssembled();
        OnAssemblyCompleted.Broadcast(this);
    }

    return true;
}
