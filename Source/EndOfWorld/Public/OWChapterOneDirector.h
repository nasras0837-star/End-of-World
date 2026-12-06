#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWChapterOneDirector.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOWChapterBeatEvent, FName, BeatId, int32, BeatIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOWChapterCompletedEvent);

/**
 * Lightweight, Blueprint-bindable progression controller for the Chapter 1 graybox.
 * Place one instance in the level and connect its events to objectives, streaming,
 * cinematics, and encounter actors. It deliberately does not spawn content itself.
 */
UCLASS()
class ENDOFWORLD_API AOWChapterOneDirector : public AActor
{
    GENERATED_BODY()

public:
    AOWChapterOneDirector();

    UPROPERTY(BlueprintAssignable, Category="Chapter 1|Progression")
    FOWChapterBeatEvent OnBeatStarted;

    UPROPERTY(BlueprintAssignable, Category="Chapter 1|Progression")
    FOWChapterBeatEvent OnBeatCompleted;

    UPROPERTY(BlueprintAssignable, Category="Chapter 1|Progression")
    FOWChapterCompletedEvent OnChapterCompleted;

    UFUNCTION(BlueprintCallable, Category="Chapter 1|Progression")
    void StartChapter();

    /** Complete only the currently active beat. Out-of-order IDs are rejected. */
    UFUNCTION(BlueprintCallable, Category="Chapter 1|Progression")
    bool CompleteBeat(FName BeatId);

    UFUNCTION(BlueprintPure, Category="Chapter 1|Progression")
    FName GetCurrentBeatId() const;

    UFUNCTION(BlueprintPure, Category="Chapter 1|Progression")
    int32 GetCurrentBeatIndex() const { return CurrentBeatIndex; }

    UFUNCTION(BlueprintPure, Category="Chapter 1|Progression")
    bool IsChapterComplete() const { return bChapterComplete; }

    UFUNCTION(BlueprintPure, Category="Chapter 1|Progression")
    TArray<FName> GetBeatSequence() const { return BeatSequence; }

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(EditDefaultsOnly, Category="Chapter 1|Progression")
    TArray<FName> BeatSequence;

    UPROPERTY(VisibleInstanceOnly, Category="Chapter 1|Progression")
    int32 CurrentBeatIndex = INDEX_NONE;

    UPROPERTY(VisibleInstanceOnly, Category="Chapter 1|Progression")
    bool bChapterComplete = false;

    UPROPERTY(VisibleInstanceOnly, Category="Chapter 1|Progression")
    TArray<FName> CompletedBeatIds;
};
