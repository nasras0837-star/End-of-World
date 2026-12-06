#include "OWCampaignSaveSubsystem.h"

#include "Kismet/GameplayStatics.h"
#include "OWCampaignSaveGame.h"
#include "OWPlayerCharacter.h"
#include "Engine/World.h"
#include "TimerManager.h"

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

    SaveObject->bIsAutoSave = false;
    const bool bSaved = UGameplayStatics::SaveGameToSlot(SaveObject, SaveSlotName, SaveUserIndex);
    if (bSaved)
    {
        CachedChapterIndex = ChapterIndex;
        CachedProgressId = CheckpointId;
        CachedCompletedObjectives = CompletedObjectives;
    }
    return bSaved;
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
    CachedChapterIndex = SaveObject->ChapterIndex;
    CachedProgressId = SaveObject->CheckpointId;
    CachedCompletedObjectives = SaveObject->CompletedObjectives;
    return true;
}

bool UOWCampaignSaveSubsystem::HasCheckpoint() const
{
    return UGameplayStatics::DoesSaveGameExist(SaveSlotName, SaveUserIndex);
}


void UOWCampaignSaveSubsystem::StartAutoSave(AOWPlayerCharacter* Player)
{
    if (!IsValid(Player) || !GetWorld()) return;
    AutoSavePlayer = Player;
    if (UGameplayStatics::DoesSaveGameExist(SaveSlotName, SaveUserIndex))
    {
        UOWCampaignSaveGame* Existing = Cast<UOWCampaignSaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlotName, SaveUserIndex));
        if (IsValid(Existing) && Existing->SaveFormatVersion == 1 && Existing->ChapterIndex >= 1 && Existing->ChapterIndex <= 10 && !Existing->CheckpointId.IsNone())
        {
            CachedChapterIndex = Existing->ChapterIndex;
            CachedProgressId = Existing->CheckpointId;
            CachedCompletedObjectives = Existing->CompletedObjectives;
        }
    }
    GetWorld()->GetTimerManager().ClearTimer(AutoSaveTimerHandle);
    GetWorld()->GetTimerManager().SetTimer(AutoSaveTimerHandle, this, &UOWCampaignSaveSubsystem::HandleAutoSaveTimer, FMath::Max(10.0f, AutoSaveIntervalSeconds), true);
}

void UOWCampaignSaveSubsystem::StopAutoSave(AOWPlayerCharacter* Player)
{
    if (AutoSavePlayer.Get() != Player) return;
    if (GetWorld()) GetWorld()->GetTimerManager().ClearTimer(AutoSaveTimerHandle);
    AutoSavePlayer.Reset();
}

void UOWCampaignSaveSubsystem::SetAutoSaveProgress(int32 ChapterIndex, FName ProgressId, const TArray<FName>& CompletedObjectives)
{
    if (ChapterIndex < 1 || ChapterIndex > 10 || ProgressId.IsNone()) return;
    CachedChapterIndex = ChapterIndex;
    CachedProgressId = ProgressId;
    CachedCompletedObjectives = CompletedObjectives;
}

bool UOWCampaignSaveSubsystem::SaveAutoSaveNow()
{
    AOWPlayerCharacter* Player = AutoSavePlayer.Get();
    if (!IsValid(Player) || Player->IsDowned() || Player->IsKilled() || CachedProgressId.IsNone() || CachedChapterIndex < 1 || CachedChapterIndex > 10) return false;
    UOWCampaignSaveGame* SaveObject = Cast<UOWCampaignSaveGame>(UGameplayStatics::CreateSaveGameObject(UOWCampaignSaveGame::StaticClass()));
    if (!IsValid(SaveObject)) return false;
    SaveObject->SaveFormatVersion = 1;
    SaveObject->bIsAutoSave = true;
    SaveObject->ChapterIndex = CachedChapterIndex;
    SaveObject->CheckpointId = CachedProgressId;
    SaveObject->PlayerTransform = Player->GetActorTransform();
    SaveObject->PlayerHealth = Player->GetCurrentHealthForSave();
    SaveObject->UnlockedWeapons = Player->GetUnlockedWeaponsForSave();
    SaveObject->ActiveWeapon = Player->GetActiveWeaponForSave();
    SaveObject->CompletedObjectives = CachedCompletedObjectives;
    const bool bSaved = UGameplayStatics::SaveGameToSlot(SaveObject, SaveSlotName, SaveUserIndex);
    Player->NotifyAutoSaveCompleted(bSaved);
    return bSaved;
}

void UOWCampaignSaveSubsystem::HandleAutoSaveTimer()
{
    SaveAutoSaveNow();
}
