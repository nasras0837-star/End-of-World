#include "OWChapterOneOpeningEncounter.h"

#include "Components/BoxComponent.h"
#include "OWChapterOneCombatArena.h"
#include "OWPlayerCharacter.h"
#include "OWSupremeInfantry.h"
#include "Kismet/GameplayStatics.h"

AOWChapterOneOpeningEncounter::AOWChapterOneOpeningEncounter()
{
    PrimaryActorTick.bCanEverTick = false;

    FirstContactTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("FirstContactTrigger"));
    SetRootComponent(FirstContactTrigger);
    FirstContactTrigger->SetBoxExtent(FVector(300.0f, 900.0f, 250.0f));
    FirstContactTrigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    FirstContactTrigger->SetCollisionObjectType(ECC_WorldDynamic);
    FirstContactTrigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    FirstContactTrigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    FirstContactTrigger->SetGenerateOverlapEvents(true);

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
    FirstContactTrigger->OnComponentBeginOverlap.AddDynamic(
        this, &AOWChapterOneOpeningEncounter::HandleFirstContactOverlap);

    Super::BeginPlay();
}

void AOWChapterOneOpeningEncounter::HandleFirstContactOverlap(
    UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (bFirstContactConsumed || !Cast<AOWPlayerCharacter>(OtherActor))
    {
        return;
    }

    if (!IsValid(Arena))
    {
        UE_LOG(LogTemp, Error, TEXT("Chapter 1 first-contact encounter has no combat arena; encounter was not started."));
        return;
    }

    if (StartEncounter())
    {
        bFirstContactConsumed = true;
        FirstContactTrigger->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}
