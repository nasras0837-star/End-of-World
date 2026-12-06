#include "OWHelicopterFireSupportObjective.h"
#include "OWSupremeAerialEnemy.h"

AOWHelicopterFireSupportObjective::AOWHelicopterFireSupportObjective()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AOWHelicopterFireSupportObjective::BeginPlay()
{
    Super::BeginPlay();
    for (AOWSupremeAerialEnemy* Target : RequiredTargets)
    {
        if (IsValid(Target))
        {
            Target->OnAerialEnemyDefeatedNative.AddDynamic(this,
                &AOWHelicopterFireSupportObjective::HandleTargetDefeated);
        }
    }
}

bool AOWHelicopterFireSupportObjective::BeginSupportRun()
{
    if (bRunActive || bRunCompleted || RequiredTargets.IsEmpty()) return false;
    for (AOWSupremeAerialEnemy* Target : RequiredTargets)
        if (IsValid(Target) && Target->IsDefeated()) DefeatedTargets.Add(Target);

    bRunActive = true;
    OnSupportRunStarted(RequiredTargets.Num());
    if (GetTargetsRemaining() == 0)
    {
        bRunActive = false;
        bRunCompleted = true;
        OnSupportRunCompleted.Broadcast(this);
    }
    return true;
}

void AOWHelicopterFireSupportObjective::HandleTargetDefeated(AOWSupremeAerialEnemy* DefeatedTarget)
{
    if (!bRunActive || bRunCompleted || !IsValid(DefeatedTarget) ||
        !RequiredTargets.Contains(DefeatedTarget) || DefeatedTargets.Contains(DefeatedTarget)) return;
    DefeatedTargets.Add(DefeatedTarget);
    const int32 Remaining = GetTargetsRemaining();
    OnSupportTargetDestroyed(Remaining);
    if (Remaining == 0)
    {
        bRunActive = false;
        bRunCompleted = true;
        OnSupportRunCompleted.Broadcast(this);
    }
}
