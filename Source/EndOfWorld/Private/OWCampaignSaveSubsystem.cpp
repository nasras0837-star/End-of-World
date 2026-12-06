#include "OWCampaignSaveSubsystem.h"

#include "Kismet/GameplayStatics.h"
#include "OWCampaignSaveGame.h"
#include "OWPlayerCharacter.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "OWCampaignDirector.h"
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

    SaveObject->SaveFormatVersion = 2;
    SaveObject->ChapterIndex = ChapterIndex;
    SaveObject->CheckpointId = CheckpointId;
    SaveObject->PlayerTransform = Player->GetActorTransform();
    SaveObject->PlayerHealth = Player->GetCurrentHealthForSave();
    SaveObject->UnlockedWeapons = Player->GetUnlockedWeaponsForSave();
    SaveObject->ActiveWeapon = Player->GetActiveWeaponForSave();
    SaveObject->CompletedObjectives = CompletedObjectives;
    if (UOWPlayerUpgradeComponent* Upgrades = Player->GetUpgradeComponent())
    {
        SaveObject->PlayerLevel = Upgrades->GetPlayerLevel();
        SaveObject->PlayerXP = Upgrades->GetCurrentXP();
        SaveObject->AvailableSkillPoints = Upgrades->GetAvailableSkillPoints();
        SaveObject->SelectedClass = Upgrades->GetSelectedClass();
        SaveObject->UnlockedSkills = Upgrades->GetUnlockedSkills();
        SaveObject->EquippedSkillSlots = Upgrades->GetEquippedSkillSlots();
    }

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
    if (!IsValid(SaveObject) || (SaveObject->SaveFormatVersion != 1 && SaveObject->SaveFormatVersion != 2) ||
        SaveObject->CheckpointId.IsNone() || SaveObject->ChapterIndex < 1 ||
        SaveObject->ChapterIndex > 10)
        return false;

    // Restore the campaign director before mutating the player. A present director
    // must accept the saved next beat; otherwise reject the checkpoint as inconsistent.
    bool bFoundCampaignDirector = false;
    if (UWorld* World = GetWorld())
    {
        for (TActorIterator<AOWCampaignDirector> It(World); It; ++It)
        {
            bFoundCampaignDirector = true;
            if (!It->RestoreProgress(SaveObject->ChapterIndex, SaveObject->CheckpointId,
                SaveObject->CompletedObjectives))
            {
                UE_LOG(LogTemp, Error,
                    TEXT("Campaign checkpoint rejected: saved progression does not match the campaign director."));
                return false;
            }
            break;
        }
    }
    if (!bFoundCampaignDirector)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("Checkpoint loaded without a placed CampaignDirector; progression must be restored when the campaign map initializes."));
    }

    Player->SetActorLocationAndRotation(
        SaveObject->PlayerTransform.GetLocation(),
        SaveObject->PlayerTransform.Rotator(),
        false, nullptr, ETeleportType::TeleportPhysics);
    Player->RestoreCampaignState(SaveObject->PlayerHealth,
        SaveObject->UnlockedWeapons, SaveObject->ActiveWeapon,
        SaveObject->SaveFormatVersion >= 2 ? SaveObject->PlayerLevel : 1,
        SaveObject->SaveFormatVersion >= 2 ? SaveObject->PlayerXP : 0,
        SaveObject->SaveFormatVersion >= 2 ? SaveObject->AvailableSkillPoints : 0,
        SaveObject->SaveFormatVersion >= 2 ? SaveObject->SelectedClass : EOWPlayerClass::Vanguard,
        SaveObject->SaveFormatVersion >= 2 ? SaveObject->UnlockedSkills : TArray<EOWPlayerSkill>(),
        SaveObject->SaveFormatVersion >= 2 ? SaveObject->EquippedSkillSlots : TArray<EOWPlayerSkill>());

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
        if (IsValid(Existing) && (Existing->SaveFormatVersion == 1 || Existing->SaveFormatVersion == 2) && Existing->ChapterIndex >= 1 && Existing->ChapterIndex <= 10 && !Existing->CheckpointId.IsNone())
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
    SaveObject->SaveFormatVersion = 2;
    SaveObject->bIsAutoSave = true;
    SaveObject->ChapterIndex = CachedChapterIndex;
    SaveObject->CheckpointId = CachedProgressId;
    SaveObject->PlayerTransform = Player->GetActorTransform();
    SaveObject->PlayerHealth = Player->GetCurrentHealthForSave();
    SaveObject->UnlockedWeapons = Player->GetUnlockedWeaponsForSave();
    SaveObject->ActiveWeapon = Player->GetActiveWeaponForSave();
    SaveObject->CompletedObjectives = CachedCompletedObjectives;
    if (UOWPlayerUpgradeComponent* Upgrades = Player->GetUpgradeComponent())
    {
        SaveObject->PlayerLevel = Upgrades->GetPlayerLevel();
        SaveObject->PlayerXP = Upgrades->GetCurrentXP();
        SaveObject->AvailableSkillPoints = Upgrades->GetAvailableSkillPoints();
        SaveObject->SelectedClass = Upgrades->GetSelectedClass();
        SaveObject->UnlockedSkills = Upgrades->GetUnlockedSkills();
        SaveObject->EquippedSkillSlots = Upgrades->GetEquippedSkillSlots();
    }
    const bool bSaved = UGameplayStatics::SaveGameToSlot(SaveObject, SaveSlotName, SaveUserIndex);
    Player->NotifyAutoSaveCompleted(bSaved);
    return bSaved;
}

void UOWCampaignSaveSubsystem::HandleAutoSaveTimer()
{
    SaveAutoSaveNow();
}
