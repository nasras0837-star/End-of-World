#include "OWColossusPerimeterObjective.h"

#include "Components/BoxComponent.h"
#include "OWCampaignDirector.h"
#include "OWEncounterDirector.h"
#include "OWPlayerCharacter.h"

AOWColossusPerimeterObjective::AOWColossusPerimeterObjective()
{
    PrimaryActorTick.bCanEverTick = false;

    StartVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("PerimeterStartVolume"));
    SetRootComponent(StartVolume);
    StartVolume->SetBoxExtent(FVector(500.0f, 900.0f, 250.0f));
    StartVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    StartVolume->SetCollisionObjectType(ECC_WorldDynamic);
    StartVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    StartVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    StartVolume->SetGenerateOverlapEvents(true);
    StartVolume->OnComponentBeginOverlap.AddDynamic(
        this, &AOWColossusPerimeterObjective::HandleStartVolumeOverlap);
}

bool AOWColossusPerimeterObjective::BeginPerimeterDefense()
{
    if (bDefenseActive || bPerimeterSecured ||
        !IsValid(CampaignDirector) || !IsValid(PerimeterEncounter) ||
        CampaignDirector->GetCurrentChapterNumber() != 2 ||
        CampaignDirector->GetCurrentBeatId() != RequiredBeatId ||
        RequiredBeatId != FName(TEXT("BrokenPerimeter")) ||
        PerimeterEncounter->IsEncounterActive())
    {
        OnPerimeterStartRejected.Broadcast();
        return false;
    }

    PerimeterEncounter->OnEncounterCompletedNative.AddUniqueDynamic(
        this, &AOWColossusPerimeterObjective::HandleEncounterCompleted);

    if (!PerimeterEncounter->StartEncounter())
    {
        PerimeterEncounter->OnEncounterCompletedNative.RemoveDynamic(
            this, &AOWColossusPerimeterObjective::HandleEncounterCompleted);
        OnPerimeterStartRejected.Broadcast();
        return false;
    }

    bDefenseActive = true;
    OnPerimeterDefenseStarted.Broadcast();
    return true;
}

void AOWColossusPerimeterObjective::HandleStartVolumeOverlap(
    UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (!Cast<AOWPlayerCharacter>(OtherActor))
    {
        return;
    }

    BeginPerimeterDefense();
}

void AOWColossusPerimeterObjective::HandleEncounterCompleted()
{
    if (!bDefenseActive || bPerimeterSecured || !IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != 2 ||
        CampaignDirector->GetCurrentBeatId() != RequiredBeatId ||
        !CampaignDirector->CompleteCurrentBeat(RequiredBeatId))
    {
        return;
    }

    bDefenseActive = false;
    bPerimeterSecured = true;
    StartVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    OnPerimeterSecured.Broadcast();
}
