#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWNoraAllianceProgression.generated.h"

class AOWCampaignDirector;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOWNoraAllianceEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWNoraConversationProgress, int32, Remaining);

UCLASS()
class ENDOFWORLD_API AOWNoraAllianceProgression : public AActor
{
    GENERATED_BODY()

public:
    AOWNoraAllianceProgression();

    UPROPERTY(BlueprintAssignable, Category="Chapter 6|Nora|Events")
    FOWNoraAllianceEvent OnNoraVoluntaryAllianceAccepted;

    UPROPERTY(BlueprintAssignable, Category="Chapter 6|Nora|Events")
    FOWNoraAllianceEvent OnNoraIntegratedIntoSquad;

    UPROPERTY(BlueprintAssignable, Category="Chapter 6|Nora|Events")
    FOWNoraConversationProgress OnConversationProgressChanged;

    UFUNCTION(BlueprintCallable, Category="Chapter 6|Nora")
    bool NotifyNoraDefeated();

    UFUNCTION(BlueprintCallable, Category="Chapter 6|Nora")
    bool ConfirmNoraCaptured();

    UFUNCTION(BlueprintCallable, Category="Chapter 6|Nora")
    bool RegisterConversationMilestone(FName MilestoneId);

    UFUNCTION(BlueprintCallable, Category="Chapter 6|Nora")
    bool ConfirmVoluntaryAlliance();

    UFUNCTION(BlueprintCallable, Category="Chapter 6|Nora")
    bool ConfirmNewFormation();

    UFUNCTION(BlueprintPure, Category="Chapter 6|Nora")
    bool IsNoraAllied() const { return bNoraAllied; }

    UFUNCTION(BlueprintPure, Category="Chapter 6|Nora")
    int32 GetRemainingConversationMilestones() const;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Chapter 6|Nora")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

private:
    UFUNCTION()
    void HandleCampaignBeatStarted(int32 ChapterNumber, FName BeatId, int32 BeatIndex);
    void RestoreProgressFromCampaign();
    bool IsOnBeat(FName BeatId) const;
    bool CompleteBeat(FName BeatId);

    TSet<FName> CompletedConversationMilestones;
    bool bNoraDefeated = false;
    bool bNoraCaptured = false;
    bool bNoraAllied = false;
    bool bNoraIntegrated = false;
};
