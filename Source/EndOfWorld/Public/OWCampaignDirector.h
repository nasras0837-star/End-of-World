#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWCampaignDirector.generated.h"

USTRUCT(BlueprintType)
struct FOWCampaignChapterDefinition
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Campaign")
    int32 ChapterNumber = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Campaign")
    FName ChapterId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Campaign")
    FText DisplayName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Campaign|Progression")
    TArray<FName> BeatIds;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOWCampaignChapterEvent, int32, ChapterNumber, FName, ChapterId);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOWCampaignBeatEvent, int32, ChapterNumber, FName, BeatId, int32, BeatIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOWCampaignCompletedEvent);

/**
 * Data-driven ten-chapter progression framework.
 * It signals authored content through Blueprint events; it does not create levels,
 * spawn encounters, or automatically travel between maps.
 */
UCLASS()
class ENDOFWORLD_API AOWCampaignDirector : public AActor
{
    GENERATED_BODY()

public:
    AOWCampaignDirector();

    UPROPERTY(BlueprintAssignable, Category="Campaign|Events")
    FOWCampaignChapterEvent OnChapterStarted;

    UPROPERTY(BlueprintAssignable, Category="Campaign|Events")
    FOWCampaignBeatEvent OnBeatStarted;

    UPROPERTY(BlueprintAssignable, Category="Campaign|Events")
    FOWCampaignBeatEvent OnBeatCompleted;

    UPROPERTY(BlueprintAssignable, Category="Campaign|Events")
    FOWCampaignChapterEvent OnChapterCompleted;

    UPROPERTY(BlueprintAssignable, Category="Campaign|Events")
    FOWCampaignCompletedEvent OnCampaignCompleted;

    UFUNCTION(BlueprintCallable, Category="Campaign|Progression")
    bool StartCampaign(int32 StartingChapterNumber = 1);

    UFUNCTION(BlueprintCallable, Category="Campaign|Progression")
    bool StartChapter(int32 ChapterNumber);

    UFUNCTION(BlueprintCallable, Category="Campaign|Progression")
    bool CompleteCurrentBeat(FName BeatId);

    UFUNCTION(BlueprintCallable, Category="Campaign|Progression")
    bool StartNextChapter();

    /** Restore campaign progression after a save subsystem successfully loads a checkpoint. */
    UFUNCTION(BlueprintCallable, Category="Campaign|Progression")
    bool RestoreProgress(int32 ChapterNumber, FName NextBeatId,
        const TArray<FName>& InCompletedBeatIds);

    UFUNCTION(BlueprintPure, Category="Campaign|Progression")
    int32 GetCurrentChapterNumber() const { return CurrentChapterNumber; }

    UFUNCTION(BlueprintPure, Category="Campaign|Progression")
    FName GetCurrentChapterId() const;

    UFUNCTION(BlueprintPure, Category="Campaign|Progression")
    FName GetCurrentBeatId() const;

    UFUNCTION(BlueprintPure, Category="Campaign|Progression")
    int32 GetCurrentBeatIndex() const { return CurrentBeatIndex; }

    UFUNCTION(BlueprintPure, Category="Campaign|Progression")
    bool IsChapterComplete() const { return bChapterComplete; }

    UFUNCTION(BlueprintPure, Category="Campaign|Progression")
    bool IsCampaignComplete() const { return bCampaignComplete; }

    UFUNCTION(BlueprintPure, Category="Campaign|Progression")
    TArray<FName> GetCompletedBeatIds() const { return CompletedBeatIds; }

    UFUNCTION(BlueprintPure, Category="Campaign|Configuration")
    TArray<FOWCampaignChapterDefinition> GetChapterDefinitions() const { return Chapters; }

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Campaign|Configuration")
    TArray<FOWCampaignChapterDefinition> Chapters;

private:
    int32 FindChapterArrayIndex(int32 ChapterNumber) const;

    UPROPERTY(VisibleInstanceOnly, Category="Campaign|Progression")
    int32 CurrentChapterNumber = 0;

    UPROPERTY(VisibleInstanceOnly, Category="Campaign|Progression")
    int32 CurrentBeatIndex = INDEX_NONE;

    UPROPERTY(VisibleInstanceOnly, Category="Campaign|Progression")
    bool bChapterComplete = false;

    UPROPERTY(VisibleInstanceOnly, Category="Campaign|Progression")
    bool bCampaignComplete = false;

    UPROPERTY(VisibleInstanceOnly, Category="Campaign|Progression")
    TArray<FName> CompletedBeatIds;
};
