#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWLethalAssemblyObjective.generated.h"

class AOWLethalSquadMember;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWLethalAssemblyCompleted, AOWLethalAssemblyObjective*, Objective);

/** Tracks the required LETHAL members reaching the authored rally point. */
UCLASS()
class ENDOFWORLD_API AOWLethalAssemblyObjective : public AActor
{
    GENERATED_BODY()

public:
    AOWLethalAssemblyObjective();

    UPROPERTY(BlueprintAssignable, Category="LETHAL|Assembly|Events")
    FOWLethalAssemblyCompleted OnAssemblyCompleted;

    UFUNCTION(BlueprintCallable, Category="LETHAL|Assembly")
    bool BeginAssemblyObjective();

    UFUNCTION(BlueprintCallable, Category="LETHAL|Assembly")
    bool RegisterMemberAtRallyPoint(AOWLethalSquadMember* Member);

    UFUNCTION(BlueprintPure, Category="LETHAL|Assembly")
    int32 GetAssembledMemberCount() const { return AssembledMembers.Num(); }

    UFUNCTION(BlueprintPure, Category="LETHAL|Assembly")
    int32 GetRequiredMemberCount() const { return RequiredMemberCount; }

    UFUNCTION(BlueprintPure, Category="LETHAL|Assembly")
    bool IsAssemblyComplete() const { return bAssemblyComplete; }

protected:
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="LETHAL|Assembly")
    TArray<TObjectPtr<AOWLethalSquadMember>> RequiredMembers;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="LETHAL|Assembly", meta=(ClampMin="1"))
    int32 RequiredMemberCount = 3;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="LETHAL|Assembly", meta=(ClampMin="100.0"))
    float RallyRadius = 650.0f;

    UFUNCTION(BlueprintImplementableEvent, Category="LETHAL|Assembly")
    void OnAssemblyObjectiveStarted(int32 RequiredCount);

    UFUNCTION(BlueprintImplementableEvent, Category="LETHAL|Assembly")
    void OnSquadMemberReachedRallyPoint(AOWLethalSquadMember* Member, int32 AssembledCount);

    UFUNCTION(BlueprintImplementableEvent, Category="LETHAL|Assembly")
    void OnAllRequiredSquadMembersAssembled();

private:
    UPROPERTY(Transient)
    TSet<TObjectPtr<AOWLethalSquadMember>> AssembledMembers;

    bool bObjectiveStarted = false;
    bool bAssemblyComplete = false;
};
