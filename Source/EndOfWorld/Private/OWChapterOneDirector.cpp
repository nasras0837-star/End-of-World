#include "OWChapterOneDirector.h"

AOWChapterOneDirector::AOWChapterOneDirector()
{
    PrimaryActorTick.bCanEverTick = false;

    BeatSequence = {
        TEXT("CityInvasion"),
        TEXT("CivilianRescue"),
        TEXT("LethalAssembles"),
        TEXT("HoldTheLine"),
        TEXT("HelicopterFireSupport"),
        TEXT("ArmoredConvoy"),
        TEXT("CarrierApproach"),
        TEXT("InvasionCarrierBoss")
    };
}

void AOWChapterOneDirector::BeginPlay()
{
    Super::BeginPlay();
    StartChapter();
}

void AOWChapterOneDirector::StartChapter()
{
    if (BeatSequence.IsEmpty())
    {
        UE_LOG(LogTemp, Warning, TEXT("Chapter 1 Director has no beats configured."));
        return;
    }

    CurrentBeatIndex = 0;
    bChapterComplete = false;
    OnBeatStarted.Broadcast(BeatSequence[CurrentBeatIndex], CurrentBeatIndex);
}

bool AOWChapterOneDirector::CompleteBeat(FName BeatId)
{
    if (bChapterComplete || !BeatSequence.IsValidIndex(CurrentBeatIndex))
    {
        return false;
    }

    if (BeatSequence[CurrentBeatIndex] != BeatId)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("Chapter 1 progression rejected out-of-order beat '%s'. Current beat is '%s'."),
            *BeatId.ToString(), *BeatSequence[CurrentBeatIndex].ToString());
        return false;
    }

    OnBeatCompleted.Broadcast(BeatId, CurrentBeatIndex);
    ++CurrentBeatIndex;

    if (!BeatSequence.IsValidIndex(CurrentBeatIndex))
    {
        bChapterComplete = true;
        OnChapterCompleted.Broadcast();
        return true;
    }

    OnBeatStarted.Broadcast(BeatSequence[CurrentBeatIndex], CurrentBeatIndex);
    return true;
}

FName AOWChapterOneDirector::GetCurrentBeatId() const
{
    return BeatSequence.IsValidIndex(CurrentBeatIndex)
        ? BeatSequence[CurrentBeatIndex]
        : NAME_None;
}
