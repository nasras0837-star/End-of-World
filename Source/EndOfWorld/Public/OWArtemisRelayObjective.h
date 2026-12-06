#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWArtemisRelayObjective.generated.h"

class AOWCampaignDirector;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOWArtemisRelayProgress, FName, RelayId, int32, Remaining);

UCLASS()
class ENDOFWORLD_API AOWArtemisRelayObjective : public AActor
{
    GENERATED_BODY()

public:
    AOWArtemisRelayObjective();

    UPROPERTY(BlueprintAssignable, Category="Chapter 8|Relay|Events")
    FOWArtemisRelayProgress OnRelayDisabled;

    UFUNCTION(BlueprintCallable, Category="Chapter 8|Relay")
    bool BeginRelayNetwork();

    UFUNCTION(BlueprintCallable, Category="Chapter 8|Relay")
    bool RegisterRelayDisabled(FName RelayId);

    UFUNCTION(BlueprintPure, Category="Chapter 8|Relay")
    int32 GetRemainingRelays() const;

protected:
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Chapter 8|Relay")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Chapter 8|Relay")
    TArray<FName> RequiredRelayIds;

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 8|Relay|Presentation")
    void OnRelayNetworkBegan();

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 8|Relay|Presentation")
    void OnRelayNetworkCompleted();

private:
    TSet<FName> DisabledRelays;
    bool bActive = false;
    bool bComplete = false;
};
