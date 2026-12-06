#include "OWColossusArtifactPickup.h"

#include "Components/BoxComponent.h"
#include "OWCampaignDirector.h"
#include "OWPlayerCharacter.h"

AOWColossusArtifactPickup::AOWColossusArtifactPickup()
{
    PrimaryActorTick.bCanEverTick = false;
    PickupVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("PickupVolume"));
    SetRootComponent(PickupVolume);
    PickupVolume->SetBoxExtent(FVector(110.0f, 110.0f, 100.0f));
    PickupVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    PickupVolume->SetCollisionObjectType(ECC_WorldDynamic);
    PickupVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    PickupVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    PickupVolume->SetGenerateOverlapEvents(true);
    PickupVolume->OnComponentBeginOverlap.AddDynamic(
        this, &AOWColossusArtifactPickup::HandleBeginOverlap);
}

void AOWColossusArtifactPickup::HandleBeginOverlap(
    UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult)
{
    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(OtherActor);
    if (bCollected || !IsValid(Player) || !IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != 2 ||
        CampaignDirector->GetCurrentBeatId() != FName(TEXT("WhatTheyCameFor")))
    {
        return;
    }

    if (!CampaignDirector->CompleteCurrentBeat(FName(TEXT("WhatTheyCameFor"))))
    {
        return;
    }

    bCollected = true;
    PickupVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    OnArtifactPickupPresentation();
    OnArtifactCollected.Broadcast(true);
}
