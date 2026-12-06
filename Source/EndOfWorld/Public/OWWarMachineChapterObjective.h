#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWWarMachineChapterObjective.generated.h"

class AOWCampaignDirector;
class AOWSupremeWarMachine;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWWarMachineChapterProgression, bool, bAccepted);

/** Chapter 3 boss-to-campaign progression bridge for the War Machine encounter. */
UCLASS()
class ENDOFWORLD_API AOWWarMachineChapterObjective : public AActor
{
    GENERATED_BODY()

public:
    AOWWarMachineChapterObjective();

    UPROPERTY(BlueprintAssignable, Category="Chapter 3|War Machine|Events")
    FOWWarMachineChapterProgression OnWarMachineBossProgressionResolved;

    UFUNCTION(BlueprintCallable, Category="Chapter 3|War Machine")
    bool BeginBossObjective();

    UFUNCTION(BlueprintPure, Category="Chapter 3|War Machine")
    bool IsBossObjectiveComplete() const { return bComplete; }

protected:
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Chapter 3|War Machine")
    TObjectPtr<AOWSupremeWarMachine> WarMachine;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Chapter 3|War Machine|Progression")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Chapter 3|War Machine|Progression")
    FName RequiredBeatId = FName(TEXT("WarMachineBoss"));

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 3|War Machine|Presentation")
    void OnWarMachineBossDefeated();

private:
    UFUNCTION()
    void HandleWarMachineDefeated(AOWSupremeWarMachine* DefeatedMachine);

    bool bStarted = false;
    bool bComplete = false;
};
