#include "OWSupremeAnimInstance.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "KismetAnimationLibrary.h"

void UOWSupremeAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
    Super::NativeUpdateAnimation(DeltaSeconds);

    AOWSupremeInfantry* Enemy = Cast<AOWSupremeInfantry>(TryGetPawnOwner());
    if (!IsValid(Enemy))
    {
        CachedEnemy = nullptr;
        GroundSpeed = 0.0f;
        MovementDirection = 0.0f;
        VerticalSpeed = 0.0f;
        bIsMoving = false;
        bIsFalling = false;
        bIsAttackTelegraphing = false;
        bIsExecutionPending = false;
        HealthFraction = 0.0f;
        return;
    }

    CachedEnemy = Enemy;
    const FVector Velocity = Enemy->GetVelocity();
    const FVector HorizontalVelocity(Velocity.X, Velocity.Y, 0.0f);
    GroundSpeed = HorizontalVelocity.Size();
    MovementDirection = UKismetAnimationLibrary::CalculateDirection(
        HorizontalVelocity, Enemy->GetActorRotation());
    VerticalSpeed = Velocity.Z;
    bIsMoving = GroundSpeed > 5.0f;
    bIsAttackTelegraphing = Enemy->IsAttackTelegraphActive();
    bIsExecutionPending = Enemy->IsExecutionPending();
    HealthFraction = Enemy->GetHealthFraction();
    CombatRole = Enemy->GetCombatRole();

    if (const UCharacterMovementComponent* Movement = Enemy->GetCharacterMovement())
        bIsFalling = Movement->IsFalling();
    else
        bIsFalling = false;
}
