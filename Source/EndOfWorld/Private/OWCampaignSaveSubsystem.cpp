#include "OWCampaignSaveSubsystem.h"

#include "Kismet/GameplayStatics.h"
#include "OWCampaignSaveGame.h"
#include "OWPlayerCharacter.h"

const FString UOWCampaignSaveSubsystem::SaveSlotName = TEXT("END_OF_WORLD_CAMPAIGN");

bool UOWCampaignSaveSubsystem::SaveCheckpoint(AOWPlayerCharacter* Player,
    FName CheckpointId, int32 ChapterIndex, const TArray<FName>& CompletedObjectives)
{
    if (!IsValid(Player) || CheckpointId.IsNone() || ChapterIndex < 1 || ChapterIndex > 10)
        return false;

    UOWCampaignSaveGame* SaveObject = Cast<UOWCampaignSaveGame>(
        UGameplayStatics::CreateSaveGameObject(UOWCampaignSaveGame::StaticClass()));
    if (!IsValid(SaveObject)) return false;

    SaveObject->SaveFormatVersion = 1;
    SaveObject->ChapterIndex = ChapterIndex;
    SaveObject->CheckpointId = CheckpointId;
    SaveObject->PlayerTransform = Player->GetActorTransform();
    SaveObject->PlayerHealth = Player->GetCurrentHealthForSave();
    SaveObject->UnlockedWeapons = Player->GetUnlockedWeaponsForSave();
    SaveObject->ActiveWeapon = Player->GetActiveWeaponForSave();
    SaveObject->CompletedObjectives = CompletedObjectives;

    return UGameplayStatics::SaveGameToSlot(SaveObject, SaveSlotName, SaveUserIndex);
}

bool UOWCampaignSaveSubsystem::LoadLatestCheckpoint(AOWPlayerCharacter* Player,
    FName& OutCheckpointId, int32& OutChapterIndex,
    TArray<FName>& OutCompletedObjectives)
{
    if (!IsValid(Player) || !UGameplayStatics::DoesSaveGameExist(SaveSlotName, SaveUserIndex))
        return false;

    UOWCampaignSaveGame* SaveObject = Cast<UOWCampaignSaveGame>(
        UGameplayStatics::LoadGameFromSlot(SaveSlotName, SaveUserIndex));
    if (!IsValid(SaveObject) || SaveObject->SaveFormatVersion != 1 ||
        SaveObject->CheckpointId.IsNone() || SaveObject->ChapterIndex < 1 ||
        SaveObject->ChapterIndex > 10)
        return false;

    Player->SetActorLocationAndRotation(
        SaveObject->PlayerTransform.GetLocation(),
        SaveObject->PlayerTransform.Rotator(),
        false, nullptr, ETeleportType::TeleportPhysics);
    Player->RestoreCampaignState(SaveObject->PlayerHealth,
        SaveObject->UnlockedWeapons, SaveObject->ActiveWeapon);

    OutCheckpointId = SaveObject->CheckpointId;
    OutChapterIndex = SaveObject->ChapterIndex;
    OutCompletedObjectives = SaveObject->CompletedObjectives;
    return true;
}

bool UOWCampaignSaveSubsystem::HasCheckpoint() const
{
    return UGameplayStatics::DoesSaveGameExist(SaveSlotName, SaveUserIndex);
}
