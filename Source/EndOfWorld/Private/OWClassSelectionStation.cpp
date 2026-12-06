#include "OWClassSelectionStation.h"

#include "OWPlayerCharacter.h"
#include "OWPlayerUpgradeComponent.h"
#include "Components/BoxComponent.h"

AOWClassSelectionStation::AOWClassSelectionStation()
{
    PrimaryActorTick.bCanEverTick = false;
    InteractionVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("ClassSelectionVolume"));
    SetRootComponent(InteractionVolume);
    InteractionVolume->SetBoxExtent(FVector(260.0f, 220.0f, 140.0f));
    InteractionVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    InteractionVolume->SetCollisionObjectType(ECC_WorldDynamic);
    InteractionVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    InteractionVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    InteractionVolume->SetGenerateOverlapEvents(true);
}

void AOWClassSelectionStation::BeginPlay()
{
    Super::BeginPlay();
    InteractionVolume->OnComponentBeginOverlap.AddDynamic(this, &AOWClassSelectionStation::HandlePlayerEntered);
    InteractionVolume->OnComponentEndOverlap.AddDynamic(this, &AOWClassSelectionStation::HandlePlayerLeft);
}

void AOWClassSelectionStation::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (GetWorld())
    {
        TArray<AActor*> OverlappingActors;
        InteractionVolume->GetOverlappingActors(OverlappingActors, AOWPlayerCharacter::StaticClass());
        for (AActor* Actor : OverlappingActors)
            if (AOWPlayerCharacter* Mike = Cast<AOWPlayerCharacter>(Actor))
                if (UOWPlayerUpgradeComponent* Upgrades = Mike->GetUpgradeComponent())
                    Upgrades->SetClassSelectionAvailable(false);
    }
    Super::EndPlay(EndPlayReason);
}

void AOWClassSelectionStation::HandlePlayerEntered(UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    AOWPlayerCharacter* Mike = Cast<AOWPlayerCharacter>(OtherActor);
    if (!IsValid(Mike) || !Mike->GetUpgradeComponent()) return;
    Mike->GetUpgradeComponent()->SetClassSelectionAvailable(true);
    Mike->RefreshUpgradeMenu();
    OnMikeEnteredClassSelectionStation(Mike, StationName);
}

void AOWClassSelectionStation::HandlePlayerLeft(UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex)
{
    AOWPlayerCharacter* Mike = Cast<AOWPlayerCharacter>(OtherActor);
    if (!IsValid(Mike) || !Mike->GetUpgradeComponent()) return;
    Mike->GetUpgradeComponent()->SetClassSelectionAvailable(false);
    Mike->RefreshUpgradeMenu();
    OnMikeLeftClassSelectionStation(Mike);
}
