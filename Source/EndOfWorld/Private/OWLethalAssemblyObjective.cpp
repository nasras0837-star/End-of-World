#include "OWLethalAssemblyObjective.h"
#include "OWLethalSquadMember.h"

AOWLethalAssemblyObjective::AOWLethalAssemblyObjective()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;
}

bool AOWLethalAssemblyObjective::ConfigureRequiredMembers(const TArray<AOWLethalSquadMember*>& InMembers)
{
    if (bObjectiveStarted || bAssemblyComplete || InMembers.Num() != 4) return false;
    for (AOWLethalSquadMember* Member : InMembers) if (!IsValid(Member)) return false;
    RequiredMembers.Reset();
    for (int32 Index = 0; Index < InMembers.Num(); ++Index)
    {
        AOWLethalSquadMember* Member = InMembers[Index];
        switch (Index)
        {
        case 0: Member->SetRole(EOWLethalRole::AndreBreacher); break;
        case 1: Member->SetRole(EOWLethalRole::MarcelloHunter); break;
        case 2: Member->SetRole(EOWLethalRole::HankHeavySupport); break;
        case 3: Member->SetRole(EOWLethalRole::SofiaPrecision); break;
        default: break;
        }
        Member->SetAwaitingAssembly(true);
        RequiredMembers.Add(Member);
    }
    RequiredMemberCount = 4;
    return true;
}

bool AOWLethalAssemblyObjective::BeginAssemblyObjective()
{
    if (bObjectiveStarted || bAssemblyComplete || RequiredMemberCount != 4 ||
        RequiredMembers.Num() != RequiredMemberCount) return false;
    for (AOWLethalSquadMember* Member : RequiredMembers)
    {
        if (!IsValid(Member))
        {
            UE_LOG(LogTemp, Warning, TEXT("LETHAL assembly objective has an invalid squad member reference."));
            return false;
        }
    }
    bObjectiveStarted = true;
    for (AOWLethalSquadMember* Member : RequiredMembers) if (IsValid(Member)) Member->SetAwaitingAssembly(false);
    SetActorTickEnabled(true);
    OnAssemblyObjectiveStarted(RequiredMemberCount);
    return true;
}

void AOWLethalAssemblyObjective::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!bObjectiveStarted || bAssemblyComplete) return;
    for (AOWLethalSquadMember* Member : RequiredMembers)
    {
        if (IsValid(Member) && !AssembledMembers.Contains(Member) &&
            FVector::DistSquared(GetActorLocation(), Member->GetActorLocation()) <= FMath::Square(RallyRadius))
        {
            RegisterMemberAtRallyPoint(Member);
            if (bAssemblyComplete) break;
        }
    }
}

bool AOWLethalAssemblyObjective::RegisterMemberAtRallyPoint(AOWLethalSquadMember* Member)
{
    if (!bObjectiveStarted || bAssemblyComplete || !IsValid(Member) ||
        !RequiredMembers.Contains(Member) || AssembledMembers.Contains(Member) ||
        FVector::DistSquared(GetActorLocation(), Member->GetActorLocation()) > FMath::Square(RallyRadius))
        return false;

    AssembledMembers.Add(Member);
    const int32 Count = AssembledMembers.Num();
    OnSquadMemberReachedRallyPoint(Member, Count);
    if (Count >= RequiredMemberCount)
    {
        bAssemblyComplete = true;
        SetActorTickEnabled(false);
        OnAllRequiredSquadMembersAssembled();
        OnAssemblyCompleted.Broadcast(this);
    }
    return true;
}