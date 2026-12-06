#include "OWHoldTheLineObjective.h"

AOWHoldTheLineObjective::AOWHoldTheLineObjective()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;
}

bool AOWHoldTheLineObjective::BeginDefense()
{
    if (bDefenseActive || bDefenseComplete || DefenseDuration <= 0.0f) return false;
    DefenseElapsed = 0.0f;
    ProgressBroadcastAccumulator = 0.0f;
    bDefenseActive = true;
    SetActorTickEnabled(true);
    OnDefenseStarted(DefenseDuration);
    OnDefenseProgressChanged(DefenseDuration, CountContestingThreats());
    return true;
}

bool AOWHoldTheLineObjective::RegisterThreat(AActor* Threat)
{
    if (!IsValid(Threat) || RegisteredThreats.Contains(Threat)) return false;
    RegisteredThreats.Add(Threat);
    return true;
}

bool AOWHoldTheLineObjective::UnregisterThreat(AActor* Threat)
{
    return IsValid(Threat) && RegisteredThreats.Remove(Threat) > 0;
}

int32 AOWHoldTheLineObjective::CountContestingThreats()
{
    int32 Count = 0;
    for (int32 Index = RegisteredThreats.Num() - 1; Index >= 0; --Index)
    {
        AActor* Threat = RegisteredThreats[Index];
        if (!IsValid(Threat))
        {
            RegisteredThreats.RemoveAtSwap(Index);
            continue;
        }
        if (FVector::DistSquared(GetActorLocation(), Threat->GetActorLocation()) <= FMath::Square(DefenseRadius))
            ++Count;
    }
    return Count;
}

void AOWHoldTheLineObjective::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!bDefenseActive || bDefenseComplete) return;

    const int32 ContestingThreats = CountContestingThreats();
    if (ContestingThreats == 0)
        DefenseElapsed = FMath::Min(DefenseDuration, DefenseElapsed + DeltaSeconds);

    ProgressBroadcastAccumulator += DeltaSeconds;
    if (ProgressBroadcastAccumulator >= 0.25f)
    {
        ProgressBroadcastAccumulator = 0.0f;
        OnDefenseProgressChanged(GetRemainingDefenseTime(), ContestingThreats);
    }

    if (DefenseElapsed >= DefenseDuration)
    {
        bDefenseComplete = true;
        bDefenseActive = false;
        SetActorTickEnabled(false);
        OnDefenseProgressChanged(0.0f, ContestingThreats);
        OnDefenseCompletedPresentation();
        OnDefenseCompleted.Broadcast(this);
    }
}
