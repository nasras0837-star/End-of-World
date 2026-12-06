#include "OWChapterOneOpeningEncounter.h"

#include "OWChapterOneCombatArena.h"
#include "OWSupremeInfantry.h"
#include "Kismet/GameplayStatics.h"

AOWChapterOneOpeningEncounter::AOWChapterOneOpeningEncounter()
{
    PrimaryActorTick.bCanEverTick = false;

    OpeningSupremeClass = AOWSupremeInfantry::StaticClass();

    FOWEncounterWave FirstContactWave;
    FirstContactWave.WaveId = TEXT("Chapter1_FirstSupremeContact");
    FirstContactWave.DelayAfterPreviousWave = 0.0f;
    FirstContactWave.Arena = EOWEncounterArena::Street;
    FirstContactWave.Objective = EOWEncounterObjective::Survive;
    FirstContactWave.ThreatDirection = EOWEncounterThreatDirection::Front;
    FirstContactWave.MovementDemand = EOWEncounterMovement::Push;
    FirstContactWave.SquadOpportunity = EOWEncounterSquadOpportunity::Suppress;

    const FName SpawnMarkers[] = {
        TEXT("Spawn_Front_Left"),
        TEXT("Spawn_Front_Center"),
        TEXT("Spawn_Front_Right")
    };
    for (const FName MarkerName : SpawnMarkers)
    {
        FOWEncounterSpawn Spawn;
        Spawn.EnemyClass = OpeningSupremeClass;
        Spawn.SpawnMarkerName = MarkerName;
        FirstContactWave.Spawns.Add(Spawn);
    }
    Waves.Add(FirstContactWave);

    SpawnInterval = 1.1f;
    ReinforcementTelegraphLeadTime = 1.5f;
    MaxAliveEnemies = 3;
}

void AOWChapterOneOpeningEncounter::BeginPlay()
{
    if (!IsValid(Arena))
    {
        Arena = Cast<AOWChapterOneCombatArena>(
            UGameplayStatics::GetActorOfClass(this, AOWChapterOneCombatArena::StaticClass()));
    }
    SpawnMarkerSource = Arena;
    if (!IsValid(Arena))
    {
        UE_LOG(LogTemp, Error, TEXT("Chapter 1 first-contact encounter could not find its combat arena."));
    }
    Super::BeginPlay();
