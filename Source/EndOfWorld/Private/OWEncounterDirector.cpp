#include "OWEncounterDirector.h"

#include "Engine/World.h"
#include "OWSupremeInfantry.h"
#include "OWChapterOneCombatArena.h"
#include "OWCampaignDirector.h"
#include "TimerManager.h"

AOWEncounterDirector::AOWEncounterDirector()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AOWEncounterDirector::BeginPlay()
{
    Super::BeginPlay();
    if (bStartAutomatically) StartEncounter();
}

bool AOWEncounterDirector::StartEncounter()
{
    if (bEncounterActive || !GetWorld() || !ValidateEncounter()) return false;
    bEncounterActive = true;
    CurrentWaveIndex = INDEX_NONE;
    SpawnedEnemies.Reset();
    OnEncounterStarted();
    BeginNextWave();
    return true;
}

bool AOWEncounterDirector::ValidateEncounter() const
{
    if (Waves.IsEmpty())
    {
        OnEncounterConfigurationInvalid(NAME_None, INDEX_NONE);
        return false;
    }

    for (const FOWEncounterWave& Wave : Waves)
    {
        if (Wave.WaveId.IsNone() || Wave.Spawns.IsEmpty())
        {
            OnEncounterConfigurationInvalid(Wave.WaveId, INDEX_NONE);
            return false;
        }

        for (int32 SpawnIndex = 0; SpawnIndex < Wave.Spawns.Num(); ++SpawnIndex)
        {
            const FOWEncounterSpawn& Spawn = Wave.Spawns[SpawnIndex];
            if (!Spawn.EnemyClass || Spawn.SpawnTransform.ContainsNaN())
            {
                OnEncounterConfigurationInvalid(Wave.WaveId, SpawnIndex);
                return false;
            }
        }
    }
    return true;
}

int32 AOWEncounterDirector::CountSignatureDifferences(
    const FOWEncounterWave& A, const FOWEncounterWave& B) const
{
    int32 Differences = 0;
    Differences += A.Arena != B.Arena ? 1 : 0;
    Differences += A.Objective != B.Objective ? 1 : 0;
    Differences += A.ThreatDirection != B.ThreatDirection ? 1 : 0;
    Differences += A.Hazard != B.Hazard ? 1 : 0;
    Differences += A.MovementDemand != B.MovementDemand ? 1 : 0;
    Differences += A.SquadOpportunity != B.SquadOpportunity ? 1 : 0;
    return Differences;
}

void AOWEncounterDirector::BeginNextWave()
{
    if (!bEncounterActive) return;
    ++CurrentWaveIndex;
    if (!Waves.IsValidIndex(CurrentWaveIndex))
    {
        bEncounterActive = false;
        GetWorldTimerManager().ClearTimer(PollTimer);
        OnEncounterCompleted();
        OnEncounterCompletedNative.Broadcast();
        if (CampaignDirector && !CampaignBeatId.IsNone())
        {
            CampaignDirector->CompleteCurrentBeat(CampaignBeatId);
        }
        return;
    }

    if (CurrentWaveIndex > 0)
    {
        const FOWEncounterWave& Previous = Waves[CurrentWaveIndex - 1];
        const FOWEncounterWave& Current = Waves[CurrentWaveIndex];
        const int32 Differences = CountSignatureDifferences(Previous, Current);
        if (Differences < FMath::Clamp(MinimumSignatureDifferences, 0, 6))
        {
            OnEncounterVarietyWarning(Previous.WaveId, Current.WaveId, Differences);
        }
    }

    const float Delay = FMath::Max(0.0f, Waves[CurrentWaveIndex].DelayAfterPreviousWave);
    if (Delay > KINDA_SMALL_NUMBER)
    {
        GetWorldTimerManager().SetTimer(WaveTimer, this,
            &AOWEncounterDirector::TelegraphCurrentWave, Delay, false);
    }
    else
    {
        TelegraphCurrentWave();
    }
}

void AOWEncounterDirector::TelegraphCurrentWave()
{
    if (!bEncounterActive || !Waves.IsValidIndex(CurrentWaveIndex)) return;

    const FOWEncounterWave& Wave = Waves[CurrentWaveIndex];
    const float LeadTime = FMath::Max(0.0f, ReinforcementTelegraphLeadTime);
    OnEncounterReinforcementsTelegraphed(Wave.WaveId, CurrentWaveIndex, LeadTime);

    if (LeadTime > KINDA_SMALL_NUMBER)
    {
        GetWorldTimerManager().SetTimer(WaveTimer, this,
            &AOWEncounterDirector::SpawnCurrentWave, LeadTime, false);
    }
    else
    {
        SpawnCurrentWave();
    }
}

void AOWEncounterDirector::SpawnCurrentWave()
{
    if (!bEncounterActive || !Waves.IsValidIndex(CurrentWaveIndex) || !GetWorld()) return;
    CurrentSpawnIndex = 0;
    OnEncounterWaveStarted(Waves[CurrentWaveIndex].WaveId, CurrentWaveIndex);
    OnEncounterSquadOpportunity(Waves[CurrentWaveIndex].WaveId,
        Waves[CurrentWaveIndex].SquadOpportunity);
    GetWorldTimerManager().SetTimer(PollTimer, this,
        &AOWEncounterDirector::PollEncounterCompletion,
        FMath::Max(0.1f, CompletionPollInterval), true);
    PollEncounterCompletion();
}

int32 AOWEncounterDirector::CountLivingEnemies() const
{
    int32 Count = 0;
    for (const AOWSupremeInfantry* Enemy : SpawnedEnemies)
        if (IsValid(Enemy) && !Enemy->IsActorBeingDestroyed()) ++Count;
    return Count;
}

void AOWEncounterDirector::PollEncounterCompletion()
{
    if (!bEncounterActive || !Waves.IsValidIndex(CurrentWaveIndex) || !GetWorld()) return;
    const FOWEncounterWave& Wave = Waves[CurrentWaveIndex];

    while (CurrentSpawnIndex < Wave.Spawns.Num() &&
        CountLivingEnemies() < FMath::Max(1, MaxAliveEnemies))
    {
        const FOWEncounterSpawn& Spawn = Wave.Spawns[CurrentSpawnIndex++];
        // StartEncounter validates every spawn entry before the first wave begins.
        // A named arena marker overrides the fallback authored transform.
        // Telegraph events must make the approach readable before actors spawn.
        FTransform ResolvedTransform = Spawn.SpawnTransform;
        if (SpawnMarkerSource && !Spawn.SpawnMarkerName.IsNone())
        {
            FTransform MarkerTransform;
            if (SpawnMarkerSource->GetSpawnMarkerTransform(Spawn.SpawnMarkerName, MarkerTransform))
            {
                ResolvedTransform = MarkerTransform;
            }
        }
        AOWSupremeInfantry* Enemy = GetWorld()->SpawnActor<AOWSupremeInfantry>(
            Spawn.EnemyClass, ResolvedTransform);
        if (IsValid(Enemy)) SpawnedEnemies.Add(Enemy);
    }

    if (CurrentSpawnIndex >= Wave.Spawns.Num() && CountLivingEnemies() == 0)
    {
        GetWorldTimerManager().ClearTimer(PollTimer);
        BeginNextWave();
    }
}

void AOWEncounterDirector::ResetEncounter()
{
    GetWorldTimerManager().ClearTimer(WaveTimer);
    GetWorldTimerManager().ClearTimer(PollTimer);
    for (AOWSupremeInfantry* Enemy : SpawnedEnemies)
        if (IsValid(Enemy)) Enemy->Destroy();
    SpawnedEnemies.Reset();
    CurrentWaveIndex = INDEX_NONE;
    CurrentSpawnIndex = 0;
    bEncounterActive = false;
}
