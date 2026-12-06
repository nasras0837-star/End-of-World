#include "OWChapterOneCivilian.h"
#include "OWCivilianRescueObjective.h"
#include "OWPlayerCharacter.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AOWChapterOneCivilian::AOWChapterOneCivilian()
{
    PrimaryActorTick.bCanEverTick = false;
    CivilianMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CivilianBlockoutMesh"));
    SetRootComponent(CivilianMesh);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded()) CivilianMesh->SetStaticMesh(CubeMesh.Object);
    CivilianMesh->SetRelativeScale3D(FVector(0.38f, 0.32f, 0.9f));
    CivilianMesh->SetCollisionProfileName(TEXT("BlockAll"));
    InteractionVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("RescueInteractionVolume"));
    InteractionVolume->SetupAttachment(RootComponent);
    InteractionVolume->SetBoxExtent(FVector(240.0f, 240.0f, 140.0f));
    InteractionVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    InteractionVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    InteractionVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    InteractionVolume->SetGenerateOverlapEvents(true);
    InteractionVolume->OnComponentBeginOverlap.AddDynamic(this, &AOWChapterOneCivilian::HandleInteractionBegin);
    InteractionVolume->OnComponentEndOverlap.AddDynamic(this, &AOWChapterOneCivilian::HandleInteractionEnd);
}

void AOWChapterOneCivilian::ConfigureRescueObjective(AOWCivilianRescueObjective* InObjective)
{
    RescueObjective = InObjective;
}

void AOWChapterOneCivilian::BeginPlay()
{
    Super::BeginPlay();
    if (!IsValid(RescueObjective))
        UE_LOG(LogTemp, Warning, TEXT("Chapter 1 civilian '%s' has no rescue objective assigned."), *GetName());
}

void AOWChapterOneCivilian::HandleInteractionBegin(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (bRescued || !Cast<AOWPlayerCharacter>(OtherActor)) return;
    bPlayerInRange = true;
    if (AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(OtherActor))
        Player->SetNearbyRescueCivilian(this);
    OnPlayerCanRescue(true);
}

void AOWChapterOneCivilian::HandleInteractionEnd(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32)
{
    if (!Cast<AOWPlayerCharacter>(OtherActor)) return;
    bPlayerInRange = false;
    if (AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(OtherActor))
        Player->ClearNearbyRescueCivilian(this);
    OnPlayerCanRescue(false);
}

bool AOWChapterOneCivilian::TryRescue()
{
    if (!bPlayerInRange || bRescued || !IsValid(RescueObjective) ||
        !RescueObjective->RescueCivilian(this))
        return false;

    bRescued = true;
    if (AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(UGameplayStatics::GetPlayerPawn(this, 0)))
        Player->ClearNearbyRescueCivilian(this);
    OnPlayerCanRescue(false);
    OnCivilianRescued();
    return true;
}