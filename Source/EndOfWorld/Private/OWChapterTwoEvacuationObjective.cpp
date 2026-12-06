#include "OWChapterTwoEvacuationObjective.h"

#include "Components/BoxComponent.h"
#include "OWCampaignDirector.h"
#include "OWEvacuationRescuePoint.h"
#include "OWPlayerCharacter.h"

AOWChapterTwoEvacuationObjective::AOWChapterTwoEvacuationObjective()
{
    PrimaryActorTick.bCanEverTick = false;

    ExposedRouteVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("ExposedShortcutVolume"));
    SetRootComponent(ExposedRouteVolume);
    ExposedRouteVolume->SetBoxExtent(FVector(400.0f, 400.0f, 220.0f));
    ExposedRouteVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    ExposedRouteVolume->SetCollisionObjectType(ECC_WorldDynamic);
    ExposedRouteVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    ExposedRouteVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    ExposedRouteVolume->SetGenerateOverlapEvents(true);
    ExposedRouteVolume->OnComponentBeginOverlap.AddDynamic(
        this, &AOWChapterTwoEvacuationObjective::HandleExposedRouteOverlap);

    ProtectedRouteVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("ProtectedFlankVolume"));
    ProtectedRouteVolume->SetupAttachment(RootComponent);
    ProtectedRouteVolume->SetRelativeLocation(FVector(0.0f, 1200.0f, 0.0f));
    ProtectedRouteVolume->SetBoxExtent(FVector(400.0f, 400.0f, 220.0f));
    ProtectedRouteVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    ProtectedRouteVolume->SetCollisionObjectType(ECC_WorldDynamic);
    ProtectedRouteVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    ProtectedRouteVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    ProtectedRouteVolume->SetGenerateOverlapEvents(true);
    ProtectedRouteVolume->OnComponentBeginOverlap.AddDynamic(
        this, &AOWChapterTwoEvacuationObjective::HandleProtectedRouteOverlap);
}

bool AOWChapterTwoEvacuationObjective::ValidateRescuePoints() const
{
    if (RequiredRescuePoints.IsEmpty())
    {
        return false;
    }

    TSet<FName> UniqueIds;
    for (const AOWEvacuationRescuePoint* Point : RequiredRescuePoints)
    {
        if (!IsValid(Point) || Point->GetRescuePointId().IsNone() ||
            UniqueIds.Contains(Point->GetRescuePointId()))
        {
            return false;
        }
        UniqueIds.Add(Point->GetRescuePointId());
    }
    return true;
}

bool AOWChapterTwoEvacuationObjective::ChooseRoute(EOWEvacuationRoute Route)
{
    if (bEvacuationComplete || ChosenRoute != EOWEvacuationRoute::Unchosen ||
        (Route != EOWEvacuationRoute::ExposedShortcut &&
         Route != EOWEvacuationRoute::ProtectedFlank) ||
        !IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != 2 ||
        CampaignDirector->GetCurrentBeatId() != RequiredBeatId ||
        RequiredBeatId != FName(TEXT("EvacuationRoute")) ||
        !ValidateRescuePoints())
    {
        OnEvacuationRouteRejected();
        return false;
    }

    ChosenRoute = Route;
    ExposedRouteVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    ProtectedRouteVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    for (AOWEvacuationRescuePoint* Point : RequiredRescuePoints)
    {
        Point->OnEvacueeSecured.AddUniqueDynamic(
            this, &AOWChapterTwoEvacuationObjective::HandleRescuePointSecured);
        Point->ActivateRescuePoint();
    }

    OnEvacuationRouteChosen.Broadcast(
        Route == EOWEvacuationRoute::ExposedShortcut
            ? FName(TEXT("ExposedShortcut"))
            : FName(TEXT("ProtectedFlank")));
    OnEvacuationProgress.Broadcast(0, RequiredRescuePoints.Num());
    return true;
}

void AOWChapterTwoEvacuationObjective::HandleExposedRouteOverlap(
    UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult)
{
    HandleRouteOverlap(OtherActor, EOWEvacuationRoute::ExposedShortcut);
}

void AOWChapterTwoEvacuationObjective::HandleProtectedRouteOverlap(
    UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult)
{
    HandleRouteOverlap(OtherActor, EOWEvacuationRoute::ProtectedFlank);
}

void AOWChapterTwoEvacuationObjective::HandleRouteOverlap(
    AActor* OtherActor, EOWEvacuationRoute Route)
{
    if (!Cast<AOWPlayerCharacter>(OtherActor))
    {
        return;
    }
    ChooseRoute(Route);
}

void AOWChapterTwoEvacuationObjective::HandleRescuePointSecured(FName RescuePointId)
{
    if (ChosenRoute == EOWEvacuationRoute::Unchosen || bEvacuationComplete ||
        RescuePointId.IsNone())
    {
        return;
    }

    bool bIsRequiredPoint = false;
    for (const AOWEvacuationRescuePoint* Point : RequiredRescuePoints)
    {
        if (IsValid(Point) && Point->GetRescuePointId() == RescuePointId)
        {
            bIsRequiredPoint = true;
            break;
        }
    }
    if (!bIsRequiredPoint)
    {
        return;
    }

    SecuredRescuePointIds.Add(RescuePointId);
    OnEvacuationProgress.Broadcast(SecuredRescuePointIds.Num(), RequiredRescuePoints.Num());
    TryCompleteEvacuation();
}

void AOWChapterTwoEvacuationObjective::TryCompleteEvacuation()
{
    if (bEvacuationComplete || ChosenRoute == EOWEvacuationRoute::Unchosen ||
        SecuredRescuePointIds.Num() != RequiredRescuePoints.Num() ||
        !IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != 2 ||
        CampaignDirector->GetCurrentBeatId() != RequiredBeatId ||
        !CampaignDirector->CompleteCurrentBeat(RequiredBeatId))
    {
        return;
    }

    bEvacuationComplete = true;
    OnEvacuationCompleted.Broadcast(FName(TEXT("EvacuationRoute")));
    ExposedRouteVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    ProtectedRouteVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
