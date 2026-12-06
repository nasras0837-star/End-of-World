#include "OWChapterOneCityGraybox.h"
#include "Components/ArrowComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AOWChapterOneCityGraybox::AOWChapterOneCityGraybox()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) CubeMesh = Cube.Object;
}

void AOWChapterOneCityGraybox::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    ClearGenerated();
    if (bBuildOpeningStreet) BuildOpeningStreet();
    if (bBuildImpactCorridor) BuildImpactCorridor();
    if (bBuildTransitRescue) BuildTransitRescue();
}

bool AOWChapterOneCityGraybox::GetMarkerTransform(FName MarkerName, FTransform& OutTransform) const
{
    if (MarkerName.IsNone()) return false;
    for (const UArrowComponent* Marker : GeneratedMarkers)
        if (IsValid(Marker) && Marker->GetFName() == MarkerName)
        {
            OutTransform = Marker->GetComponentTransform();
            return true;
        }
    return false;
}

UStaticMeshComponent* AOWChapterOneCityGraybox::AddBlock(
    FName Name, const FVector& Center, const FVector& HalfExtent, const FRotator& Rotation)
{
    if (!CubeMesh) return nullptr;
    UStaticMeshComponent* Component = NewObject<UStaticMeshComponent>(this, Name);
    if (!Component) return nullptr;
    Component->SetStaticMesh(CubeMesh);
    Component->SetupAttachment(SceneRoot);
    Component->SetRelativeLocation(Center * LayoutScale);
    Component->SetRelativeRotation(Rotation);
    // Engine basic cube is 100 cm per side.
    Component->SetRelativeScale3D((HalfExtent * LayoutScale) / 50.0f);
    Component->SetMobility(EComponentMobility::Static);
    Component->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Component->SetCollisionObjectType(ECC_WorldStatic);
    Component->SetCollisionResponseToAllChannels(ECR_Block);
    AddInstanceComponent(Component);
    Component->RegisterComponent();
    GeneratedGeometry.Add(Component);
    return Component;
}

UArrowComponent* AOWChapterOneCityGraybox::AddMarker(FName Name, const FVector& Location, float Yaw)
{
    UArrowComponent* Marker = NewObject<UArrowComponent>(this, Name);
    if (!Marker) return nullptr;
    Marker->SetupAttachment(SceneRoot);
    Marker->SetRelativeLocation(Location * LayoutScale);
    Marker->SetRelativeRotation(FRotator(0.0f, Yaw, 0.0f));
    Marker->SetArrowSize(3.0f);
    Marker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    AddInstanceComponent(Marker);
    Marker->RegisterComponent();
    GeneratedMarkers.Add(Marker);
    return Marker;
}

void AOWChapterOneCityGraybox::BuildOpeningStreet()
{
    AddBlock(TEXT("Street01_Road"), FVector(-8000,0,-55), FVector(4000,1050,55));
    AddBlock(TEXT("Street01_Sidewalk_L"), FVector(-8000,-1260,0), FVector(4000,210,100));
    AddBlock(TEXT("Street01_Sidewalk_R"), FVector(-8000,1260,0), FVector(4000,210,100));
    AddBlock(TEXT("Street01_Building_L_A"), FVector(-10800,-2450,900), FVector(1050,900,900));
    AddBlock(TEXT("Street01_Building_L_B"), FVector(-7900,-2450,650), FVector(850,900,650));
    AddBlock(TEXT("Street01_Building_L_C"), FVector(-5200,-2450,1100), FVector(900,900,1100));
    AddBlock(TEXT("Street01_Building_R_A"), FVector(-10500,2450,700), FVector(1200,900,700));
    AddBlock(TEXT("Street01_Building_R_B"), FVector(-7600,2450,1050), FVector(850,900,1050));
    AddBlock(TEXT("Street01_Building_R_C"), FVector(-5000,2450,800), FVector(900,900,800));
    AddBlock(TEXT("Street01_ParkedCar_A"), FVector(-9700,-700,95), FVector(230,100,95), FRotator(0,8,0));
    AddBlock(TEXT("Street01_ParkedCar_B"), FVector(-6800,720,95), FVector(240,105,95), FRotator(0,-12,0));
    AddBlock(TEXT("Street01_BusStop"), FVector(-5700,1510,180), FVector(300,55,180));
    AddBlock(TEXT("Street01_CrosswalkMedian"), FVector(-4200,0,35), FVector(100,330,35));
    AddMarker(TEXT("C1_Player_OpeningStreet"), FVector(-11600,0,110), 0);
    AddMarker(TEXT("C1_Street_FirstContact"), FVector(-6500,0,100), 0);
    AddMarker(TEXT("C1_Street_ExitToImpact"), FVector(-3900,0,100), 0);
    AddMarker(TEXT("C1_Street_EnemyApproach_Left"), FVector(-6500,-1900,120), 0);
    AddMarker(TEXT("C1_Street_EnemyApproach_Right"), FVector(-6500,1900,120), 0);
}

void AOWChapterOneCityGraybox::BuildImpactCorridor()
{
    AddBlock(TEXT("Impact_RoadBed"), FVector(0,0,-55), FVector(4000,1050,55));
    AddBlock(TEXT("Impact_Sidewalk_L"), FVector(0,-1260,0), FVector(4000,210,100));
    AddBlock(TEXT("Impact_Sidewalk_R"), FVector(0,1260,0), FVector(4000,210,100));
    AddBlock(TEXT("Impact_DamagedBuilding_L"), FVector(-600,-2500,500), FVector(1350,850,500), FRotator(0,0,-4));
    AddBlock(TEXT("Impact_DamagedBuilding_R"), FVector(900,2500,850), FVector(1250,850,850));
    AddBlock(TEXT("Impact_CraterCore"), FVector(300,0,-5), FVector(750,620,35));
    AddBlock(TEXT("Impact_Rubble_Large_A"), FVector(-800,-1050,170), FVector(430,270,170), FRotator(0,18,8));
    AddBlock(TEXT("Impact_Rubble_Large_B"), FVector(850,800,220), FVector(500,310,220), FRotator(0,-16,-9));
    AddBlock(TEXT("Impact_Rubble_Small_A"), FVector(1650,-650,105), FVector(280,220,105), FRotator(0,25,0));
    AddBlock(TEXT("Impact_FallenSign"), FVector(-1900,1180,80), FVector(450,65,80), FRotator(0,18,0));
    AddBlock(TEXT("Impact_BusWreck"), FVector(2100,480,160), FVector(520,190,160), FRotator(0,-24,0));
    AddBlock(TEXT("Impact_OverheadDebris"), FVector(1100,-2200,1650), FVector(700,90,70), FRotator(0,-10,0));
    AddMarker(TEXT("C1_Impact_Corridor_Entry"), FVector(-3800,0,100), 0);
    AddMarker(TEXT("C1_Impact_Zone_Center"), FVector(250,0,120), 0);
    AddMarker(TEXT("C1_Impact_LeftSafeRoute"), FVector(950,-1650,100), 0);
    AddMarker(TEXT("C1_Impact_RightHighRoute"), FVector(1250,1650,520), 0);
    AddMarker(TEXT("C1_Impact_Corridor_Exit"), FVector(3900,0,100), 0);
    AddMarker(TEXT("C1_Impact_EnemyDrop"), FVector(500,1850,500), 180);
}

void AOWChapterOneCityGraybox::BuildTransitRescue()
{
    AddBlock(TEXT("Transit_Plaza"), FVector(8000,0,-55), FVector(4000,1250,55));
    AddBlock(TEXT("Transit_Station_Front"), FVector(6500,0,650), FVector(650,1300,650));
    AddBlock(TEXT("Transit_Entrance_Canopy"), FVector(7600,0,1320), FVector(650,1450,70));
    AddBlock(TEXT("Transit_Stair_Left"), FVector(8350,-520,-160), FVector(850,240,65), FRotator(0,0,-10));
    AddBlock(TEXT("Transit_Stair_Right"), FVector(8350,520,-160), FVector(850,240,65), FRotator(0,0,-10));
    AddBlock(TEXT("Transit_LowerFloor"), FVector(10300,0,-650), FVector(1700,1150,55));
    AddBlock(TEXT("Transit_Platform_Left"), FVector(10300,-920,-480), FVector(1700,260,120));
    AddBlock(TEXT("Transit_Platform_Right"), FVector(10300,920,-480), FVector(1700,260,120));
    AddBlock(TEXT("Transit_TrackBed"), FVector(10300,0,-690), FVector(1700,300,40));
    AddBlock(TEXT("Transit_TrainCar"), FVector(10300,0,-250), FVector(1200,260,230));
    AddBlock(TEXT("Transit_TrainFront"), FVector(11500,0,-250), FVector(120,260,230));
    AddBlock(TEXT("Transit_TicketHallBlock"), FVector(7200,0,380), FVector(420,950,380));
    AddBlock(TEXT("Transit_PlatformCover_A"), FVector(9500,-780,-280), FVector(220,180,160));
    AddBlock(TEXT("Transit_PlatformCover_B"), FVector(11000,780,-280), FVector(220,180,160));
    AddMarker(TEXT("C1_Transit_Rescue_Entrance"), FVector(7600,0,120), 0);
    AddMarker(TEXT("C1_Transit_Stair_Descent"), FVector(8500,0,-120), 0);
    AddMarker(TEXT("C1_Transit_Rescue_Zone_A"), FVector(10000,-650,-350), 90);
    AddMarker(TEXT("C1_Transit_Rescue_Zone_B"), FVector(10800,650,-350), -90);
    AddMarker(TEXT("C1_Transit_Train_Cover"), FVector(10000,0,-250), 180);
    AddMarker(TEXT("C1_Transit_Enemy_Entry"), FVector(12000,0,-350), 180);
    AddMarker(TEXT("C1_Transit_Exit"), FVector(12800,0,-350), 0);
}

void AOWChapterOneCityGraybox::ClearGenerated()
{
    for (UStaticMeshComponent* Component : GeneratedGeometry)
        if (IsValid(Component))
        {
            RemoveInstanceComponent(Component);
            Component->DestroyComponent();
        }
    GeneratedGeometry.Empty();
    for (UArrowComponent* Marker : GeneratedMarkers)
        if (IsValid(Marker))
        {
            RemoveInstanceComponent(Marker);
            Marker->DestroyComponent();
        }
    GeneratedMarkers.Empty();
}
