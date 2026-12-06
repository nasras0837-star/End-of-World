#include "OWEncounterDirector.h"

#include "Engine/World.h"
#include "OWSupremeInfantry.h"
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
    if (bEncounterActive || Waves.IsEmpty() || !GetWorld()) return false;
    bEncounterActive = true;
    CurrentWaveIndex = INDEX_NONE;
    SpawnedEnemies.Reset();
    OnEncounterStarted();
    BeginNextWave();
    return true;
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
        return;
    }

    const float Delay = FMath::Max(0.0f, Waves[CurrentWaveIndex].DelayAfterPreviousWave);
    if (Delay > KINDA_SMALL_NUMBER)
        GetWorldTimerManager().SetTimer(WaveTimer, this,
            &AOWEncounterDirector::SpawnCurrentWave, Delay, false);
    else
        SpawnCurrentWave();
}

void AOWEncounterDirector::SpawnCurrentWave()
{
    if (!bEncounterActive || !Waves.IsValidIndex(CurrentWaveIndex) || !GetWorld()) return;
    CurrentSpawnIndex = 0;
    OnEncounterWaveStarted(Waves[CurrentWaveIndex].WaveId, CurrentWaveIndex);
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

    while (CurrentSpawnIndex < Wave.Spawns.Num() && CountLivingEnemies() < FMath::Max(1, MaxAliveEnemies))
    {
        const FOWEncounterSpawn& Spawn = Wave.Spawns[CurrentSpawnIndex++];
        if (!Spawn.EnemyClass) continue;
        AOWSupremeInfantry* Enemy = GetWorld()->SpawnActor<AOWSupremeInfantry>(
            Spawn.EnemyClass, Spawn.SpawnTransform);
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
    bWaitingForWave = false;
}
