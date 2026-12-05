#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWStagedDestructionActor.generated.h"

class USceneComponent;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class EOWDestructionStage : uint8
{
    Intact UMETA(DisplayName="Intact"),
    Damaged UMETA(DisplayName="Damaged"),
    Destroyed UMETA(DisplayName="Destroyed")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOWDestructionStageChanged, EOWDestructionStage, PreviousStage, EOWDestructionStage, NewStage);

/**
 * Reusable staged destruction actor for city buildings, monuments, and large props.
 * Assign authored intact/damaged/destroyed mesh variants in a Blueprint child.
 * The stage event is the hook for authored collapse animation, debris, audio, VFX,
 * camera response, civilian reactions, and mission scripting.
 */
UCLASS(Blueprintable)
class ENDOFWORLD_API AOWStagedDestructionActor : public AActor
{
    GENERATED_BODY()

public:
    AOWStagedDestructionActor();

    UFUNCTION(BlueprintCallable, Category="Destruction")
    void ApplyDestructionDamage(float Damage);

    UFUNCTION(BlueprintCallable, Category="Destruction")
    void SetDestructionStage(EOWDestructionStage NewStage);

    UFUNCTION(BlueprintCallable, Category="Destruction")
    void ResetDestruction();

    UFUNCTION(BlueprintPure, Category="Destruction")
    EOWDestructionStage GetDestructionStage() const { return CurrentStage; }

    UPROPERTY(BlueprintAssignable, Category="Destruction")
    FOWDestructionStageChanged OnDestructionStageChanged;

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Destruction")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Destruction")
    TObjectPtr<UStaticMeshComponent> IntactMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Destruction")
    TObjectPtr<UStaticMeshComponent> DamagedMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Destruction")
    TObjectPtr<UStaticMeshComponent> DestroyedMesh;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Destruction")
    EOWDestructionStage CurrentStage = EOWDestructionStage::Intact;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Destruction", meta=(ClampMin="1.0"))
    float DamageToAdvanceStage = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Destruction")
    float AccumulatedDamage = 0.0f;

    UFUNCTION(BlueprintImplementableEvent, Category="Destruction", meta=(DisplayName="On Destruction Stage Changed"))
    void ReceiveDestructionStageChanged(EOWDestructionStage PreviousStage, EOWDestructionStage NewStage);

private:
    void RefreshStagePresentation();
};
