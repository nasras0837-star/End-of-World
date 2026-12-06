#include "OWPlayerAnimInstance.h"

#include "OWPlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "KismetAnimationLibrary.h"

void UOWPlayerAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
    Super::NativeUpdateAnimation(DeltaSeconds);

    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(TryGetPawnOwner());
    if (!IsValid(Player))
    {
        CachedPlayer = nullptr;
        GroundSpeed = 0.0f;
        MovementDirection = 0.0f;
        VerticalSpeed = 0.0f;
        bShouldMove = false;
        bIsAccelerating = false;
        bIsFalling = false;
        bIsCrouched = false;
        bIsSprinting = false;
        bIsInCover = false;
        bIsPeekingFromCover = false;
        bIsInHighCover = false;
        bIsBlocking = false;
        bIsAiming = false;
        bIsDowned = false;
        bIsKilled = false;
        LocomotionState = EOWLocomotionState::Idle;
        return;
    }

    CachedPlayer = Player;
    const FVector Velocity = Player->GetVelocity();
    const FVector HorizontalVelocity(Velocity.X, Velocity.Y, 0.0f);
    GroundSpeed = HorizontalVelocity.Size();
    MovementDirection = UKismetAnimationLibrary::CalculateDirection(
        HorizontalVelocity, Player->GetActorRotation());
    VerticalSpeed = Velocity.Z;
    bShouldMove = GroundSpeed > 5.0f;
    bIsDowned = Player->IsDowned();
    bIsKilled = Player->IsKilled();
    bIsSprinting = Player->IsSprinting();
    bIsInCover = Player->IsInCover();
    bIsPeekingFromCover = Player->IsPeekingFromCover();
    bIsInHighCover = Player->IsInHighCover();
    bIsBlocking = Player->IsBlocking();
    bIsAiming = Player->IsAiming();

    if (const UCharacterMovementComponent* Movement = Player->GetCharacterMovement())
    {
        bIsFalling = Movement->IsFalling();
        bIsCrouched = Player->bIsCrouched;
        bIsAccelerating = Movement->GetCurrentAcceleration().SizeSquared() > 1.0f;
    }
    else
    {
        bIsFalling = false;
        bIsCrouched = false;
        bIsAccelerating = false;
    }

    if (bIsKilled)
        LocomotionState = EOWLocomotionState::Dead;
    else if (bIsDowned)
        LocomotionState = EOWLocomotionState::Downed;
    else if (bIsFalling)
        LocomotionState = EOWLocomotionState::Airborne;
    else if (bIsSprinting && bShouldMove)
        LocomotionState = EOWLocomotionState::Sprinting;
    else if (bShouldMove)
        LocomotionState = EOWLocomotionState::Moving;
    else
        LocomotionState = EOWLocomotionState::Idle;

    ActiveWeaponType = Player->GetActiveWeaponType();
}
