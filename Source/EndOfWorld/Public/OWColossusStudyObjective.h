#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWColossusStudyObjective.generated.h"

class UBoxComponent;
class UPrimitiveComponent;
class AOWCampaignDirector;
class AOWColossusBoss;
class AOWColossusSupportEmitter;
class AOWPlayerCharacter;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOWColossusStudyProgressEvent, int32, Observed, int32, Required);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOWColossusStudyCompleteEvent);

/** Observe Colossus attack signatures and identify its armor-support emitters. */
UCLASS()
class ENDOFWORLD_API AOWColossusStudyObjective : public AActor
{
    GENERATED_BODY()

public:
    AOWColossusStudyObjective();

    UPROPERTY(BlueprintAssignable, Category="Colossus Study|Events")
    FOWColossusStudyProgressEvent OnAttackPatternObserved;

    UPROPERTY(BlueprintAssignable, Category="Colossus Study|Events")
    FOWColossusStudyProgressEvent OnSupportNetworkIdentified;

    UPROPERTY(BlueprintAssignable, Category="Colossus Study|Events")
    FOWColossusStudyCompleteEvent OnStudyCompleted;

    UFUNCTION(BlueprintCallable, Category="Colossus Study")
    bool BeginStudy();

    UFUNCTION(BlueprintCallable, Category="Colossus Study")
    bool ScanSupportNetwork();

    UFUNCTION(BlueprintPure, Category="Colossus Study")
    int32 GetObservedAttackPatternCount() const { return ObservedAttackPatternIds.Num(); }

    UFUNCTION(BlueprintPure, Category="Colossus Study")
    bool IsSupportNetworkIdentified() const { return bSupportNetworkScanned; }

    UFUNCTION(BlueprintPure, Category="Colossus Study")
    bool IsComplete() const { return bComplete; }

    UFUNCTION(BlueprintImplementableEvent, Category="Colossus Study|Presentation")
    void PresentAttackPatternAnalysis(FName AttackId, int32 ObservedCount, int32 RequiredCount);

    UFUNCTION(BlueprintImplementableEvent, Category="Colossus Study|Presentation")
    void PresentSupportNetworkScan(int32 EmitterCount);

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Colossus Study")
    TObjectPtr<UBoxComponent> StudyStartVolume;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Colossus Study")
    TObjectPtr<UBoxComponent> SupportScanVolume;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus Study")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus Study")
    TObjectPtr<AOWColossusBoss> Colossus;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus Study")
    TObjectPtr<AOWPlayerCharacter> Mike;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus Study")
    TArray<TObjectPtr<AOWColossusSupportEmitter>> RequiredSupportEmitters;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus Study")
    TArray<FName> RequiredAttackPatternIds;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus Study|Progression")
    FName RequiredBeatId = FName(TEXT("StudyTheBeast"));

    UFUNCTION()
    void HandleStudyStartOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    UFUNCTION()
    void HandleSupportScanOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    UFUNCTION()
    void HandleAttackTelegraph(FName AttackId, float TelegraphSeconds);

private:
    TSet<FName> ObservedAttackPatternIds;
    bool bStudyStarted = false;
    bool bSupportNetworkScanned = false;
    bool bComplete = false;

    bool IsCampaignBeatCurrent() const;
    bool ValidateStudyConfiguration() const;
    void TryCompleteStudy();
};
