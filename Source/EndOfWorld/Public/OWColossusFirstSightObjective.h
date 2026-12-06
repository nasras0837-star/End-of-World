#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWColossusFirstSightObjective.generated.h"

class UBoxComponent;
class UPrimitiveComponent;
class AOWCampaignDirector;
class AOWColossusBoss;
class AOWPlayerCharacter;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOWColossusFirstSightEvent);

/**
 * Chapter 2 reveal and survival beat. The Colossus is introduced, then Mike
 * must remain alive and active through the configured encounter window.
 */
UCLASS()
class ENDOFWORLD_API AOWColossusFirstSightObjective : public AActor
{
    GENERATED_BODY()

public:
    AOWColossusFirstSightObjective();

    UPROPERTY(BlueprintAssignable, Category="Colossus|First Sight|Events")
    FOWColossusFirstSightEvent OnColossusRevealStarted;

    UPROPERTY(BlueprintAssignable, Category="Colossus|First Sight|Events")
    FOWColossusFirstSightEvent OnSurvivalStarted;

    UPROPERTY(BlueprintAssignable, Category="Colossus|First Sight|Events")
    FOWColossusFirstSightEvent OnSurvivalFailed;

    UPROPERTY(BlueprintAssignable, Category="Colossus|First Sight|Events")
    FOWColossusFirstSightEvent OnFirstSightCompleted;

    UFUNCTION(BlueprintCallable, Category="Colossus|First Sight")
    bool BeginFirstSight();

    UFUNCTION(BlueprintPure, Category="Colossus|First Sight")
    bool IsSurvivalActive() const { return bSurvivalActive; }

    UFUNCTION(BlueprintPure, Category="Colossus|First Sight")
    bool HasRevealPlayed() const { return bRevealPlayed; }

    UFUNCTION(BlueprintImplementableEvent, Category="Colossus|First Sight|Presentation")
    void PlayColossusRevealSequence();

    UFUNCTION(BlueprintImplementableEvent, Category="Colossus|First Sight|Presentation")
    void PresentSurvivalFailure();

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Colossus|First Sight")
    TObjectPtr<UBoxComponent> StartVolume;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus|First Sight")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus|First Sight")
    TObjectPtr<AOWColossusBoss> Colossus;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Colossus|First Sight")
    TObjectPtr<AOWPlayerCharacter> Mike;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|First Sight", meta=(ClampMin="1.0"))
    float RequiredSurvivalSeconds = 45.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|First Sight", meta=(ClampMin="0.05"))
    float SurvivalPollInterval = 0.25f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus|First Sight")
    FName RequiredBeatId = FName(TEXT("FirstSight"));

    UFUNCTION()
    void HandleStartVolumeOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

private:
    void PollSurvival();
    void FailSurvival();
    void CompleteFirstSight();

    float SurvivalElapsedSeconds = 0.0f;
    bool bRevealPlayed = false;
    bool bSurvivalActive = false;
    bool bFirstSightComplete = false;
    FTimerHandle SurvivalTimerHandle;
};
