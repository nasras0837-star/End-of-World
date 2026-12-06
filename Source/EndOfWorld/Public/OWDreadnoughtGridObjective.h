#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWDreadnoughtGridObjective.generated.h"

class AOWCampaignDirector;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOWDreadnoughtGridProgress, FName, NodeId, int32, NodesRemaining);

/** Chapter 4's three-space deployment-grid sabotage objective. */
UCLASS()
class ENDOFWORLD_API AOWDreadnoughtGridObjective : public AActor
{
    GENERATED_BODY()

public:
    AOWDreadnoughtGridObjective();

    UPROPERTY(BlueprintAssignable, Category="Chapter 4|Deployment Grid|Events")
    FOWDreadnoughtGridProgress OnGridNodeDisabled;

    UFUNCTION(BlueprintCallable, Category="Chapter 4|Deployment Grid")
    bool BeginGridObjective();

    UFUNCTION(BlueprintCallable, Category="Chapter 4|Deployment Grid")
    bool RegisterGridNodeDisabled(FName NodeId);

    UFUNCTION(BlueprintPure, Category="Chapter 4|Deployment Grid")
    int32 GetRemainingGridNodes() const;

    UFUNCTION(BlueprintPure, Category="Chapter 4|Deployment Grid")
    bool IsGridObjectiveComplete() const { return bComplete; }

protected:
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Chapter 4|Deployment Grid")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Chapter 4|Deployment Grid")
    TArray<FName> RequiredNodeIds;

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 4|Deployment Grid|Presentation")
    void OnDeploymentGridBegan();

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 4|Deployment Grid|Presentation")
    void OnDeploymentGridCompleted();

private:
    TSet<FName> DisabledNodeIds;
    bool bActive = false;
    bool bComplete = false;
};
