#pragma once

#include "CoreMinimal.h"
#include "OWEncounterDirector.h"
#include "OWChapterOneOpeningEncounter.generated.h"

class AOWChapterOneCombatArena;

/**
 * First-contact encounter for the Chapter 1 city-to-transit route.
 * The Chapter 1 mission flow starts this encounter after its objective trigger fires.
 * The encounter director owns spawning and completion.
 */
UCLASS()
class ENDOFWORLD_API AOWChapterOneOpeningEncounter : public AOWEncounterDirector
{
    GENERATED_BODY()

public:
    AOWChapterOneOpeningEncounter();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Chapter 1|Opening Encounter")
    TObjectPtr<UBoxComponent> FirstContactTrigger;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Chapter 1|Opening Encounter")
    TObjectPtr<AOWChapterOneCombatArena> Arena;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Chapter 1|Opening Encounter")
    TSubclassOf<ACharacter> OpeningSupremeClass;

private:
    UFUNCTION()
    void HandleFirstContactOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    bool bFirstContactConsumed = false;
};
