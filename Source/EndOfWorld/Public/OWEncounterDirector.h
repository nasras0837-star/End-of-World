#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWEncounterDirector.generated.h"

class AOWSupremeInfantry;
class AOWChapterOneCombatArena;
class AOWCampaignDirector;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOWEncounterCompletedNative);

UENUM(BlueprintType)
enum class EOWEncounterArena : uint8
{
    Street, Interior, Vertical, OpenPerimeter, Vehicle, Ship, BossArena
};

UENUM(BlueprintType)
enum class EOWEncounterObjective : uint8
{
    Survive, Rescue, Escort, Defend, Disable, Traverse, Duel, Escape
};

UENUM(BlueprintType)
enum class EOWEncounterThreatDirection : uint8
{
    Front, Crossfire, Elevated, Flank, Rear, Mixed
};

UENUM(BlueprintType)
enum class EOWEncounterHazard : uint8
{
    None, Collapse, Fire, Electrical, MovingPlatform, Machinery, Vehicle, Environmental
};

UENUM(BlueprintType)
enum class EOWEncounterMovement : uint8
{
    Hold, Push, Retreat, Traverse, Climb, Vehicle, Circle
};

UENUM(BlueprintType)
enum class EOWEncounterSquadOpportunity : uint8
{
    None, Suppress, Flank, Breach, PrecisionMark, Rescue, Defend
};

USTRUCT(BlueprintType)
struct FOWEncounterSpawn
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Encounter")
    TSubclassOf<AOWSupremeInfantry> EnemyClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Encounter")
    FTransform SpawnTransform = FTransform::Identity;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Encounter|Spawn")
    FName SpawnMarkerName = NAME_None;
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

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Encounter|Variety")
    EOWEncounterArena Arena = EOWEncounterArena::Street;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Encounter|Variety")
    EOWEncounterObjective Objective = EOWEncounterObjective::Survive;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Encounter|Variety")
    EOWEncounterThreatDirection ThreatDirection = EOWEncounterThreatDirection::Front;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Encounter|Variety")
    EOWEncounterHazard Hazard = EOWEncounterHazard::None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Encounter|Variety")
    EOWEncounterMovement MovementDemand = EOWEncounterMovement::Hold;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Encounter|Variety")
    EOWEncounterSquadOpportunity SquadOpportunity = EOWEncounterSquadOpportunity::None;
};

UCLASS()
class ENDOFWORLD_API AOWEncounterDirector : public AActor
{
    GENERATED_BODY()

public:
    AOWEncounterDirector();

    UPROPERTY(BlueprintAssignable, Category="Encounter|Events")
    FOWEncounterCompletedNative OnEncounterCompletedNative;

    UFUNCTION(BlueprintCallable, Category="Encounter")
    bool StartEncounter();

    UFUNCTION(BlueprintCallable, Category="Encounter")
    bool ValidateEncounter();

    UFUNCTION(BlueprintCallable, Category="Encounter")
    void ResetEncounter();

    UFUNCTION(BlueprintPure, Category="Encounter")
    bool IsEncounterActive() const { return bEncounterActive; }

    UFUNCTION(BlueprintImplementableEvent, Category="Encounter")
    void OnEncounterStarted();

    UFUNCTION(BlueprintImplementableEvent, Category="Encounter|Validation")
    void OnEncounterConfigurationInvalid(FName WaveId, int32 SpawnIndex);

    UFUNCTION(BlueprintImplementableEvent, Category="Encounter")
    void OnEncounterReinforcementsTelegraphed(FName WaveId, int32 WaveIndex, float LeadTime);

    UFUNCTION(BlueprintImplementableEvent, Category="Encounter")
    void OnEncounterWaveStarted(FName WaveId, int32 WaveIndex);

    UFUNCTION(BlueprintImplementableEvent, Category="Encounter|Squad")
    void OnEncounterSquadOpportunity(FName WaveId, EOWEncounterSquadOpportunity Opportunity);

    UFUNCTION(BlueprintImplementableEvent, Category="Encounter")
    void OnEncounterVarietyWarning(FName PreviousWaveId, FName CurrentWaveId, int32 DifferentSignatureDimensions);

    UFUNCTION(BlueprintImplementableEvent, Category="Encounter")
    void OnEncounterCompleted();

    UFUNCTION(BlueprintImplementableEvent, Category="Encounter|Spawn")
    void OnEncounterSpawnFailed(FName WaveId, int32 SpawnIndex);

    UFUNCTION(BlueprintImplementableEvent, Category="Encounter")
    void OnEncounterAborted(FName WaveId, int32 SpawnIndex);

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Encounter")
    TArray<FOWEncounterWave> Waves;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Encounter")
    bool bStartAutomatically = false;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Encounter|Spawn")
    TObjectPtr<AOWChapterOneCombatArena> SpawnMarkerSource;

    /** Optional: complete this campaign beat when all encounter waves are cleared. */
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Encounter|Campaign")
    TObjectPtr<AOWCampaignDirector> CampaignDirector;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Encounter|Campaign")
    FName CampaignBeatId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Encounter", meta=(ClampMin="0.1"))
    float CompletionPollInterval = 0.5f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Encounter", meta=(ClampMin="1"))
    int32 MaxAliveEnemies = 18;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Encounter|Pacing", meta=(ClampMin="0.0"))
    float ReinforcementTelegraphLeadTime = 2.5f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Encounter|Pacing", meta=(ClampMin="0.0"))
    float SpawnInterval = 0.65f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Encounter|Variety", meta=(ClampMin="0", ClampMax="6"))
    int32 MinimumSignatureDifferences = 2;

private:
    void BeginNextWave();
    void TelegraphCurrentWave();
    void SpawnCurrentWave();
    void SpawnNextEnemy();
    void AbortEncounter(FName WaveId, int32 SpawnIndex);
    void PollEncounterCompletion();
    int32 CountLivingEnemies() const;
    int32 CountSignatureDifferences(const FOWEncounterWave& A, const FOWEncounterWave& B) const;

    UPROPERTY(Transient)
    TArray<TObjectPtr<AOWSupremeInfantry>> SpawnedEnemies;

    int32 CurrentWaveIndex = INDEX_NONE;
    int32 CurrentSpawnIndex = 0;
    bool bEncounterActive = false;
    FTimerHandle WaveTimer;
    FTimerHandle PollTimer;
    FTimerHandle SpawnTimer;
};
