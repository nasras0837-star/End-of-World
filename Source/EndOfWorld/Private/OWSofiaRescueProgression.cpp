#include "OWSofiaRescueProgression.h"

#include "OWCampaignDirector.h"

namespace
{
    const FName BroodEncounterBeat(TEXT("BroodTheBrute"));
    const FName LethalOpeningBeat(TEXT("LethalOpening"));
    const FName BroodDefeatedBeat(TEXT("BroodDefeated"));
    const FName SofiaRescueBeat(TEXT("SofiaRescue"));
    const FName BattlefieldConversationBeat(TEXT("BattlefieldConversation"));
    const FName FullSquadBeat(TEXT("FullSquad"));

    const TArray<FName>& RequiredOpeningActions()
    {
        static const TArray<FName> Actions = {
            FName(TEXT("AndreInterrupt")),
            FName(TEXT("MarcelloExposesArmor")),
            FName(TEXT("HankDisablesRestraints")),
            FName(TEXT("NoraCountersTechnique"))
        };
        return Actions;
    }
}

void AOWSofiaRescueProgression::BeginPlay()
{
    Super::BeginPlay();
    if (IsValid(CampaignDirector))
    {
        CampaignDirector->OnBeatStarted.AddUniqueDynamic(this, &AOWSofiaRescueProgression::HandleCampaignBeatStarted);
        RestoreProgressFromCampaign();
    }
}

void AOWSofiaRescueProgression::HandleCampaignBeatStarted(int32 ChapterNumber, FName BeatId, int32 BeatIndex)
{
    if (ChapterNumber == 7) RestoreProgressFromCampaign();
}

void AOWSofiaRescueProgression::RestoreProgressFromCampaign()
{
    if (!IsValid(CampaignDirector) || CampaignDirector->GetCurrentChapterNumber() != 7) return;
    const TArray<FName> Completed = CampaignDirector->GetCompletedBeatIds();
    bBroodEncounterStarted = Completed.Contains(BroodEncounterBeat);
    bBroodDefeated = Completed.Contains(BroodDefeatedBeat);
    bSofiaFreed = Completed.Contains(SofiaRescueBeat);
    bConversationComplete = Completed.Contains(BattlefieldConversationBeat);
    bFullSquadRestored = Completed.Contains(FullSquadBeat);
}

AOWSofiaRescueProgression::AOWSofiaRescueProgression()
{
    PrimaryActorTick.bCanEverTick = false;
}

bool AOWSofiaRescueProgression::IsOnBeat(FName BeatId) const
{
    return IsValid(CampaignDirector) &&
        CampaignDirector->GetCurrentChapterNumber() == 7 &&
        CampaignDirector->GetCurrentBeatId() == BeatId;
}

bool AOWSofiaRescueProgression::CompleteBeat(FName BeatId) const
{
    return IsOnBeat(BeatId) && CampaignDirector->CompleteCurrentBeat(BeatId);
}

bool AOWSofiaRescueProgression::BeginBroodEncounterBeat()
{
    if (bBroodEncounterStarted || !CompleteBeat(BroodEncounterBeat))
    {
        return false;
    }
    bBroodEncounterStarted = true;
    OnBroodEncounterActivated.Broadcast();
    return true;
}

int32 AOWSofiaRescueProgression::GetRemainingOpeningActions() const
{
    return RequiredOpeningActions().Num() - CompletedOpeningActions.Num();
}

bool AOWSofiaRescueProgression::RegisterLethalOpeningAction(FName ActionId)
{
    if (!bBroodEncounterStarted || bBroodDefeated || !IsOnBeat(LethalOpeningBeat) ||
        !RequiredOpeningActions().Contains(ActionId) ||
        CompletedOpeningActions.Contains(ActionId))
    {
        return false;
    }

    CompletedOpeningActions.Add(ActionId);
    OnLethalOpeningProgress.Broadcast(GetRemainingOpeningActions());
    if (GetRemainingOpeningActions() == 0 &&
        !CampaignDirector->CompleteCurrentBeat(LethalOpeningBeat))
    {
        CompletedOpeningActions.Remove(ActionId);
        return false;
    }
    return true;
}

bool AOWSofiaRescueProgression::NotifyBroodDefeated()
{
    if (bBroodDefeated || !IsValid(CampaignDirector) ||
        !CampaignDirector->GetCompletedBeatIds().Contains(LethalOpeningBeat) ||
        !CompleteBeat(BroodDefeatedBeat))
    {
        return false;
    }
    bBroodDefeated = true;
    return true;
}

bool AOWSofiaRescueProgression::ConfirmSofiaFreed()
{
    if (!bBroodDefeated || bSofiaFreed || !CompleteBeat(SofiaRescueBeat))
    {
        return false;
    }
    bSofiaFreed = true;
    OnSofiaFreed.Broadcast();
    return true;
}

bool AOWSofiaRescueProgression::ConfirmBattlefieldConversation()
{
    if (!bSofiaFreed || bConversationComplete ||
        !CompleteBeat(BattlefieldConversationBeat))
    {
        return false;
    }
    bConversationComplete = true;
    return true;
}

bool AOWSofiaRescueProgression::ConfirmFullSquadRestored()
{
    if (!bConversationComplete || bFullSquadRestored || !CompleteBeat(FullSquadBeat))
    {
        return false;
    }
    bFullSquadRestored = true;
    OnFullSquadRestored.Broadcast();
    return true;
}
