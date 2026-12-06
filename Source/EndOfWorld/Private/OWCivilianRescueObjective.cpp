#include "OWCivilianRescueObjective.h"

#include "Kismet/GameplayStatics.h"

AOWCivilianRescueObjective::AOWCivilianRescueObjective()
{
    PrimaryActorTick.bCanEverTick = false;
}

bool AOWCivilianRescueObjective::BeginRescueObjective()
{
    if (bObjectiveStarted || bRescueComplete || CiviliansToRescue.Num() < RequiredRescueCount ||
        RequiredRescueCount < 1)
    {
        return false;
    }

    for (AActor* Civilian : CiviliansToRescue)
    {
        if (!IsValid(Civilian))
        {
            UE_LOG(LogTemp, Warning, TEXT("Civilian rescue objective has an invalid civilian reference."));
            return false;
        }
    }

    bObjectiveStarted = true;
    OnRescueObjectiveStarted(RequiredRescueCount);
    return true;
}

bool AOWCivilianRescueObjective::RescueCivilian(AActor* Civilian)
{
    if (!bObjectiveStarted || bRescueComplete || !IsValid(Civilian) ||
        !CiviliansToRescue.Contains(Civilian) || RescuedCivilians.Contains(Civilian))
    {
        return false;
    }

    if (bRequirePlayerNearby)
    {
        AActor* Player = UGameplayStatics::GetPlayerPawn(this, 0);
        if (!IsValid(Player) ||
            FVector::DistSquared(Player->GetActorLocation(), Civilian->GetActorLocation()) >
                FMath::Square(PlayerInteractionRadius))
        {
            return false;
        }
    }

    RescuedCivilians.Add(Civilian);
    Civilian->SetActorHiddenInGame(true);
    Civilian->SetActorEnableCollision(false);

    const int32 RescuedCount = RescuedCivilians.Num();
    OnCivilianRescued(Civilian, RescuedCount, RequiredRescueCount);

    if (RescuedCount >= RequiredRescueCount)
    {
        bRescueComplete = true;
        OnAllRequiredCiviliansRescued();
        OnRescueCompleted.Broadcast(this);
    }

    return true;
}
