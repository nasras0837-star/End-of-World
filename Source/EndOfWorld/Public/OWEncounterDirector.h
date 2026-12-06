#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWEncounterDirector.generated.h"

class AOWSupremeInfantry;

USTRUCT(BlueprintType)
struct FOWEncounterSpawn
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Encounter")
    TSubclassOf<AOWSupremeInfantry> EnemyClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Encounter")
    FTransform SpawnTransform = FTransform::Identity;
};

USTRUCT(BlueprintType)
struct FOWEncounterWave
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Encounter")
    FName WaveId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Encounter")
    TArray<FOWEncounterSpawn> Spawns;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Encounter", meta=(ClampMin="0.0"))
    float DelayAfterPreviousWave = 2.0f;
};

UCLASS()
class ENDOFWORLD_API AOWEncounterDirector : public AActor
{
    GENERATED_BODY()

public:
    AOWEncounterDirector();

protected:
    virtual void BeginPlay() override;

    UFUNCTION(BlueprintCallable, Category="Encounter")
    bool StartEncounter();

    UFUNCTION(BlueprintCallable, Category="Encounter")
    void ResetEncounter();

    UFUNCTION(BlueprintPure, Category="Encounter")
    bool IsEncounterActive() const { return bEncounterActive; }

    UFUNCTION(BlueprintImplementableEvent, Category="Encounter")
    void OnEncounterStarted();

    UFUNCTION(BlueprintImplementableEvent, Category="Encounter")
    void OnEncounterWaveStarted(FName WaveId, int32 WaveIndex);

    UFUNCTION(BlueprintImplementableEvent, Category="Encounter")
    void OnEncounterCompleted();

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Encounter")
    TArray<FOWEncounterWave> Waves;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Encounter")
    bool bStartAutomatically = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Encounter", meta=(ClampMin="0.1"))
    float CompletionPollInterval = 0.5f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Encounter", meta=(ClampMin="1"))
    int32 MaxAliveEnemies = 18;

private:
    void BeginNextWave();
    void SpawnCurrentWave();
    void PollEncounterCompletion();
    int32 CountLivingEnemies() const;

    UPROPERTY(Transient)
    TArray<TObjectPtr<AOWSupremeInfantry>> SpawnedEnemies;

    int32 CurrentWaveIndex = INDEX_NONE;
    bool bEncounterActive = false;
    bool bWaitingForWave = false;
    FTimerHandle WaveTimer;
    FTimerHandle PollTimer;
};
