#include "OWColossusArenaPhaseController.h"

#include "OWColossusBoss.h"
#include "OWCityDestructionSetPiece.h"

AOWColossusArenaPhaseController::AOWColossusArenaPhaseController()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AOWColossusArenaPhaseController::BeginPlay()
{
    Super::BeginPlay();

    // Phase-gated routes/cover must begin in their pre-transition state.
    SetActorsEnabled(PhaseTwoEnableActors, false);
    SetActorsEnabled(PhaseThreeEnableActors, false);
    SetActorsEnabled(PhaseTwoDisableActors, true);
    SetActorsEnabled(PhaseThreeDisableActors, true);

    BindToColossus(ColossusBoss);
}

void AOWColossusArenaPhaseController::BindToColossus(AOWColossusBoss* Boss)
{
    if (IsValid(ColossusBoss))
    {
        ColossusBoss->OnColossusPhaseChanged.RemoveDynamic(
            this, &AOWColossusArenaPhaseController::HandleColossusPhaseChanged);
    }

    ColossusBoss = Boss;
    LastAppliedPhase = 1;

    if (IsValid(ColossusBoss))
    {
        ColossusBoss->OnColossusPhaseChanged.AddUniqueDynamic(
            this, &AOWColossusArenaPhaseController::HandleColossusPhaseChanged);
        ApplyArenaPhase(ColossusBoss->GetCurrentPhase());
    }
}

void AOWColossusArenaPhaseController::HandleColossusPhaseChanged(
    AOWColossusBoss* Boss, int32 NewPhase)
{
    if (Boss == ColossusBoss)
    {
        ApplyArenaPhase(NewPhase);
    }
}

void AOWColossusArenaPhaseController::ApplyArenaPhase(int32 NewPhase)
{
    const int32 ClampedPhase = FMath::Clamp(NewPhase, 1, 3);
    if (ClampedPhase <= LastAppliedPhase)
    {
        return;
    }

    const int32 PreviousPhase = LastAppliedPhase;

    if (ClampedPhase >= 2 && LastAppliedPhase < 2)
    {
        TriggerSetPieces(PhaseTwoDestructionSetPieces);
        SetActorsEnabled(PhaseTwoDisableActors, false);
        SetActorsEnabled(PhaseTwoEnableActors, true);
        LastAppliedPhase = 2;
    }

    if (ClampedPhase >= 3 && LastAppliedPhase < 3)
    {
        TriggerSetPieces(PhaseThreeDestructionSetPieces);
        SetActorsEnabled(PhaseThreeDisableActors, false);
        SetActorsEnabled(PhaseThreeEnableActors, true);
        LastAppliedPhase = 3;
    }

    OnArenaPhaseApplied(PreviousPhase, LastAppliedPhase);
}

void AOWColossusArenaPhaseController::SetActorsEnabled(
    const TArray<TObjectPtr<AActor>>& Actors, bool bEnabled)
{
    for (AActor* Actor : Actors)
    {
        if (IsValid(Actor))
        {
            Actor->SetActorHiddenInGame(!bEnabled);
            Actor->SetActorEnableCollision(bEnabled);
        }
    }
}

void AOWColossusArenaPhaseController::TriggerSetPieces(
    const TArray<TObjectPtr<AOWCityDestructionSetPiece>>& SetPieces)
{
    for (AOWCityDestructionSetPiece* SetPiece : SetPieces)
    {
        if (IsValid(SetPiece))
        {
            SetPiece->TriggerDestruction(SetPiece->GetActorLocation());
        }
    }
}
