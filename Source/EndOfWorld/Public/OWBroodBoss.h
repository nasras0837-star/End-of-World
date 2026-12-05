#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OWBroodBoss.generated.h"

class AOWBroodBoss;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOWBroodDefeatedSignature, AOWBroodBoss*, DefeatedBoss);

UCLASS()
class ENDOFWORLD_API AOWBroodBoss : public ACharacter
{
    GENERATED_BODY()

public:
    AOWBroodBoss();

    UPROPERTY(BlueprintAssignable, Category="Brood|Events")
    FOWBroodDefeatedSignature OnBroodDefeated;

    UFUNCTION(BlueprintPure, Category="Brood|Combat")
    float GetCurrentHealth() const { return CurrentHealth; }

    UFUNCTION(BlueprintPure, Category="Brood|Combat")
    bool IsDefeated() const { return bIsDefeated; }

protected:
    virtual void BeginPlay() override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Brood|Combat", meta=(ClampMin="1.0"))
    float MaxHealth = 1800.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Brood|Combat")
    float CurrentHealth = 1800.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Brood|Combat")
    bool bIsDefeated = false;
};