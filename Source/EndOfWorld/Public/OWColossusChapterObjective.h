#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWColossusChapterObjective.generated.h"

class AOWColossusBoss;
class AOWCampaignDirector;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWColossusChapterObjectiveEvent, bool, bCampaignBeatAccepted);

/** Converts the Colossus defeat into Chapter 2's ordered campaign progression. */
UCLASS()
class ENDOFWORLD_API AOWColossusChapterObjective : public AActor
{
    GENERATED_BODY()

public:
    AOWColossusChapterObjective();

    UPROPERTY(BlueprintAssignable, Category="Colossus|Chapter Progression")
    FOWColossusChapterObjectiveEvent OnColossusDefeatProgression;

    UFUNCTION(BlueprintCallable, Category="Colossus|Chapter Progression")
    bool BindToColossus();

protected:
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus|Chapter Progression")
    TObjectPtr<AOWColossusBoss> Colossus;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus|Chapter Progression")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

private:
    UFUNCTION()
    void HandleColossusDefeated(AOWColossusBoss* DefeatedBoss);
    bool bBound = false;
};
