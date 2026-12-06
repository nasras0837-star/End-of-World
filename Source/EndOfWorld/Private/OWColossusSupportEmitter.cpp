#include "OWColossusSupportEmitter.h"

#include "Components/BoxComponent.h"

AOWColossusSupportEmitter::AOWColossusSupportEmitter()
{
    PrimaryActorTick.bCanEverTick = false;
    DamageVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("DamageVolume"));
    SetRootComponent(DamageVolume);
    DamageVolume->SetBoxExtent(FVector(95.0f, 95.0f, 150.0f));
    DamageVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    DamageVolume->SetCollisionObjectType(ECC_WorldDynamic);
    DamageVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    DamageVolume->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

void AOWColossusSupportEmitter::BeginPlay()
{
    Super::BeginPlay();
    CurrentHealth = FMath::Max(1.0f, MaxHealth);
}

float AOWColossusSupportEmitter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    if (bDisabled || DamageAmount <= 0.0f)
    {
        return 0.0f;
    }

    const float AppliedDamage = FMath::Min(DamageAmount, CurrentHealth);
    CurrentHealth = FMath::Max(0.0f, CurrentHealth - AppliedDamage);
    OnEmitterDamaged(AppliedDamage);

    if (CurrentHealth <= 0.0f)
    {
        bDisabled = true;
        DamageVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        OnEmitterShutDown();
        OnEmitterDisabled.Broadcast(this);
    }
    return AppliedDamage;
}
