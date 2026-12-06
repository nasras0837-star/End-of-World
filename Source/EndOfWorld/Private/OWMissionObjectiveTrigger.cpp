#include "OWMissionObjectiveTrigger.h"

#include "Components/BoxComponent.h"
#include "OWPlayerCharacter.h"
#include "OWCampaignDirector.h"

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

void AOWMissionObjectiveTrigger::ConfigureObjective(FName InObjectiveId)
{
    ObjectiveId = InObjectiveId;
    bHasTriggered = false;
}

void AOWMissionObjectiveTrigger::SetTriggerEnabled(bool bEnabled)
{
    bTriggerEnabled = bEnabled;
    if (TriggerVolume)
    {
        TriggerVolume->SetCollisionEnabled(
            bEnabled ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
    }
}

void AOWMissionObjectiveTrigger::ResetTrigger()
{
    bHasTriggered = false;
    SetTriggerEnabled(true);
}

void AOWMissionObjectiveTrigger::HandleBeginOverlap(
    UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (!bTriggerEnabled || bHasTriggered || !IsValid(OtherActor))
    {
        return;
    }

    if (bPlayerOnly && !Cast<AOWPlayerCharacter>(OtherActor))
    {
        return;
    }

    // A configured campaign beat must be accepted before this one-shot trigger fires.
    // This prevents an accidental early overlap from silently consuming the trigger.
    if (CampaignDirector && !CampaignBeatId.IsNone() &&
        !CampaignDirector->CompleteCurrentBeat(CampaignBeatId))
    {
        return;
    }

    bHasTriggered = true;
    OnObjectiveTriggered.Broadcast(ObjectiveId);
}