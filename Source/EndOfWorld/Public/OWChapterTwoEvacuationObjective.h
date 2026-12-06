#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWChapterTwoEvacuationObjective.generated.h"

class UBoxComponent;
class UPrimitiveComponent;
class AOWCampaignDirector;
class AOWEvacuationRescuePoint;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWEvacuationRouteChosenEvent, FName, RouteId);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOWEvacuationProgressEvent, int32, Secured, int32, Required);

UENUM(BlueprintType)
enum class EOWEvacuationRoute : uint8
{
    Unchosen,
    ExposedShortcut,
    ProtectedFlank
};

/** Branching Chapter 2 route choice followed by mandatory civilian recovery. */
UCLASS()
class ENDOFWORLD_API AOWChapterTwoEvacuationObjective : public AActor
{
    GENERATED_BODY()

public:
    AOWChapterTwoEvacuationObjective();

    UPROPERTY(BlueprintAssignable, Category="Evacuation|Events")
    FOWEvacuationRouteChosenEvent OnEvacuationRouteChosen;

    UPROPERTY(BlueprintAssignable, Category="Evacuation|Events")
    FOWEvacuationProgressEvent OnEvacuationProgress;

    UPROPERTY(BlueprintAssignable, Category="Evacuation|Events")
    FOWEvacuationRouteChosenEvent OnEvacuationCompleted;

    UFUNCTION(BlueprintCallable, Category="Evacuation")
    bool ChooseRoute(EOWEvacuationRoute Route);

    UFUNCTION(BlueprintPure, Category="Evacuation")
    EOWEvacuationRoute GetChosenRoute() const { return ChosenRoute; }

    UFUNCTION(BlueprintPure, Category="Evacuation")
    int32 GetSecuredRescueCount() const { return SecuredRescuePointIds.Num(); }

    UFUNCTION(BlueprintPure, Category="Evacuation")
    bool IsEvacuationComplete() const { return bEvacuationComplete; }

    UFUNCTION(BlueprintImplementableEvent, Category="Evacuation|Presentation")
    void OnEvacuationRouteRejected();

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Evacuation")
    TObjectPtr<UBoxComponent> ExposedRouteVolume;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Evacuation")
    TObjectPtr<UBoxComponent> ProtectedRouteVolume;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Evacuation")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Evacuation")
    TArray<TObjectPtr<AOWEvacuationRescuePoint>> RequiredRescuePoints;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Evacuation")
    FName RequiredBeatId = FName(TEXT("EvacuationRoute"));

    UFUNCTION()
    void HandleExposedRouteOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    UFUNCTION()
    void HandleProtectedRouteOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    UFUNCTION()
    void HandleRescuePointSecured(FName RescuePointId);

private:
    EOWEvacuationRoute ChosenRoute = EOWEvacuationRoute::Unchosen;
    TSet<FName> SecuredRescuePointIds;
    bool bEvacuationComplete = false;

    void HandleRouteOverlap(AActor* OtherActor, EOWEvacuationRoute Route);
    bool ValidateRescuePoints() const;
    void TryCompleteEvacuation();
};
