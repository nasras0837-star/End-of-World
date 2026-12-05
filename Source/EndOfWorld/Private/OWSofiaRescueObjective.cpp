#include "OWSofiaRescueObjective.h"

#include "Components/BoxComponent.h"
#include "OWBroodBoss.h"
#include "OWPlayerCharacter.h"

AOWSofiaRescueObjective::AOWSofiaRescueObjective()
{
    PrimaryActorTick.bCanEverTick = false;

    RescueTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("RescueTrigger"));
    SetRootComponent(RescueTrigger);
    RescueTrigger->SetBoxExtent(FVector(220.0f, 220.0f, 140.0f));
    RescueTrigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    RescueTrigger->SetCollisionObjectType(ECC_WorldDynamic);
    RescueTrigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    RescueTrigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void AOWSofiaRescueObjective::BeginPlay()
{
    Super::BeginPlay();

    RescueTrigger->OnComponentBeginOverlap.AddDynamic(
        this, &AOWSofiaRescueObjective::HandleTriggerOverlap);

    if (IsValid(BroodBoss))
    {
        BroodBoss->OnBroodDefeated.AddDynamic(
            this, &AOWSofiaRescueObjective::HandleBroodDefeated);

        if (BroodBoss->IsDefeated())
        {
            HandleBroodDefeated(BroodBoss);
        }
    }
}

void AOWSofiaRescueObjective::HandleBroodDefeated(AOWBroodBoss* DefeatedBoss)
{
    if (bSofiaRescued || DefeatedBoss != BroodBoss)
    {
        return;
    }

    bRescueAvailable = true;
    BP_OnSofiaRescueReady();

    TArray<AActor*> OverlappingActors;
    RescueTrigger->GetOverlappingActors(OverlappingActors, AOWPlayerCharacter::StaticClass());
    if (!OverlappingActors.IsEmpty())
    {
        TryStartRescue(OverlappingActors[0]);
    }
}

void AOWSofiaRescueObjective::HandleTriggerOverlap(UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    TryStartRescue(OtherActor);
}

void AOWSofiaRescueObjective::TryStartRescue(AActor* OtherActor)
{
    if (!bRescueAvailable || bRescueSequenceStarted || bSofiaRescued ||
        !Cast<AOWPlayerCharacter>(OtherActor))
    {
        return;
    }

    bRescueSequenceStarted = true;
    BP_OnSofiaRescueStarted();
}

void AOWSofiaRescueObjective::CompleteRescueSequence()
{
    if (!bRescueSequenceStarted || bSofiaRescued)
    {
        return;
    }

    bSofiaRescued = true;

    if (IsValid(SofiaActor))
    {
        SofiaActor->SetActorHiddenInGame(false);
        SofiaActor->SetActorEnableCollision(true);
    }

    BP_OnSofiaRescueCompleted();
}