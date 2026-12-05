#include "OWCheckpointTrigger.h"

#include "Components/BoxComponent.h"
#include "Engine/GameInstance.h"
#include "OWCampaignSaveSubsystem.h"
#include "OWPlayerCharacter.h"

AOWCheckpointTrigger::AOWCheckpointTrigger()
{
    PrimaryActorTick.bCanEverTick = false;
    TriggerVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("CheckpointTrigger"));
    SetRootComponent(TriggerVolume);
    TriggerVolume->SetBoxExtent(FVector(180.0f, 180.0f, 120.0f));
    TriggerVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    TriggerVolume->SetCollisionObjectType(ECC_WorldDynamic);
    TriggerVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    TriggerVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    TriggerVolume->SetGenerateOverlapEvents(true);
    TriggerVolume->OnComponentBeginOverlap.AddDynamic(
        this, &AOWCheckpointTrigger::HandleBeginOverlap);
}

void AOWCheckpointTrigger::HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    if (bHasSaved || CheckpointId.IsNone()) return;
    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(OtherActor);
    if (!IsValid(Player)) return;

    UGameInstance* GameInstance = GetGameInstance();
    UOWCampaignSaveSubsystem* SaveSubsystem = IsValid(GameInstance)
        ? GameInstance->GetSubsystem<UOWCampaignSaveSubsystem>() : nullptr;
    const bool bSuccess = IsValid(SaveSubsystem) &&
        SaveSubsystem->SaveCheckpoint(Player, CheckpointId, ChapterIndex, CompletedObjectives);
    if (bSuccess) bHasSaved = true;
    OnCheckpointSaved(CheckpointId, bSuccess);
}
