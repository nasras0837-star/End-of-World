#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OWLethalSquadMember.generated.h"

class AAIController;
class AOWSupremeInfantry;
class AOWCoverPoint;

UENUM(BlueprintType)
enum class EOWLethalRole : uint8
{
    AndreBreacher UMETA(DisplayName="Andre - Breacher"),
    MarcelloHunter UMETA(DisplayName="Marcello - Hunter"),
    HankHeavySupport UMETA(DisplayName="Hank - Heavy Support"),
    SofiaPrecision UMETA(DisplayName="Sofia - Precision"),
    MarshallCommand UMETA(DisplayName="Marshall - Command"),
    NoraStrategist UMETA(DisplayName="Nora - Strategist")
};

UENUM(BlueprintType)
enum class EOWSquadCommand : uint8
{
    FollowPlayer UMETA(DisplayName="Follow Mike"),
    EngageTarget UMETA(DisplayName="Engage Target"),
    HoldPosition UMETA(DisplayName="Hold Position")
};

/**
 * First-pass LETHAL squad AI foundation. Requires a placed/spawned character
 * Blueprint with a mesh, animation, navigation, and a configured combat role.
 * Weapon presentation and authored animations are Blueprint responsibilities.
 */
UENUM(BlueprintType)
enum class EOWSquadTacticalOrder : uint8
{
    None, Suppress, Flank, Breach, PrecisionMark, Rescue, Defend
};

UCLASS()
class ENDOFWORLD_API AOWLethalSquadMember : public ACharacter
{
    GENERATED_BODY()

public:
    AOWLethalSquadMember();

    UFUNCTION(BlueprintCallable, Category="LETHAL|Squad")
    void SetSquadCommand(EOWSquadCommand NewCommand, AActor* NewTarget = nullptr);

    UFUNCTION(BlueprintCallable, Category="LETHAL|Squad")
    void SetRole(EOWLethalRole NewRole);
    UFUNCTION(BlueprintCallable, Category="LETHAL|Squad|Assembly")
    void SetAwaitingAssembly(bool bAwaiting);

    /** Applies a temporary encounter order. Position orders use the supplied world location. */
    UFUNCTION(BlueprintCallable, Category="LETHAL|Squad|Tactics")
    void SetTacticalOrder(EOWSquadTacticalOrder NewOrder, AActor* NewTarget = nullptr, FVector WorldPosition = FVector::ZeroVector);

    UFUNCTION(BlueprintCallable, Category="LETHAL|Squad|Tactics")
    void ClearTacticalOrder();

    UFUNCTION(BlueprintPure, Category="LETHAL|Squad|Tactics")
    EOWSquadTacticalOrder GetTacticalOrder() const { return TacticalOrder; }

    UFUNCTION(BlueprintPure, Category="LETHAL|Squad")
    EOWLethalRole GetRole() const { return SquadRole; }

    UFUNCTION(BlueprintPure, Category="LETHAL|Squad")
    EOWSquadCommand GetSquadCommand() const { return SquadCommand; }

    UFUNCTION(BlueprintImplementableEvent, Category="LETHAL|Combat")
    void OnSquadWeaponFired(AActor* Target, FVector ImpactPoint, bool bHit);

    UFUNCTION(BlueprintImplementableEvent, Category="LETHAL|Cover")
    void OnSquadCoverStateChanged(AOWCoverPoint* CoverPoint, bool bInCover);

    UFUNCTION(BlueprintImplementableEvent, Category="LETHAL|Cover")
    void OnSquadCoverPeekRequested(AActor* Target);

    UFUNCTION(BlueprintImplementableEvent, Category="LETHAL|Squad")
    void OnSquadCommandChanged(EOWSquadCommand NewCommand);

    UFUNCTION(BlueprintImplementableEvent, Category="LETHAL|Squad|Tactics")
    void OnSquadTacticalInteractionReached(EOWSquadTacticalOrder Order, AActor* Target);

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    void UpdateSquadBehavior();
    void FindCombatTarget();
    void FireAtTarget();
    void AssistDownedMike(AActor* PlayerActor);
    void FinishMikeRevive();
    FVector GetFollowOffset() const;
    FVector GetCombatPosition(const AActor* Target, const AActor* Player) const;
    float GetPreferredEngagementRadius() const;
    void RequestMoveToActor(AAIController* AI, AActor* Target, float AcceptanceRadius);
    void RequestMoveToLocation(AAIController* AI, const FVector& Goal, float AcceptanceRadius);
    void StopSquadMovement(AAIController* AI);
    bool IsValidCombatTarget(const AActor* Target) const;
    float ScoreAutonomousCombatTarget(const AOWSupremeInfantry* Candidate, const AActor* Player) const;
    bool HasLineOfSightTo(const AActor* Target, const FVector& ObserverLocation) const;
    AOWCoverPoint* FindBestCoverPoint(const AActor* Threat, FVector& OutSafeLocation, const AOWCoverPoint* AvoidCover = nullptr) const;
    void ReleaseCurrentCover();
    bool IsCurrentCoverSafeAgainst(const AActor* Threat) const;
    int32 CountNearbySquadMembersHoldingCover(const AActor* Threat) const;
    bool IsForwardCoverRole() const;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="LETHAL|Squad", meta=(AllowPrivateAccess="true"))
    EOWLethalRole SquadRole = EOWLethalRole::AndreBreacher;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="LETHAL|Squad", meta=(AllowPrivateAccess="true"))
    EOWSquadCommand SquadCommand = EOWSquadCommand::FollowPlayer;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="LETHAL|Squad", meta=(AllowPrivateAccess="true"))
    float FollowDistance = 260.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="LETHAL|Combat", meta=(AllowPrivateAccess="true"))
    float CombatRange = 1800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="LETHAL|Combat", meta=(AllowPrivateAccess="true"))
    float WeaponDamage = 18.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="LETHAL|Combat", meta=(AllowPrivateAccess="true"))
    float FireInterval = 0.8f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="LETHAL|Combat", meta=(AllowPrivateAccess="true"))
    float TargetSearchRadius = 2600.0f;

    UPROPERTY(Transient)
    TObjectPtr<AActor> ExplicitTarget;

    UPROPERTY(Transient)
    TObjectPtr<AActor> TacticalTarget;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="LETHAL|Squad|Tactics", meta=(AllowPrivateAccess="true"))
    EOWSquadTacticalOrder TacticalOrder = EOWSquadTacticalOrder::None;

    FVector TacticalWorldPosition = FVector::ZeroVector;
    bool bHasTacticalWorldPosition = false;
    bool bTacticalInteractionReported = false;

    UPROPERTY(Transient)
    TObjectPtr<AActor> CurrentTarget;

    UPROPERTY(Transient)
    TObjectPtr<AOWCoverPoint> CurrentCoverPoint;

    bool bCoverStateReported = false;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="LETHAL|Squad|Assembly")
    bool bAwaitingAssembly = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="LETHAL|Cover", meta=(AllowPrivateAccess="true", ClampMin="100.0"))
    float CoverPressureDistance = 520.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="LETHAL|Cover", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
    float MinimumMikeSeparationAtCover = 480.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="LETHAL|Cover", meta=(AllowPrivateAccess="true", ClampMin="500.0"))
    float CoverSupportRadius = 2200.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="LETHAL|Cover", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
    float ForwardAdvanceBias = 0.35f;

    UPROPERTY(Transient)
    TObjectPtr<AActor> LastMoveActor;

    FVector LastMoveLocation = FVector::ZeroVector;
    bool bHasMoveRequest = false;

    FTimerHandle BehaviorTimer;
    FTimerHandle FireTimer;
    FTimerHandle ReviveTimer;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="LETHAL|Recovery", meta=(AllowPrivateAccess="true")) float ReviveInteractionRange = 190.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="LETHAL|Recovery", meta=(AllowPrivateAccess="true")) float ReviveChannelDuration = 4.0f;
    UFUNCTION(BlueprintImplementableEvent, Category="LETHAL|Recovery") void OnSquadMemberRevivingMike(bool bStarted);
    UFUNCTION(BlueprintImplementableEvent, Category="LETHAL|Recovery") void OnSquadMemberProtectingMike();
};
