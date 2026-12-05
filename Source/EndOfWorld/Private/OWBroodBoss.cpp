#include "OWBroodBoss.h"

#include "GameFramework/CharacterMovementComponent.h"

AOWBroodBoss::AOWBroodBoss()
{
    PrimaryActorTick.bCanEverTick = false;
    GetCharacterMovement()->MaxWalkSpeed = 420.0f;
}

void AOWBroodBoss::BeginPlay()
{
    Super::BeginPlay();
    CurrentHealth = MaxHealth;
}

float AOWBroodBoss::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    if (bIsDefeated || DamageAmount <= 0.0f)
    {
        return 0.0f;
    }

    const float AppliedDamage = FMath::Min(DamageAmount, CurrentHealth);
    CurrentHealth = FMath::Max(0.0f, CurrentHealth - AppliedDamage);

    if (CurrentHealth <= 0.0f)
    {
        bIsDefeated = true;
        GetCharacterMovement()->DisableMovement();
        SetActorEnableCollision(false);
        OnBroodDefeated.Broadcast(this);
    }

    return AppliedDamage;
}