#include "OWChapterOneCombatArena.h"

#include "Components/ArrowComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/ChildActorComponent.h"
#include "OWCoverPoint.h"

bool AOWChapterOneCombatArena::GetSpawnMarkerTransform(FName MarkerName, FTransform& OutTransform) const
{
    if (MarkerName.IsNone()) return false;
    for (const UArrowComponent* Marker : GeneratedMarkers)
    {
        if (IsValid(Marker) && Marker->GetFName() == MarkerName)
        {
            OutTransform = Marker->GetComponentTransform();
            return true;
        }
    }
    return false;
}


AOWChapterOneCombatArena::AOWChapterOneCombatArena()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);
}

void AOWChapterOneCombatArena::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    ClearGeneratedComponents();

    const float HalfLength = ArenaLength * 0.5f;
    const float HalfWidth = ArenaWidth * 0.5f;
    const float LaneOffset = FMath::Min(1050.0f, HalfWidth * 0.42f);
    const float CoverZ = CoverHeight;

    // Three readable combat lanes. Cover is staggered so players can push,
    // retreat or cross lanes rather than holding one dominant firing line.
    AddBlockoutBox(TEXT("Cover_Left_01"),
        FVector(-HalfLength * 0.48f, -LaneOffset, CoverZ),
        FVector(180.0f, CoverThickness, CoverHeight));
    AddBlockoutBox(TEXT("Cover_Left_02"),
        FVector(-HalfLength * 0.08f, -LaneOffset * 0.72f, CoverZ),
        FVector(240.0f, CoverThickness, CoverHeight),
        FRotator(0.0f, 12.0f, 0.0f));
    AddBlockoutBox(TEXT("Cover_Left_03"),
        FVector(HalfLength * 0.28f, -LaneOffset, CoverZ),
        FVector(200.0f, CoverThickness, CoverHeight));

    AddBlockoutBox(TEXT("Cover_Center_01"),
        FVector(-HalfLength * 0.30f, 0.0f, CoverZ),
        FVector(220.0f, CoverThickness, CoverHeight),
        FRotator(0.0f, 90.0f, 0.0f));
    AddBlockoutBox(TEXT("Cover_Center_02"),
        FVector(HalfLength * 0.05f, 0.0f, CoverZ),
        FVector(260.0f, CoverThickness, CoverHeight),
        FRotator(0.0f, 90.0f, 0.0f));
    AddBlockoutBox(TEXT("Cover_Center_03"),
        FVector(HalfLength * 0.36f, 0.0f, CoverZ),
        FVector(190.0f, CoverThickness, CoverHeight),
        FRotator(0.0f, 90.0f, 0.0f));

    AddBlockoutBox(TEXT("Cover_Right_01"),
        FVector(-HalfLength * 0.40f, LaneOffset, CoverZ),
        FVector(200.0f, CoverThickness, CoverHeight));
    AddBlockoutBox(TEXT("Cover_Right_02"),
        FVector(-HalfLength * 0.02f, LaneOffset * 0.76f, CoverZ),
        FVector(240.0f, CoverThickness, CoverHeight),
        FRotator(0.0f, -14.0f, 0.0f));
    AddBlockoutBox(TEXT("Cover_Right_03"),
        FVector(HalfLength * 0.34f, LaneOffset, CoverZ),
        FVector(180.0f, CoverThickness, CoverHeight));

    // Each generated collision obstacle receives a child cover actor. The
    // child actors are discoverable by the autonomous LETHAL cover query.
    const FVector FrontFacingOffset(190.0f, 0.0f, 0.0f);
    AddCoverPoint(TEXT("CoverPoint_Left_01"),
        FVector(-HalfLength * 0.48f, -LaneOffset, CoverZ), 180.0f, 180.0f, FrontFacingOffset);
    AddCoverPoint(TEXT("CoverPoint_Left_02"),
        FVector(-HalfLength * 0.08f, -LaneOffset * 0.72f, CoverZ), 180.0f, 240.0f, FrontFacingOffset);
    AddCoverPoint(TEXT("CoverPoint_Left_03"),
        FVector(HalfLength * 0.28f, -LaneOffset, CoverZ), 180.0f, 200.0f, FrontFacingOffset);

    AddCoverPoint(TEXT("CoverPoint_Center_01"),
        FVector(-HalfLength * 0.30f, 0.0f, CoverZ), 180.0f, 220.0f, FrontFacingOffset);
    AddCoverPoint(TEXT("CoverPoint_Center_02"),
        FVector(HalfLength * 0.05f, 0.0f, CoverZ), 180.0f, 260.0f, FrontFacingOffset);
    AddCoverPoint(TEXT("CoverPoint_Center_03"),
        FVector(HalfLength * 0.36f, 0.0f, CoverZ), 180.0f, 190.0f, FrontFacingOffset);

    AddCoverPoint(TEXT("CoverPoint_Right_01"),
        FVector(-HalfLength * 0.40f, LaneOffset, CoverZ), 180.0f, 200.0f, FrontFacingOffset);
    AddCoverPoint(TEXT("CoverPoint_Right_02"),
        FVector(-HalfLength * 0.02f, LaneOffset * 0.76f, CoverZ), 180.0f, 240.0f, FrontFacingOffset);
    AddCoverPoint(TEXT("CoverPoint_Right_03"),
        FVector(HalfLength * 0.34f, LaneOffset, CoverZ), 180.0f, 180.0f, FrontFacingOffset);

    // Low side barriers create alternate crossing points and prevent the
    // arena from reading as three sealed corridors.
    AddBlockoutBox(TEXT("LowBarrier_LeftCrossing"),
        FVector(HalfLength * 0.12f, -HalfWidth * 0.40f, 65.0f),
        FVector(330.0f, 75.0f, 65.0f),
        FRotator(0.0f, 18.0f, 0.0f));
    AddBlockoutBox(TEXT("LowBarrier_RightCrossing"),
        FVector(-HalfLength * 0.18f, HalfWidth * 0.40f, 65.0f),
        FVector(330.0f, 75.0f, 65.0f),
        FRotator(0.0f, -18.0f, 0.0f));

    if (bGenerateElevatedFlankRoute)
    {
        const float PlatformY = HalfWidth * 0.5f;
        AddBlockoutBox(TEXT("ElevatedFlankPlatform"),
            FVector(0.0f, PlatformY, ElevatedRouteHeight),
            FVector(HalfLength * 0.30f, 260.0f, 45.0f));

        AddBlockoutBox(TEXT("ElevatedFlankRamp_Entry"),
            FVector(-HalfLength * 0.34f, PlatformY, ElevatedRouteHeight * 0.5f),
            FVector(HalfLength * 0.12f, 300.0f, 35.0f),
            FRotator(0.0f, 0.0f, 12.0f));

        AddBlockoutBox(TEXT("ElevatedFlankRamp_Exit"),
            FVector(HalfLength * 0.34f, PlatformY, ElevatedRouteHeight * 0.5f),
            FVector(HalfLength * 0.12f, 300.0f, 35.0f),
            FRotator(0.0f, 0.0f, -12.0f));
    }

    // Entry arrows point inward. Designers can copy their transforms into
    // FOWEncounterSpawn entries or use them as references for authored spawn actors.
    AddMarker(TEXT("Spawn_Front_Left"), FVector(-HalfLength - 350.0f, -LaneOffset, 100.0f), 0.0f);
    AddMarker(TEXT("Spawn_Front_Center"), FVector(-HalfLength - 350.0f, 0.0f, 100.0f), 0.0f);
    AddMarker(TEXT("Spawn_Front_Right"), FVector(-HalfLength - 350.0f, LaneOffset, 100.0f), 0.0f);

    if (bGenerateRearApproachMarkers)
    {
        AddMarker(TEXT("Spawn_Rear_Left"), FVector(HalfLength + 350.0f, -LaneOffset, 100.0f), 180.0f);
        AddMarker(TEXT("Spawn_Rear_Right"), FVector(HalfLength + 350.0f, LaneOffset, 100.0f), 180.0f);
    }

    AddMarker(TEXT("Spawn_Elevated_Flank"),
        FVector(0.0f, HalfWidth * 0.5f, ElevatedRouteHeight + 180.0f), -90.0f);
    AddMarker(TEXT("Objective_Rescue_Zone"),
        FVector(HalfLength * 0.38f, -HalfWidth * 0.28f, 120.0f), 180.0f);
    AddMarker(TEXT("Objective_Defense_Line"),
        FVector(-HalfLength * 0.08f, HalfWidth * 0.28f, 120.0f), 0.0f);
}

UBoxComponent* AOWChapterOneCombatArena::AddBlockoutBox(
    FName Name, const FVector& Location, const FVector& HalfExtent, const FRotator& Rotation)
{
    UBoxComponent* Box = NewObject<UBoxComponent>(this, Name);
    if (!Box) return nullptr;

    Box->SetupAttachment(SceneRoot);
    Box->SetRelativeLocation(Location);
    Box->SetRelativeRotation(Rotation);
    Box->SetBoxExtent(HalfExtent);
    Box->SetMobility(EComponentMobility::Static);
    Box->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Box->SetCollisionObjectType(ECC_WorldStatic);
    Box->SetCollisionResponseToAllChannels(ECR_Block);
    AddInstanceComponent(Box);
    Box->RegisterComponent();
    GeneratedBlockout.Add(Box);
    return Box;
}

UArrowComponent* AOWChapterOneCombatArena::AddMarker(
    FName Name, const FVector& Location, float Yaw)
{
    UArrowComponent* Marker = NewObject<UArrowComponent>(this, Name);
    if (!Marker) return nullptr;

    Marker->SetupAttachment(SceneRoot);
    Marker->SetRelativeLocation(Location);
    Marker->SetRelativeRotation(FRotator(0.0f, Yaw, 0.0f));
    Marker->SetArrowSize(2.0f);
    Marker->SetMobility(EComponentMobility::Static);
    Marker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    AddInstanceComponent(Marker);
    Marker->RegisterComponent();
    GeneratedMarkers.Add(Marker);
    return Marker;
}


UChildActorComponent* AOWChapterOneCombatArena::AddCoverPoint(
    FName Name, const FVector& Location, float Yaw, float HalfWidth, const FVector& ProtectedOffset)
{
    UChildActorComponent* Component = NewObject<UChildActorComponent>(this, Name);
    if (!Component) return nullptr;

    Component->SetupAttachment(SceneRoot);
    Component->SetRelativeLocation(Location);
    Component->SetRelativeRotation(FRotator(0.0f, Yaw, 0.0f));
    Component->SetChildActorClass(AOWCoverPoint::StaticClass());
    Component->SetMobility(EComponentMobility::Static);
    AddInstanceComponent(Component);
    Component->RegisterComponent();

    if (AOWCoverPoint* CoverActor = Cast<AOWCoverPoint>(Component->GetChildActor()))
    {
        CoverActor->CoverHalfWidth = HalfWidth;
        CoverActor->bHighCover = true;
        CoverActor->PlayerOffset = ProtectedOffset;
    }
    GeneratedCoverPoints.Add(Component);
    return Component;
}

void AOWChapterOneCombatArena::ClearGeneratedComponents()
{
    for (UBoxComponent* Component : GeneratedBlockout)
    {
        if (IsValid(Component))
        {
            RemoveInstanceComponent(Component);
            Component->DestroyComponent();
        }
    }
    GeneratedBlockout.Empty();

    for (UArrowComponent* Component : GeneratedMarkers)
    {
        if (IsValid(Component))
        {
            RemoveInstanceComponent(Component);
            Component->DestroyComponent();
        }
    }
    GeneratedMarkers.Empty();

    for (UChildActorComponent* Component : GeneratedCoverPoints)
    {
        if (IsValid(Component))
        {
            Component->DestroyChildActor();
            RemoveInstanceComponent(Component);
            Component->DestroyComponent();
        }
    }
    GeneratedCoverPoints.Empty();
}
