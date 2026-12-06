#include "OWCampaignDirector.h"

#include <initializer_list>

#include "Engine/GameInstance.h"
#include "OWCampaignSaveSubsystem.h"

AOWCampaignDirector::AOWCampaignDirector()
{
    PrimaryActorTick.bCanEverTick = false;

    auto AddChapter = [this](int32 Number, const TCHAR* Id, const TCHAR* Title,
        std::initializer_list<const TCHAR*> Beats)
    {
        FOWCampaignChapterDefinition Chapter;
        Chapter.ChapterNumber = Number;
        Chapter.ChapterId = FName(Id);
        Chapter.DisplayName = FText::FromString(Title);
        for (const TCHAR* Beat : Beats)
        {
            Chapter.BeatIds.Add(FName(Beat));
        }
        Chapters.Add(MoveTemp(Chapter));
    };

    AddChapter(1, TEXT("TheDayEarthFell"), TEXT("The Day Earth Fell"), {
        TEXT("CityInvasion"), TEXT("CivilianRescue"), TEXT("LethalAssembles"),
        TEXT("HoldTheLine"), TEXT("ReachMarshall"), TEXT("HelicopterFireSupport"),
        TEXT("ArmoredConvoy"), TEXT("CarrierApproach"), TEXT("InvasionCarrierBoss"),
        TEXT("ChapterAftermath")
    });
    AddChapter(2, TEXT("TheColossus"), TEXT("The Colossus"), {
        TEXT("BrokenPerimeter"), TEXT("EvacuationRoute"), TEXT("FirstSight"),
        TEXT("StudyTheBeast"), TEXT("BreakTheArmor"), TEXT("TheLastStand"),
        TEXT("WhatTheyCameFor")
    });
    AddChapter(3, TEXT("WarMachine"), TEXT("War Machine"), {
        TEXT("ServiceBreach"), TEXT("SilentAlarms"), TEXT("AssemblyLine"),
        TEXT("WarMachineBoss"), TEXT("SearchDirective"), TEXT("BroodsAmbush"),
        TEXT("SofiaTaken"), TEXT("Captive")
    });
    AddChapter(4, TEXT("TheDreadnought"), TEXT("The Dreadnought"), {
        TEXT("CounterstrikeBriefing"), TEXT("UnderTheFlightPath"), TEXT("BoardingRun"),
        TEXT("HangarWar"), TEXT("TheShipMoves"), TEXT("CommandSpine"),
        TEXT("BreakDeploymentGrid"), TEXT("EscapeVector"), TEXT("CommandTrail")
    });
    AddChapter(5, TEXT("TheAbomination"), TEXT("The Abomination"), {
        TEXT("DeadSignal"), TEXT("QuarantineLine"), TEXT("TheRecords"),
        TEXT("ContainmentFailure"), TEXT("TheHuntBegins"), TEXT("Adaptation"),
        TEXT("ContainTheAbomination"), TEXT("WhatTheExperimentsMean")
    });
    AddChapter(6, TEXT("TheQueen"), TEXT("The Queen"), {
        TEXT("TheQueensSignal"), TEXT("OuterCourt"), TEXT("SilentGallery"),
        TEXT("NoraTheQueen"), TEXT("TheTurningPoint"), TEXT("TheConversations"),
        TEXT("VoluntaryChoice"), TEXT("NewFormation")
    });
    AddChapter(7, TEXT("TheBrute"), TEXT("The Brute"), {
        TEXT("TheTrail"), TEXT("TheStronghold"), TEXT("SignsOfSofia"),
        TEXT("TheArena"), TEXT("BroodTheBrute"), TEXT("LethalOpening"),
        TEXT("BroodDefeated"), TEXT("SofiaRescue"), TEXT("BattlefieldConversation"), TEXT("FullSquad")
    });
    AddChapter(8, TEXT("TheWarrior"), TEXT("The Warrior"), {
        TEXT("RelayIntercept"), TEXT("AcrossTheDivide"), TEXT("RelayNetwork"),
        TEXT("ArtemisAppears"), TEXT("TheWarriorsTrial"), TEXT("RelayCollapse"),
        TEXT("LimitedTruth"), TEXT("NextThreat")
    });
    AddChapter(9, TEXT("TheTorturerAndTheExecutioner"),
        TEXT("The Torturer and The Executioner"), {
        TEXT("SilenceFacility"), TEXT("ControlTheField"), TEXT("HelChamber"),
        TEXT("HelDefeated"), TEXT("InterOperationRegroup"), TEXT("ExecutionYard"),
        TEXT("BreakTheFormation"), TEXT("CruelsChallenge"), TEXT("CruelDefeated"),
        TEXT("FinalRoute")
    });
    AddChapter(10, TEXT("Oblivion"), TEXT("Oblivion"), {
        TEXT("FinalOperation"), TEXT("BreakCommandRing"), TEXT("TheCitadel"),
        TEXT("OblivionEncounter"), TEXT("Dominion"), TEXT("TemporalRupture"),
        TEXT("TheLastCommand"), TEXT("OblivionEscapes"), TEXT("FirstOneRevealed"),
        TEXT("TheWarBeyondEarth")
    });
}

int32 AOWCampaignDirector::FindChapterArrayIndex(int32 ChapterNumber) const
{
    for (int32 Index = 0; Index < Chapters.Num(); ++Index)
    {
        if (Chapters[Index].ChapterNumber == ChapterNumber)
        {
            return Index;
        }
    }
    return INDEX_NONE;
}

bool AOWCampaignDirector::StartCampaign(int32 StartingChapterNumber)
{
    bCampaignComplete = false;
    return StartChapter(StartingChapterNumber);
}

bool AOWCampaignDirector::StartChapter(int32 ChapterNumber)
{
    const int32 ChapterIndex = FindChapterArrayIndex(ChapterNumber);
    if (!Chapters.IsValidIndex(ChapterIndex) || Chapters[ChapterIndex].BeatIds.IsEmpty())
    {
        UE_LOG(LogTemp, Warning, TEXT("Campaign Director cannot start chapter %d: missing chapter or beat definitions."), ChapterNumber);
        return false;
    }

    CurrentChapterNumber = ChapterNumber;
    CurrentBeatIndex = 0;
    CompletedBeatIds.Reset();
    bChapterComplete = false;
    bCampaignComplete = false;

    const FOWCampaignChapterDefinition& Chapter = Chapters[ChapterIndex];
    OnChapterStarted.Broadcast(CurrentChapterNumber, Chapter.ChapterId);
    OnBeatStarted.Broadcast(CurrentChapterNumber, Chapter.BeatIds[CurrentBeatIndex], CurrentBeatIndex);

    if (UGameInstance* GI = GetGameInstance())
    {
        if (UOWCampaignSaveSubsystem* Save = GI->GetSubsystem<UOWCampaignSaveSubsystem>())
        {
            Save->SetAutoSaveProgress(CurrentChapterNumber, Chapter.BeatIds[CurrentBeatIndex], CompletedBeatIds);
        }
    }
    return true;
}

bool AOWCampaignDirector::CompleteCurrentBeat(FName BeatId)
{
    if (bChapterComplete || bCampaignComplete || BeatId.IsNone())
    {
        return false;
    }

    const int32 ChapterIndex = FindChapterArrayIndex(CurrentChapterNumber);
    if (!Chapters.IsValidIndex(ChapterIndex) ||
        !Chapters[ChapterIndex].BeatIds.IsValidIndex(CurrentBeatIndex))
    {
        return false;
    }

    const FOWCampaignChapterDefinition& Chapter = Chapters[ChapterIndex];
    const FName ExpectedBeat = Chapter.BeatIds[CurrentBeatIndex];
    if (ExpectedBeat != BeatId)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("Campaign progression rejected beat '%s'; expected '%s' in chapter %d."),
            *BeatId.ToString(), *ExpectedBeat.ToString(), CurrentChapterNumber);
        return false;
    }

    OnBeatCompleted.Broadcast(CurrentChapterNumber, BeatId, CurrentBeatIndex);
    CompletedBeatIds.AddUnique(BeatId);
    ++CurrentBeatIndex;

    const bool bHasNextBeat = Chapter.BeatIds.IsValidIndex(CurrentBeatIndex);
    const FName ProgressId = bHasNextBeat ? Chapter.BeatIds[CurrentBeatIndex] : FName(*FString::Printf(TEXT("CHAPTER_%02d_COMPLETE"), CurrentChapterNumber));

    if (UGameInstance* GI = GetGameInstance())
    {
        if (UOWCampaignSaveSubsystem* Save = GI->GetSubsystem<UOWCampaignSaveSubsystem>())
        {
            Save->SetAutoSaveProgress(CurrentChapterNumber, ProgressId, CompletedBeatIds);
        }
    }

    if (!bHasNextBeat)
    {
        bChapterComplete = true;
        OnChapterCompleted.Broadcast(CurrentChapterNumber, Chapter.ChapterId);
        if (CurrentChapterNumber == 10)
        {
            bCampaignComplete = true;
            OnCampaignCompleted.Broadcast();
        }
        return true;
    }

    OnBeatStarted.Broadcast(CurrentChapterNumber, Chapter.BeatIds[CurrentBeatIndex], CurrentBeatIndex);
    return true;
}

bool AOWCampaignDirector::RestoreProgress(
    int32 ChapterNumber, FName NextBeatId, const TArray<FName>& InCompletedBeatIds)
{
    const int32 ChapterIndex = FindChapterArrayIndex(ChapterNumber);
    if (!Chapters.IsValidIndex(ChapterIndex) || NextBeatId.IsNone())
    {
        return false;
    }

    const FOWCampaignChapterDefinition& Chapter = Chapters[ChapterIndex];
    const FString CompletedMarker = FString::Printf(TEXT("CHAPTER_%02d_COMPLETE"), ChapterNumber);
    const int32 RestoredBeatIndex = Chapter.BeatIds.IndexOfByKey(NextBeatId);
    const bool bRestoringCompletedChapter = NextBeatId == FName(*CompletedMarker);

    if (RestoredBeatIndex == INDEX_NONE && !bRestoringCompletedChapter)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("Campaign Director cannot restore unknown beat '%s' for chapter %d."),
            *NextBeatId.ToString(), ChapterNumber);
        return false;
    }

    // A save must describe the exact completed prefix preceding NextBeatId.
    // This prevents stale, duplicated, out-of-order or cross-chapter objective IDs
    // from silently skipping campaign content during checkpoint restoration.
    const int32 ExpectedCompletedCount = bRestoringCompletedChapter
        ? Chapter.BeatIds.Num()
        : RestoredBeatIndex;
    if (InCompletedBeatIds.Num() != ExpectedCompletedCount)
    {
        UE_LOG(LogTemp, Error,
            TEXT("Campaign checkpoint rejected: chapter %d expected %d completed beats, received %d."),
            ChapterNumber, ExpectedCompletedCount, InCompletedBeatIds.Num());
        return false;
    }

    TSet<FName> UniqueCompletedBeatIds;
    for (int32 Index = 0; Index < ExpectedCompletedCount; ++Index)
    {
        const FName ExpectedCompletedBeat = Chapter.BeatIds[Index];
        const FName SavedCompletedBeat = InCompletedBeatIds[Index];
        if (SavedCompletedBeat != ExpectedCompletedBeat ||
            UniqueCompletedBeatIds.Contains(SavedCompletedBeat))
        {
            UE_LOG(LogTemp, Error,
                TEXT("Campaign checkpoint rejected: completed beat %d does not match chapter %d sequence."),
                Index, ChapterNumber);
            return false;
        }
        UniqueCompletedBeatIds.Add(SavedCompletedBeat);
    }

    CurrentChapterNumber = ChapterNumber;
    CompletedBeatIds = InCompletedBeatIds;
    CurrentBeatIndex = bRestoringCompletedChapter ? Chapter.BeatIds.Num() : RestoredBeatIndex;
    bChapterComplete = bRestoringCompletedChapter;
    bCampaignComplete = bRestoringCompletedChapter && ChapterNumber == 10;

    OnChapterStarted.Broadcast(CurrentChapterNumber, Chapter.ChapterId);
    if (bChapterComplete)
    {
        OnChapterCompleted.Broadcast(CurrentChapterNumber, Chapter.ChapterId);
        if (bCampaignComplete)
        {
            OnCampaignCompleted.Broadcast();
        }
    }
    else
    {
        OnBeatStarted.Broadcast(CurrentChapterNumber,
            Chapter.BeatIds[CurrentBeatIndex], CurrentBeatIndex);
    }

    return true;
}

bool AOWCampaignDirector::StartNextChapter()
{
    if (!bChapterComplete || bCampaignComplete || CurrentChapterNumber < 1 || CurrentChapterNumber >= 10)
    {
        return false;
    }
    return StartChapter(CurrentChapterNumber + 1);
}

FName AOWCampaignDirector::GetCurrentChapterId() const
{
    const int32 ChapterIndex = FindChapterArrayIndex(CurrentChapterNumber);
    return Chapters.IsValidIndex(ChapterIndex) ? Chapters[ChapterIndex].ChapterId : NAME_None;
}

FName AOWCampaignDirector::GetCurrentBeatId() const
{
    const int32 ChapterIndex = FindChapterArrayIndex(CurrentChapterNumber);
    return Chapters.IsValidIndex(ChapterIndex) && Chapters[ChapterIndex].BeatIds.IsValidIndex(CurrentBeatIndex)
        ? Chapters[ChapterIndex].BeatIds[CurrentBeatIndex] : NAME_None;
}
