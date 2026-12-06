#include "OWNoraAllianceProgression.h"

#include "OWCampaignDirector.h"

namespace
{
    const FName NoraTheQueenBeat(TEXT("NoraTheQueen"));
    const FName TurningPointBeat(TEXT("TheTurningPoint"));
    const FName ConversationsBeat(TEXT("TheConversations"));
    const FName VoluntaryChoiceBeat(TEXT("VoluntaryChoice"));
    const FName NewFormationBeat(TEXT("NewFormation"));

    const TArray<FName>& RequiredConversationMilestones()
    {
        static const TArray<FName> Milestones = {
            FName(TEXT("SupremeHistoryDiscussed")),
            FName(TEXT("FutureTimelineDiscussed")),
            FName(TEXT("PinnacleDiscussed")),
            FName(TEXT("AntiGenesisThreatDiscussed"))
        };
        return Milestones;
    }
}

void AOWNoraAllianceProgression::BeginPlay()
{
    Super::BeginPlay();
    if (IsValid(CampaignDirector))
    {
        CampaignDirector->OnBeatStarted.AddUniqueDynamic(this, &AOWNoraAllianceProgression::HandleCampaignBeatStarted);
        RestoreProgressFromCampaign();
    }
}

void AOWNoraAllianceProgression::HandleCampaignBeatStarted(int32 ChapterNumber, FName BeatId, int32 BeatIndex)
{
    if (ChapterNumber == 6) RestoreProgressFromCampaign();
}

void AOWNoraAllianceProgression::RestoreProgressFromCampaign()
{
    if (!IsValid(CampaignDirector) || CampaignDirector->GetCurrentChapterNumber() != 6) return;
    const TArray<FName> Completed = CampaignDirector->GetCompletedBeatIds();
    bNoraDefeated = Completed.Contains(NoraTheQueenBeat);
    bNoraCaptured = Completed.Contains(TurningPointBeat);
    bNoraAllied = Completed.Contains(VoluntaryChoiceBeat);
    bNoraIntegrated = Completed.Contains(NewFormationBeat);
    if (Completed.Contains(ConversationsBeat))
    {
        for (const FName Milestone : RequiredConversationMilestones())
            CompletedConversationMilestones.Add(Milestone);
    }
}

AOWNoraAllianceProgression::AOWNoraAllianceProgression()
{
    PrimaryActorTick.bCanEverTick = false;
}

bool AOWNoraAllianceProgression::IsOnBeat(FName BeatId) const
{
    return IsValid(CampaignDirector) &&
        CampaignDirector->GetCurrentChapterNumber() == 6 &&
        CampaignDirector->GetCurrentBeatId() == BeatId;
}

bool AOWNoraAllianceProgression::CompleteBeat(FName BeatId)
{
    return IsOnBeat(BeatId) && CampaignDirector->CompleteCurrentBeat(BeatId);
}

bool AOWNoraAllianceProgression::NotifyNoraDefeated()
{
    if (bNoraDefeated || !CompleteBeat(NoraTheQueenBeat))
    {
        return false;
    }
    bNoraDefeated = true;
    return true;
}

bool AOWNoraAllianceProgression::ConfirmNoraCaptured()
{
    if (!bNoraDefeated || bNoraCaptured || !CompleteBeat(TurningPointBeat))
    {
        return false;
    }
    bNoraCaptured = true;
    return true;
}

int32 AOWNoraAllianceProgression::GetRemainingConversationMilestones() const
{
    return RequiredConversationMilestones().Num() - CompletedConversationMilestones.Num();
}

bool AOWNoraAllianceProgression::RegisterConversationMilestone(FName MilestoneId)
{
    if (!bNoraCaptured || !IsOnBeat(ConversationsBeat) ||
        !RequiredConversationMilestones().Contains(MilestoneId) ||
        CompletedConversationMilestones.Contains(MilestoneId))
    {
        return false;
    }

    CompletedConversationMilestones.Add(MilestoneId);
    OnConversationProgressChanged.Broadcast(GetRemainingConversationMilestones());
    if (GetRemainingConversationMilestones() == 0)
    {
        if (!CompleteBeat(ConversationsBeat))
        {
            CompletedConversationMilestones.Remove(MilestoneId);
            return false;
        }
    }
    return true;
}

bool AOWNoraAllianceProgression::ConfirmVoluntaryAlliance()
{
    if (!bNoraCaptured || GetRemainingConversationMilestones() != 0 ||
        bNoraAllied || !CompleteBeat(VoluntaryChoiceBeat))
    {
        return false;
    }

    bNoraAllied = true;
    OnNoraVoluntaryAllianceAccepted.Broadcast();
    return true;
}

bool AOWNoraAllianceProgression::ConfirmNewFormation()
{
    if (!bNoraAllied || bNoraIntegrated || !CompleteBeat(NewFormationBeat))
    {
        return false;
    }

    bNoraIntegrated = true;
    OnNoraIntegratedIntoSquad.Broadcast();
    return true;
}
