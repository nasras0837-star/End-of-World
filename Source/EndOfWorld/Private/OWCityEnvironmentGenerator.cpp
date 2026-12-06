#include "OWCityEnvironmentGenerator.h"

#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"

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

    if (!RoadTile && !SidewalkTile && !BuildingModule && !StorefrontModule &&
        !OfficeBuildingModule && !ResidentialBuildingModule && !RubblePile &&
        !WreckedVehicle && !AlienLandingStructure && !StreetLight &&
        !TrafficSignal && !UtilityPole && !StreetSign && !StreetFurniture)
    {
        return;
    }

    FRandomStream Random(RandomSeed);
    const float HalfStreet = StreetWidth * 0.5f;
    const float TotalLength = StreetTileCount * StreetTileLength;
    const float StartX = -TotalLength * 0.5f + StreetTileLength * 0.5f;

    UHierarchicalInstancedStaticMeshComponent* Roads = CreateInstances(RoadTile, TEXT("GeneratedRoads"));
    ApplyMaterialOverrides(Roads, RoadMaterialOverrides);
    UHierarchicalInstancedStaticMeshComponent* Sidewalks = CreateInstances(SidewalkTile, TEXT("GeneratedSidewalks"));
    ApplyMaterialOverrides(Sidewalks, SidewalkMaterialOverrides);
    UHierarchicalInstancedStaticMeshComponent* Buildings = CreateInstances(BuildingModule, TEXT("GeneratedBuildings"));
    ApplyMaterialOverrides(Buildings, BuildingMaterialOverrides);
    UHierarchicalInstancedStaticMeshComponent* Storefronts = CreateInstances(StorefrontModule, TEXT("GeneratedStorefronts"));
    ApplyMaterialOverrides(Storefronts, BuildingMaterialOverrides);
    UHierarchicalInstancedStaticMeshComponent* Offices = CreateInstances(OfficeBuildingModule, TEXT("GeneratedOfficeBuildings"));
    ApplyMaterialOverrides(Offices, BuildingMaterialOverrides);
    UHierarchicalInstancedStaticMeshComponent* Residences = CreateInstances(ResidentialBuildingModule, TEXT("GeneratedResidentialBuildings"));
    ApplyMaterialOverrides(Residences, BuildingMaterialOverrides);
    UHierarchicalInstancedStaticMeshComponent* Rubble = CreateInstances(RubblePile, TEXT("GeneratedRubble"));
    ApplyMaterialOverrides(Rubble, RubbleMaterialOverrides);
    UHierarchicalInstancedStaticMeshComponent* Vehicles = CreateInstances(WreckedVehicle, TEXT("GeneratedVehicles"));
    ApplyMaterialOverrides(Vehicles, VehicleMaterialOverrides);
    UHierarchicalInstancedStaticMeshComponent* AlienStructures = CreateInstances(
        AlienLandingStructure, TEXT("GeneratedAlienStructures"));
    ApplyMaterialOverrides(AlienStructures, AlienStructureMaterialOverrides);
    UHierarchicalInstancedStaticMeshComponent* StreetLights = CreateInstances(
        StreetLight, TEXT("GeneratedStreetLights"));
    UHierarchicalInstancedStaticMeshComponent* TrafficSignals = CreateInstances(
        TrafficSignal, TEXT("GeneratedTrafficSignals"));
    UHierarchicalInstancedStaticMeshComponent* UtilityPoles = CreateInstances(
        UtilityPole, TEXT("GeneratedUtilityPoles"));
    UHierarchicalInstancedStaticMeshComponent* StreetSigns = CreateInstances(
        StreetSign, TEXT("GeneratedStreetSigns"),
        SmallPropStartCullDistance, SmallPropEndCullDistance);
    UHierarchicalInstancedStaticMeshComponent* StreetProps = CreateInstances(
        StreetFurniture, TEXT("GeneratedStreetFurniture"),
        SmallPropStartCullDistance, SmallPropEndCullDistance);
    ApplyMaterialOverrides(StreetLights, StreetPropMaterialOverrides);
    ApplyMaterialOverrides(TrafficSignals, StreetPropMaterialOverrides);
    ApplyMaterialOverrides(UtilityPoles, StreetPropMaterialOverrides);
    ApplyMaterialOverrides(StreetSigns, StreetPropMaterialOverrides);
    ApplyMaterialOverrides(StreetProps, StreetPropMaterialOverrides);

    for (int32 TileIndex = 0; TileIndex < StreetTileCount; ++TileIndex)
    {
        const float X = StartX + TileIndex * StreetTileLength;
        AddInstance(Roads, FVector(X, 0.0f, 0.0f));

        for (const float Side : { -1.0f, 1.0f })
        {
            const float SidewalkY = Side * (HalfStreet + SidewalkWidth * 0.5f);
            AddInstance(Sidewalks, FVector(X, SidewalkY, 0.0f));

            // Street furniture is placed at a deterministic cadence so the layout
            // reads like a maintained city grid rather than random prop scatter.
            const int32 LightSpacing = FMath::Max(1, StreetLightSpacingInTiles);
            if (TileIndex % LightSpacing == 0)
            {
                const float LightY = Side * (HalfStreet + SidewalkWidth * 0.82f);
                AddInstance(StreetLights, FVector(X, LightY, 0.0f),
                    FRotator(0.0f, Side > 0.0f ? 180.0f : 0.0f, 0.0f));
            }

            const int32 PoleSpacing = FMath::Max(1, UtilityPoleSpacingInTiles);
            if (TileIndex % PoleSpacing == 0)
            {
                const float PoleY = Side * (HalfStreet + SidewalkWidth + 100.0f);
                AddInstance(UtilityPoles, FVector(X, PoleY, 0.0f),
                    FRotator(0.0f, Random.FRandRange(-3.0f, 3.0f), 0.0f));
            }

            if (Random.FRand() < StreetFurnitureChance)
            {
                const float PropY = Side * (HalfStreet + SidewalkWidth * 0.55f);
                AddInstance(StreetProps,
                    FVector(X + Random.FRandRange(-StreetTileLength * 0.25f,
                        StreetTileLength * 0.25f), PropY, 0.0f),
                    FRotator(0.0f, Random.FRandRange(0.0f, 360.0f), 0.0f),
                    FVector(Random.FRandRange(0.9f, 1.1f)));
            }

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

    // Place traffic signals at regular intersections and street signs near the opening/exit.
    const int32 SignalSpacing = 6;
    for (int32 SignalTile = 0; SignalTile < StreetTileCount; SignalTile += SignalSpacing)
    {
        const float SignalX = StartX + SignalTile * StreetTileLength;
        for (const float Side : { -1.0f, 1.0f })
        {
            AddInstance(TrafficSignals,
                FVector(SignalX, Side * (HalfStreet - 120.0f), 0.0f),
                FRotator(0.0f, Side > 0.0f ? 180.0f : 0.0f, 0.0f));
        }
    }

    for (const float Side : { -1.0f, 1.0f })
    {
        AddInstance(StreetSigns,
            FVector(StartX + StreetTileLength * 0.5f,
                Side * (HalfStreet + SidewalkWidth * 0.72f), 0.0f),
            FRotator(0.0f, Side > 0.0f ? 180.0f : 0.0f, 0.0f));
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
            UHierarchicalInstancedStaticMeshComponent* SelectedBuildings = Buildings;
            switch (PairIndex % 3)
            {
            case 0:
                SelectedBuildings = Storefronts ? Storefronts : Buildings;
                break;
            case 1:
                SelectedBuildings = Offices ? Offices : Buildings;
                break;
            case 2:
                SelectedBuildings = Residences ? Residences : Buildings;
                break;
            default:
                break;
            }

            AddInstance(SelectedBuildings, FVector(X, Y, 0.0f), FRotator(0.0f, Yaw, 0.0f),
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

UHierarchicalInstancedStaticMeshComponent* AOWCityEnvironmentGenerator::CreateInstances(
    UStaticMesh* Mesh, const FName& ComponentName, int32 StartCullDistance, int32 EndCullDistance)
{
    if (!Mesh)
    {
        return nullptr;
    }

    UHierarchicalInstancedStaticMeshComponent* Component =
        NewObject<UHierarchicalInstancedStaticMeshComponent>(this, ComponentName);
    Component->SetStaticMesh(Mesh);
    Component->SetupAttachment(SceneRoot);
    Component->SetMobility(EComponentMobility::Static);
    Component->SetCastShadow(bCastShadowsFromSmallProps || StartCullDistance == 0);
    Component->SetGenerateOverlapEvents(false);
    Component->SetCullDistances(StartCullDistance, EndCullDistance);
    AddInstanceComponent(Component);
    Component->RegisterComponent();
    GeneratedComponents.Add(Component);
    return Component;
}

void AOWCityEnvironmentGenerator::ApplyMaterialOverrides(
    UHierarchicalInstancedStaticMeshComponent* Component,
    const TArray<TObjectPtr<UMaterialInterface>>& Materials) const
{
    if (!IsValid(Component))
    {
        return;
    }

    const int32 MaterialCount = FMath::Min(Component->GetNumMaterials(), Materials.Num());
    for (int32 MaterialIndex = 0; MaterialIndex < MaterialCount; ++MaterialIndex)
    {
        if (Materials[MaterialIndex])
        {
            Component->SetMaterial(MaterialIndex, Materials[MaterialIndex]);
        }
    }
}

void AOWCityEnvironmentGenerator::AddInstance(UHierarchicalInstancedStaticMeshComponent* Component,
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
    for (UHierarchicalInstancedStaticMeshComponent* Component : GeneratedComponents)
    {
        if (IsValid(Component))
        {
            RemoveInstanceComponent(Component);
            Component->DestroyComponent();
        }
    }
    GeneratedComponents.Empty();
}