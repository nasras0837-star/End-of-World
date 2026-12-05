#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWCheckpointTrigger.generated.h"

class UBoxComponent;
class UPrimitiveComponent;

UCLASS()
class ENDOFWORLD_API AOWCheckpointTrigger : public AActor
{
    GENERATED_BODY()

public:
    AOWCheckpointTrigger();

    UFUNCTION(BlueprintCallable, Category="Campaign|Checkpoint")
    void ResetCheckpointTrigger() { bHasSaved = false; }

    UFUNCTION(BlueprintImplementableEvent, Category="Campaign|Checkpoint")
    void OnCheckpointSaved(FName SavedCheckpointId, bool bSuccess);

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Checkpoint")
    TObjectPtr<UBoxComponent> TriggerVolume;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Campaign|Checkpoint")
    FName CheckpointId = NAME_None;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Campaign|Checkpoint", meta=(ClampMin="1", ClampMax="10"))
    int32 ChapterIndex = 1;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Campaign|Checkpoint")
    TArray<FName> CompletedObjectives;

    UFUNCTION()
    void HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

private:
    bool bHasSaved = false;
};
