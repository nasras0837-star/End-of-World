#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "OWCampaignSaveSubsystem.generated.h"

class AOWPlayerCharacter;

UCLASS()
class ENDOFWORLD_API UOWCampaignSaveSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="Campaign|Save")
    bool SaveCheckpoint(AOWPlayerCharacter* Player, FName CheckpointId,
        int32 ChapterIndex, const TArray<FName>& CompletedObjectives);

    UFUNCTION(BlueprintCallable, Category="Campaign|Save")
    bool LoadLatestCheckpoint(AOWPlayerCharacter* Player, FName& OutCheckpointId,
        int32& OutChapterIndex, TArray<FName>& OutCompletedObjectives);

    UFUNCTION(BlueprintCallable, Category="Campaign|Save")
    bool HasCheckpoint() const;

    UFUNCTION(BlueprintCallable, Category="Campaign|Save|Auto")
    void StartAutoSave(AOWPlayerCharacter* Player);
    UFUNCTION(BlueprintCallable, Category="Campaign|Save|Auto")
    void StopAutoSave(AOWPlayerCharacter* Player);
    UFUNCTION(BlueprintCallable, Category="Campaign|Save|Auto")
    void SetAutoSaveProgress(int32 ChapterIndex, FName ProgressId, const TArray<FName>& CompletedObjectives);
    UFUNCTION(BlueprintCallable, Category="Campaign|Save|Auto")
    bool SaveAutoSaveNow();
    UFUNCTION(BlueprintPure, Category="Campaign|Save|Auto")
    float GetAutoSaveInterval() const { return AutoSaveIntervalSeconds; }

private:
    void HandleAutoSaveTimer();
    UPROPERTY(EditDefaultsOnly, Category="Campaign|Save|Auto", meta=(ClampMin="10.0"))
    float AutoSaveIntervalSeconds = 60.0f;
    TWeakObjectPtr<AOWPlayerCharacter> AutoSavePlayer;
    FTimerHandle AutoSaveTimerHandle;
    int32 CachedChapterIndex = 1;
    FName CachedProgressId = FName(TEXT("AUTOSAVE_CHAPTER_1"));
    TArray<FName> CachedCompletedObjectives;
    static const FString SaveSlotName;
    static constexpr int32 SaveUserIndex = 0;
};
