#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWClassSelectionStation.generated.h"

class UBoxComponent;
class UPrimitiveComponent;
class AOWPlayerCharacter;

/** Safehouse/briefing-room trigger that temporarily authorizes Mike to change specialization. */
UCLASS()
class ENDOFWORLD_API AOWClassSelectionStation : public AActor
{
    GENERATED_BODY()

public:
    AOWClassSelectionStation();

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Station")
    TObjectPtr<UBoxComponent> InteractionVolume;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Station")
    FText StationName = FText::FromString(TEXT("LETHAL BRIEFING STATION"));

    UFUNCTION()
    void HandlePlayerEntered(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    UFUNCTION()
    void HandlePlayerLeft(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex);

    UFUNCTION(BlueprintImplementableEvent, Category="Station")
    void OnMikeEnteredClassSelectionStation(AOWPlayerCharacter* Mike, FText DisplayName);

    UFUNCTION(BlueprintImplementableEvent, Category="Station")
    void OnMikeLeftClassSelectionStation(AOWPlayerCharacter* Mike);
};
