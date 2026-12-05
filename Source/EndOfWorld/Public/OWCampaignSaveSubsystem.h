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

private:
    static const FString SaveSlotName;
    static constexpr int32 SaveUserIndex = 0;
};
