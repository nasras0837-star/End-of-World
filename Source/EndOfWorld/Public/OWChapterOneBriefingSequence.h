#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWChapterOneBriefingSequence.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWChapterOneBriefingCompleted, class AOWChapterOneBriefingSequence*, Sequence);

/** Blueprint presentation handoff for the ReachMarshall mission beat. */
UCLASS()
class ENDOFWORLD_API AOWChapterOneBriefingSequence : public AActor
{
    GENERATED_BODY()
public:
    AOWChapterOneBriefingSequence();

    UFUNCTION(BlueprintCallable, Category="Chapter 1|Briefing")
    bool BeginBriefing();

    UFUNCTION(BlueprintCallable, Category="Chapter 1|Briefing")
    bool CompleteBriefing();

    UFUNCTION(BlueprintPure, Category="Chapter 1|Briefing")
    bool HasBriefingStarted() const { return bBriefingStarted; }

    UFUNCTION(BlueprintPure, Category="Chapter 1|Briefing")
    bool IsBriefingComplete() const { return bBriefingComplete; }

    UPROPERTY(BlueprintAssignable, Category="Chapter 1|Briefing|Events")
    FOWChapterOneBriefingCompleted OnBriefingCompleted;

protected:
    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 1|Briefing")
    void OnBriefingPresentationRequested();

    UFUNCTION(BlueprintImplementableEvent, Category="Chapter 1|Briefing")
    void OnBriefingPresentationCompleted();

private:
    bool bBriefingStarted = false;
    bool bBriefingComplete = false;
};
