#include "OWMissionObjectiveTrigger.h"

#include "Components/BoxComponent.h"
#include "OWPlayerCharacter.h"

AOWMissionObjectiveTrigger::AOWMissionObjectiveTrigger()
{
    PrimaryActorTick.bCanEverTick = false;

    TriggerVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerVolume"));
    SetRootComponent(TriggerVolume);
    TriggerVolume->SetBoxExtent(FVector(180.0f, 180.0f, 120.0f));
    TriggerVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    TriggerVolume->SetCollisionObjectType(ECC_WorldDynamic);
    TriggerVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    TriggerVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    TriggerVolume->SetGenerateOverlapEvents(true);
    TriggerVolume->OnComponentBeginOverlap.AddDynamic(
        this, &AOWMissionObjectiveTrigger::HandleBeginOverlap);
}

void AOWMissionObjectiveTrigger::HandleBeginOverlap(
    UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (bHasTriggered || !IsValid(OtherActor))
    {
        return;
    }

    if (bPlayerOnly && !Cast<AOWPlayerCharacter>(OtherActor))
    {
        return;
    }

    bHasTriggered = true;
    OnObjectiveTriggered.Broadcast(ObjectiveId);
}