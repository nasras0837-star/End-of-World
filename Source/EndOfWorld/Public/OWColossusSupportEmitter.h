#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OWColossusSupportEmitter.generated.h"

class AOWColossusSupportEmitter;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWColossusEmitterDisabledSignature, AOWColossusSupportEmitter*, Emitter);

/** Damageable field emitter that reinforces the Colossus' biological armor. */
UCLASS()
class ENDOFWORLD_API AOWColossusSupportEmitter : public AActor
{
    GENERATED_BODY()

public:
    AOWColossusSupportEmitter();

    UPROPERTY(BlueprintAssignable, Category="Colossus Emitter|Events")
    FOWColossusEmitterDisabledSignature OnEmitterDisabled;

    UFUNCTION(BlueprintPure, Category="Colossus Emitter")
    bool IsDisabled() const { return bDisabled; }

    UFUNCTION(BlueprintPure, Category="Colossus Emitter")
    float GetHealth() const { return CurrentHealth; }

    UFUNCTION(BlueprintImplementableEvent, Category="Colossus Emitter|Presentation")
    void OnEmitterDamaged(float AppliedDamage);

    UFUNCTION(BlueprintImplementableEvent, Category="Colossus Emitter|Presentation")
    void OnEmitterShutDown();

protected:
    virtual void BeginPlay() override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Colossus Emitter")
    TObjectPtr<class UBoxComponent> DamageVolume;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Colossus Emitter|Combat", meta=(ClampMin="1.0"))
    float MaxHealth = 180.0f;

private:
    float CurrentHealth = 180.0f;
    bool bDisabled = false;
};
