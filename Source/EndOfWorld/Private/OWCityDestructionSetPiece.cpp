#include "OWCityDestructionSetPiece.h"

#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"

AOWCityDestructionSetPiece::AOWCityDestructionSetPiece()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AOWCityDestructionSetPiece::BeginPlay()
{
    Super::BeginPlay();
    ResetDestruction();
}

void AOWCityDestructionSetPiece::SetVariantVisible(AActor* Variant, bool bVisible)
{
    if (!IsValid(Variant))
    {
        return;
    }

    Variant->SetActorHiddenInGame(!bVisible);
    Variant->SetActorEnableCollision(bVisible);
    Variant->SetActorTickEnabled(bVisible);
}

void AOWCityDestructionSetPiece::TriggerDestruction(FVector ImpactLocation)
{
    if (bHasTriggered)
    {
        return;
    }

    bHasTriggered = true;
    LastImpactLocation = ImpactLocation;
    CurrentStage = EOWCityDestructionStage::Impacted;

    SetVariantVisible(IntactVariant, false);
    SetVariantVisible(ImpactedVariant, true);
    SetVariantVisible(CollapsedVariant, false);

    if (ImpactEffect)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            GetWorld(), ImpactEffect, ImpactLocation, FRotator::ZeroRotator);
    }

    if (ImpactSound)
    {
        UGameplayStatics::SpawnSoundAtLocation(this, ImpactSound, ImpactLocation);
    }

    OnDestructionStageChanged.Broadcast(CurrentStage, ImpactLocation);

    if (CollapseDelay <= 0.0f)
    {
        CompleteCollapse();
        return;
    }

    GetWorldTimerManager().SetTimer(
        CollapseTimerHandle, this, &AOWCityDestructionSetPiece::CompleteCollapse,
        CollapseDelay, false);
}

void AOWCityDestructionSetPiece::CompleteCollapse()
{
    if (!bHasTriggered || CurrentStage == EOWCityDestructionStage::Collapsed)
    {
        return;
    }

    SetVariantVisible(ImpactedVariant, false);
    SetVariantVisible(CollapsedVariant, true);
    CurrentStage = EOWCityDestructionStage::Collapsed;

    if (CollapseEffect)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            GetWorld(), CollapseEffect, GetActorLocation(), GetActorRotation());
    }

    if (CollapseSound)
    {
        UGameplayStatics::SpawnSoundAtLocation(this, CollapseSound, GetActorLocation());
    }

    OnDestructionStageChanged.Broadcast(CurrentStage, GetActorLocation());
    OnDestructionCompleted.Broadcast();
}

void AOWCityDestructionSetPiece::ResetDestruction()
{
    GetWorldTimerManager().ClearTimer(CollapseTimerHandle);
    bHasTriggered = false;
    CurrentStage = EOWCityDestructionStage::Intact;

    SetVariantVisible(IntactVariant, true);
    SetVariantVisible(ImpactedVariant, false);
    SetVariantVisible(CollapsedVariant, false);
}
