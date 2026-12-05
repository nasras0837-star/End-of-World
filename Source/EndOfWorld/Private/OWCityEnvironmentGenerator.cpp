#include "OWCityEnvironmentGenerator.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMesh.h"

AOWCityEnvironmentGenerator::AOWCityEnvironmentGenerator()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);
}

void AOWCityEnvironmentGenerator::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    ClearGeneratedComponents();

    if (!RoadTile && !SidewalkTile && !BuildingModule && !RubblePile &&
        !WreckedVehicle && !AlienLandingStructure)
    {
        return;
    }

    FRandomStream Random(RandomSeed);
    const float HalfStreet = StreetWidth * 0.5f;
    const float BlockSpacing = StreetWidth + (SidewalkWidth * 2.0f) + BuildingDepth;
    const float TotalLength = StreetTileCount * StreetTileLength;
    const float StartX = -TotalLength * 0.5f + StreetTileLength * 0.5f;

    UInstancedStaticMeshComponent* Roads = CreateInstances(RoadTile, TEXT("GeneratedRoads"));
    UInstancedStaticMeshComponent* Sidewalks = CreateInstances(SidewalkTile, TEXT("GeneratedSidewalks"));
    UInstancedStaticMeshComponent* Buildings = CreateInstances(BuildingModule, TEXT("GeneratedBuildings"));
    UInstancedStaticMeshComponent* Rubble = CreateInstances(RubblePile, TEXT("GeneratedRubble"));
    UInstancedStaticMeshComponent* Vehicles = CreateInstances(WreckedVehicle, TEXT("GeneratedVehicles"));
    UInstancedStaticMeshComponent* AlienStructures = CreateInstances(
        AlienLandingStructure, TEXT("GeneratedAlienStructures"));

    for (int32 TileIndex = 0; TileIndex < StreetTileCount; ++TileIndex)
    {
        const float X = StartX + TileIndex * StreetTileLength;
        AddInstance(Roads, FVector(X, 0.0f, 0.0f));

        for (const float Side : { -1.0f, 1.0f })
        {
            const float SidewalkY = Side * (HalfStreet + SidewalkWidth * 0.5f);
            AddInstance(Sidewalks, FVector(X, SidewalkY, 0.0f));

            const bool bPlaceRubble = Random.FRand() < RubbleChance;
            if (bPlaceRubble)
            {
                const float RubbleY = Side * Random.FRandRange(HalfStreet + 80.0f,
                    HalfStreet + SidewalkWidth + BuildingDepth * 0.55f);
                AddInstance(Rubble, FVector(X + Random.FRandRange(-StreetTileLength * 0.35f,
                    StreetTileLength * 0.35f), RubbleY, 0.0f),
                    FRotator(0.0f, Random.FRandRange(0.0f, 360.0f), 0.0f),
                    FVector(Random.FRandRange(0.8f, 1.25f)));
            }

            if (Random.FRand() < WreckedVehicleChance)
            {
                const float VehicleY = Side * Random.FRandRange(HalfStreet * 0.45f, HalfStreet * 0.8f);
                AddInstance(Vehicles, FVector(X, VehicleY, 0.0f),
                    FRotator(0.0f, Random.FRandRange(-12.0f, 12.0f), 0.0f));
            }
        }
    }

    for (int32 PairIndex = 0; PairIndex < BuildingPairsPerSide; ++PairIndex)
    {
        const float X = StartX + (PairIndex + 0.5f) *
            (TotalLength / FMath::Max(1, BuildingPairsPerSide));
        for (const float Side : { -1.0f, 1.0f })
        {
            const float Y = Side * (HalfStreet + SidewalkWidth + BuildingDepth * 0.5f);
            const float Height = Random.FRandRange(0.8f, 1.35f) * BuildingHeightScale;
            const float Yaw = Side > 0.0f ? 180.0f : 0.0f;
            AddInstance(Buildings, FVector(X, Y, 0.0f), FRotator(0.0f, Yaw, 0.0f),
                FVector(1.0f, 1.0f, Height));
        }
    }

    if (bAddAlienLandingStructure && AlienLandingStructure)
    {
        const float LandingX = StartX + TotalLength * 0.72f;
        AddInstance(AlienStructures, FVector(LandingX, 0.0f, 0.0f),
            FRotator(0.0f, 90.0f, 0.0f), FVector(1.0f));
    }
}

UInstancedStaticMeshComponent* AOWCityEnvironmentGenerator::CreateInstances(
    UStaticMesh* Mesh, const FName& ComponentName)
{
    if (!Mesh)
    {
        return nullptr;
    }

    UInstancedStaticMeshComponent* Component =
        NewObject<UInstancedStaticMeshComponent>(this, ComponentName);
    Component->SetStaticMesh(Mesh);
    Component->SetupAttachment(SceneRoot);
    Component->SetMobility(EComponentMobility::Static);
    AddInstanceComponent(Component);
    Component->RegisterComponent();
    GeneratedComponents.Add(Component);
    return Component;
}

void AOWCityEnvironmentGenerator::AddInstance(UInstancedStaticMeshComponent* Component,
    const FVector& Location, const FRotator& Rotation, const FVector& Scale)
{
    if (!Component)
    {
        return;
    }

    const FTransform LocalTransform(Rotation, Location, Scale);
    Component->AddInstance(LocalTransform, false);
}

void AOWCityEnvironmentGenerator::ClearGeneratedComponents()
{
    for (UInstancedStaticMeshComponent* Component : GeneratedComponents)
    {
        if (IsValid(Component))
        {
            RemoveInstanceComponent(Component);
            Component->DestroyComponent();
        }
    }
    GeneratedComponents.Empty();
}