#include "OWEvacuationRescuePoint.h"

#include "Components/BoxComponent.h"
#include "OWPlayerCharacter.h"

AOWEvacuationRescuePoint::AOWEvacuationRescuePoint()
{
    PrimaryActorTick.bCanEverTick = false;

    RescueVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("RescueVolume"));
    SetRootComponent(RescueVolume);
    RescueVolume->SetBoxExtent(FVector(240.0f, 240.0f, 160.0f));
    RescueVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    RescueVolume->SetCollisionObjectType(ECC_WorldDynamic);
    RescueVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    RescueVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    RescueVolume->SetGenerateOverlapEvents(true);
    RescueVolume->OnComponentBeginOverlap.AddDynamic(
        this, &AOWEvacuationRescuePoint::HandleRescueOverlap);
}

void AOWEvacuationRescuePoint::HandleRescueOverlap(
    UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (bSecured || RescuePointId.IsNone() || !Cast<AOWPlayerCharacter>(OtherActor))
    {
        return;
    }

    bSecured = true;
    RescueVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    OnRescuePresentationStarted();
    OnRescueCompleted();
    OnEvacueeSecured.Broadcast(RescuePointId);
}

void AOWEvacuationRescuePoint::ActivateRescuePoint()
{
    if (!bSecured && RescueVolume)
    {
        RescueVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    }
}

void AOWEvacuationRescuePoint::ResetRescuePoint()
{
    bSecured = false;
    if (RescueVolume)
    {
        RescueVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}
