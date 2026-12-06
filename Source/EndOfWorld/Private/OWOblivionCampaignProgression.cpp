#include "OWOblivionCampaignProgression.h"

#include "OWCampaignDirector.h"

namespace
{
    const FName FinalOperationBeat(TEXT("FinalOperation"));
    const FName BreakCommandRingBeat(TEXT("BreakCommandRing"));
    const FName CitadelBeat(TEXT("TheCitadel"));
    const FName OblivionEncounterBeat(TEXT("OblivionEncounter"));
    const FName DominionBeat(TEXT("Dominion"));
    const FName TemporalRuptureBeat(TEXT("TemporalRupture"));
    const FName LastCommandBeat(TEXT("TheLastCommand"));
    const FName OblivionEscapesBeat(TEXT("OblivionEscapes"));
    const FName FirstOneRevealedBeat(TEXT("FirstOneRevealed"));
    const FName WarBeyondEarthBeat(TEXT("TheWarBeyondEarth"));

    const TArray<FName>& DominionRequirements()
    {
        static const TArray<FName> Values = {
            FName(TEXT("DominionAnchorNorth")),
            FName(TEXT("DominionAnchorSouth"))
        };
        return Values;
    }

    const TArray<FName>& TemporalRequirements()
    {
        static const TArray<FName> Values = {
            FName(TEXT("TemporalRouteStabilized")),
            FName(TEXT("RealThreatIdentified"))
        };
        return Values;
    }

    const TArray<FName>& LastCommandRequirements()
    {
        static const TArray<FName> Values = {
            FName(TEXT("SquadInterruption")),
            FName(TEXT("GenesisSecured")),
            FName(TEXT("MikeFinalSequence"))
        };
        return Values;
    }
}

void AOWOblivionCampaignProgression::BeginPlay()
{
    Super::BeginPlay();
    if (IsValid(CampaignDirector))
    {
        CampaignDirector->OnBeatStarted.AddUniqueDynamic(this, &AOWOblivionCampaignProgression::HandleCampaignBeatStarted);
        RestoreProgressFromCampaign();
    }
}

void AOWOblivionCampaignProgression::HandleCampaignBeatStarted(int32 ChapterNumber, FName BeatId, int32 BeatIndex)
{
    if (ChapterNumber == 10) RestoreProgressFromCampaign();
}

void AOWOblivionCampaignProgression::RestoreProgressFromCampaign()
{
    if (!IsValid(CampaignDirector) || CampaignDirector->GetCurrentChapterNumber() != 10) return;
    const TArray<FName> Completed = CampaignDirector->GetCompletedBeatIds();
    bFinalOperationStarted = Completed.Contains(FinalOperationBeat);
    bCommandRingBreached = Completed.Contains(BreakCommandRingBeat);
    bCitadelReached = Completed.Contains(CitadelBeat);
    bEncounterActivated = Completed.Contains(OblivionEncounterBeat);
    bOblivionEscaped = Completed.Contains(OblivionEscapesBeat);
    bFirstOneRevealed = Completed.Contains(FirstOneRevealedBeat);
    bEpilogueComplete = Completed.Contains(WarBeyondEarthBeat);
    if (Completed.Contains(DominionBeat))
    {
        DominionAnchors.Add(FName(TEXT("DominionAnchorNorth")));
        DominionAnchors.Add(FName(TEXT("DominionAnchorSouth")));
    }
    if (Completed.Contains(TemporalRuptureBeat))
    {
        TemporalObjectives.Add(FName(TEXT("TemporalRouteStabilized")));
        TemporalObjectives.Add(FName(TEXT("RealThreatIdentified")));
    }
    if (Completed.Contains(LastCommandBeat))
    {
        LastCommandActions.Add(FName(TEXT("SquadInterruption")));
        LastCommandActions.Add(FName(TEXT("GenesisSecured")));
        LastCommandActions.Add(FName(TEXT("MikeFinalSequence")));
    }
}

AOWOblivionCampaignProgression::AOWOblivionCampaignProgression()
{
    PrimaryActorTick.bCanEverTick = false;
}

bool AOWOblivionCampaignProgression::IsOnBeat(FName BeatId) const
{
    return IsValid(CampaignDirector) &&
        CampaignDirector->GetCurrentChapterNumber() == 10 &&
        CampaignDirector->GetCurrentBeatId() == BeatId;
}

bool AOWOblivionCampaignProgression::CompleteBeat(FName BeatId)
{
    return IsOnBeat(BeatId) && CampaignDirector->CompleteCurrentBeat(BeatId);
}

int32 AOWOblivionCampaignProgression::RemainingFor(
    const TSet<FName>& Completed, const TArray<FName>& Required) const
{
    return FMath::Max(0, Required.Num() - Completed.Num());
}

bool AOWOblivionCampaignProgression::ConfirmFinalOperationStarted()
{
    if (bFinalOperationStarted || !CompleteBeat(FinalOperationBeat)) return false;
    bFinalOperationStarted = true;
    OnFinalOperationStarted();
    return true;
}

bool AOWOblivionCampaignProgression::RegisterCommandRingNodeDisabled(FName NodeId)
{
    static const TArray<FName> RequiredNodes = {
        FName(TEXT("CommandRingNorth")),
        FName(TEXT("CommandRingSouth")),
        FName(TEXT("CommandRingCore"))
    };
    if (!bFinalOperationStarted || !IsOnBeat(BreakCommandRingBeat) ||
        !RequiredNodes.Contains(NodeId) || CommandRingNodes.Contains(NodeId)) return false;

    CommandRingNodes.Add(NodeId);
    const int32 Remaining = RemainingFor(CommandRingNodes, RequiredNodes);
    OnBossPhaseActionAccepted.Broadcast(NodeId, Remaining);
    if (Remaining == 0)
    {
        if (!CompleteBeat(BreakCommandRingBeat))
        {
            CommandRingNodes.Remove(NodeId);
            return false;
        }
        bCommandRingBreached = true;
        OnCommandRingBreached();
    }
    return true;
}

bool AOWOblivionCampaignProgression::ConfirmCitadelReached()
{
    if (!bCommandRingBreached || bCitadelReached || !CompleteBeat(CitadelBeat)) return false;
    bCitadelReached = true;
    OnCitadelReached();
    return true;
}

bool AOWOblivionCampaignProgression::BeginOblivionEncounter()
{
    if (!bCitadelReached || bEncounterActivated || !CompleteBeat(OblivionEncounterBeat))
    {
        return false;
    }
    bEncounterActivated = true;
    OnOblivionEncounterActivated();
    return true;
}

bool AOWOblivionCampaignProgression::RegisterDominionAnchorDisabled(FName AnchorId)
{
    if (!bEncounterActivated || !IsOnBeat(DominionBeat) ||
        !DominionRequirements().Contains(AnchorId) || DominionAnchors.Contains(AnchorId))
    {
        return false;
    }

    DominionAnchors.Add(AnchorId);
    const int32 Remaining = RemainingFor(DominionAnchors, DominionRequirements());
    OnBossPhaseActionAccepted.Broadcast(AnchorId, Remaining);
    if (Remaining == 0 && !CompleteBeat(DominionBeat))
    {
        DominionAnchors.Remove(AnchorId);
        return false;
    }
    return true;
}

bool AOWOblivionCampaignProgression::RegisterTemporalRuptureObjective(FName ObjectiveId)
{
    if (!IsOnBeat(TemporalRuptureBeat) ||
        !TemporalRequirements().Contains(ObjectiveId) ||
        TemporalObjectives.Contains(ObjectiveId))
    {
        return false;
    }

    TemporalObjectives.Add(ObjectiveId);
    const int32 Remaining = RemainingFor(TemporalObjectives, TemporalRequirements());
    OnBossPhaseActionAccepted.Broadcast(ObjectiveId, Remaining);
    if (Remaining == 0 && !CompleteBeat(TemporalRuptureBeat))
    {
        TemporalObjectives.Remove(ObjectiveId);
        return false;
    }
    return true;
}

bool AOWOblivionCampaignProgression::RegisterLastCommandAction(FName ActionId)
{
    if (!IsOnBeat(LastCommandBeat) ||
        !LastCommandRequirements().Contains(ActionId) ||
        LastCommandActions.Contains(ActionId))
    {
        return false;
    }

    LastCommandActions.Add(ActionId);
    const int32 Remaining = RemainingFor(LastCommandActions, LastCommandRequirements());
    OnBossPhaseActionAccepted.Broadcast(ActionId, Remaining);
    if (Remaining == 0 && !CompleteBeat(LastCommandBeat))
    {
        LastCommandActions.Remove(ActionId);
        return false;
    }
    return true;
}

bool AOWOblivionCampaignProgression::NotifyOblivionEscaped()
{
    if (bOblivionEscaped || !CompleteBeat(OblivionEscapesBeat))
    {
        return false;
    }
    bOblivionEscaped = true;
    OnOblivionEscapedPresentation();
    return true;
}

bool AOWOblivionCampaignProgression::ConfirmFirstOneRevealed()
{
    if (!bOblivionEscaped || bFirstOneRevealed ||
        !CompleteBeat(FirstOneRevealedBeat))
    {
        return false;
    }
    bFirstOneRevealed = true;
    OnFirstOneRevelation();
    return true;
}

bool AOWOblivionCampaignProgression::ConfirmWarBeyondEarthEpilogue()
{
    if (!bFirstOneRevealed || bEpilogueComplete ||
        !CompleteBeat(WarBeyondEarthBeat))
    {
        return false;
    }
    bEpilogueComplete = true;
    return true;
}
