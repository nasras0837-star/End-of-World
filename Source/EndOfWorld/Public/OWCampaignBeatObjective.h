#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWCampaignBeatObjective.generated.h"

class AOWCampaignDirector;
class AOWEncounterDirector;
class AOWPlayerCharacter;
class UBoxComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWCampaignObjectiveProgress, int32, Remaining);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWCampaignObjectiveFinished, FName, BeatId);

/**
 * Reusable, strict-order objective node for chapters whose bespoke gameplay is
 * authored in Blueprint. It can gate completion on an encounter, destroyed
 * target actors, and/or unique authored action IDs.
 */
UCLASS()
class ENDOFWORLD_API AOWCampaignBeatObjective : public AActor
{
    GENERATED_BODY()

public:
    AOWCampaignBeatObjective();

    UPROPERTY(BlueprintAssignable, Category="Campaign Objective|Events")
    FOWCampaignObjectiveProgress OnObjectiveProgressChanged;

    UPROPERTY(BlueprintAssignable, Category="Campaign Objective|Events")
    FOWCampaignObjectiveFinished OnObjectiveCompleted;

    UFUNCTION(BlueprintCallable, Category="Campaign Objective")
    bool BeginObjective();

    /** Call from authored interactions, sabotage steps, traversal events, or story actions. */
    UFUNCTION(BlueprintCallable, Category="Campaign Objective")
    bool RegisterObjectiveAction(FName ActionId);

    UFUNCTION(BlueprintPure, Category="Campaign Objective")
    int32 GetRemainingRequirements() const;

    UFUNCTION(BlueprintPure, Category="Campaign Objective")
    bool IsObjectiveActive() const { return bObjectiveActive; }

    UFUNCTION(BlueprintPure, Category="Campaign Objective")
    bool IsObjectiveComplete() const { return bObjectiveComplete; }

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign Objective")
    TObjectPtr<UBoxComponent> PlayerStartVolume;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Campaign Objective|Progression")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Campaign Objective|Progression")
    int32 RequiredChapterNumber = 1;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Campaign Objective|Progression")
    FName RequiredBeatId = NAME_None;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Campaign Objective|Requirements")
    TObjectPtr<AOWEncounterDirector> RequiredEncounter;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Campaign Objective|Requirements")
    TArray<TObjectPtr<AActor>> RequiredDestroyedTargets;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Campaign Objective|Requirements")
    TArray<FName> RequiredActionIds;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Campaign Objective|Trigger")
    bool bStartOnPlayerOverlap = true;

    UFUNCTION(BlueprintImplementableEvent, Category="Campaign Objective|Presentation")
    void OnObjectiveBegan();

    UFUNCTION(BlueprintImplementableEvent, Category="Campaign Objective|Presentation")
    void OnObjectiveActionAccepted(FName ActionId, int32 Remaining);

    UFUNCTION(BlueprintImplementableEvent, Category="Campaign Objective|Presentation")
    void OnObjectiveRejected(FName Reason);

private:
    UFUNCTION()
    void HandlePlayerOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    UFUNCTION()
    void HandleTargetDestroyed(AActor* DestroyedActor);

    UFUNCTION()
    void HandleEncounterCompleted();

    void TryCompleteObjective();
    bool ValidateConfiguration() const;

    UPROPERTY()
    TSet<TObjectPtr<AActor>> DestroyedTargets;

    UPROPERTY()
    TSet<FName> RegisteredActionIds;

    bool bObjectiveActive = false;
    bool bObjectiveComplete = false;
    bool bEncounterComplete = false;
};
