#include "OWAbominationAdaptationDirector.h"

#include "OWCampaignDirector.h"

AOWAbominationAdaptationDirector::AOWAbominationAdaptationDirector()
{
    PrimaryActorTick.bCanEverTick = false;
    StrategyRules = {
        { FName(TEXT("SustainedRangedFire")), 3, FName(TEXT("ArmoredApproach")) },
        { FName(TEXT("RepeatedMelee")), 2, FName(TEXT("CounterLunge")) },
        { FName(TEXT("ExplosivePressure")), 2, FName(TEXT("RapidDisplacement")) }
    };
}

bool AOWAbominationAdaptationDirector::BeginAdaptationTracking()
{
    if (bTracking || bComplete || !IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != 5 ||
        CampaignDirector->GetCurrentBeatId() != FName(TEXT("Adaptation")) ||
        StrategyRules.Num() < 2)
    {
        return false;
    }

    TSet<FName> UniqueIds;
    for (const FOWAbominationStrategyRule& Rule : StrategyRules)
    {
        if (Rule.StrategyId.IsNone() || Rule.AdaptationResponseId.IsNone() ||
            Rule.UsesBeforeAdaptation < 1 || UniqueIds.Contains(Rule.StrategyId))
        {
            return false;
        }
        UniqueIds.Add(Rule.StrategyId);
    }

    bTracking = true;
    OnAbominationAdaptationStarted();
    return true;
}

bool AOWAbominationAdaptationDirector::RecordPlayerStrategy(FName StrategyId)
{
    if (!bTracking || bComplete || StrategyId.IsNone() ||
        !IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != 5 ||
        CampaignDirector->GetCurrentBeatId() != FName(TEXT("Adaptation")))
    {
        return false;
    }

    const FOWAbominationStrategyRule* Rule = StrategyRules.FindByPredicate(
        [StrategyId](const FOWAbominationStrategyRule& Candidate)
        {
            return Candidate.StrategyId == StrategyId;
        });
    if (!Rule || AdaptedStrategies.Contains(StrategyId))
    {
        return false;
    }

    int32& UseCount = StrategyUseCounts.FindOrAdd(StrategyId);
    ++UseCount;
    if (UseCount < Rule->UsesBeforeAdaptation)
    {
        return true;
    }

    AdaptedStrategies.Add(StrategyId);
    OnAdaptationTriggered.Broadcast(StrategyId, Rule->AdaptationResponseId,
        AdaptedStrategies.Num());
    OnAbominationAdapted(StrategyId, Rule->AdaptationResponseId);

    if (AdaptedStrategies.Num() == StrategyRules.Num())
    {
        if (!CampaignDirector->CompleteCurrentBeat(FName(TEXT("Adaptation"))))
        {
            AdaptedStrategies.Remove(StrategyId);
            return false;
        }
        bComplete = true;
        bTracking = false;
    }
    return true;
}
