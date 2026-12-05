#include "OWPlayerCharacter.h"
#include "OWSupremeInfantry.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AOWPlayerCharacter::AOWPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    UCharacterMovementComponent* Movement = GetCharacterMovement();
    Movement->bOrientRotationToMovement = true;
    Movement->RotationRate = FRotator(0.0f, 620.0f, 0.0f);
    Movement->MaxWalkSpeed = 500.0f;
    Movement->BrakingDecelerationWalking = 1800.0f;
    Movement->AirControl = 0.25f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.0f;
    CameraBoom->SocketOffset = FVector(0.0f, 65.0f, 70.0f);
    CameraBoom->bUsePawnControlRotation = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void AOWPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
    CurrentHealth = MaxHealth;
    CurrentAmmo = MagazineSize;
}

void AOWPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);

    PlayerInputComponent->BindAxis("MoveForward", this, &AOWPlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &AOWPlayerCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &AOWPlayerCharacter::Turn);
    PlayerInputComponent->BindAxis("LookUp", this, &AOWPlayerCharacter::LookUp);

    PlayerInputComponent->BindAction("Fire", IE_Pressed, this, &AOWPlayerCharacter::Fire);
    PlayerInputComponent->BindAction("Reload", IE_Pressed, this, &AOWPlayerCharacter::Reload);
    PlayerInputComponent->BindAction("SwitchWeapon", IE_Pressed, this, &AOWPlayerCharacter::SwitchWeapon);
    PlayerInputComponent->BindAction("Melee", IE_Pressed, this, &AOWPlayerCharacter::Melee);
    PlayerInputComponent->BindAction("NukeThermalExecution", IE_Pressed, this, &AOWPlayerCharacter::TryNukeThermalBladeExecution);
    PlayerInputComponent->BindAction("Dodge", IE_Pressed, this, &AOWPlayerCharacter::Dodge);
    PlayerInputComponent->BindAction("Block", IE_Pressed, this, &AOWPlayerCharacter::StartBlock);
    PlayerInputComponent->BindAction("Block", IE_Released, this, &AOWPlayerCharacter::StopBlock);
    PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &AOWPlayerCharacter::StartSprint);
    PlayerInputComponent->BindAction("Sprint", IE_Released, this, &AOWPlayerCharacter::StopSprint);
}

void AOWPlayerCharacter::MoveForward(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}

void AOWPlayerCharacter::MoveRight(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}

void AOWPlayerCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void AOWPlayerCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }

void AOWPlayerCharacter::Fire()
{
    if (!Controller || !GetWorld()) return;

    // Unlimited-ammo campaign rule: weapons never consume ammunition and
    // never block firing because a magazine or reserve pool is empty.
    CurrentAmmo = MagazineSize;
    FVector ViewLocation;
    FRotator ViewRotation;
    Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);

    ActiveNukeThermalWeapon = bUsingSecondaryWeapon
        ? EOWNukeThermalWeapon::NukeThermalLaser
        : EOWNukeThermalWeapon::NukeThermalAssaultRifle;
    const float Range = bUsingSecondaryWeapon ? SecondaryWeaponRange : WeaponRange;
    const FVector End = ViewLocation + ViewRotation.Vector() * Range;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(OWWeaponTrace), true, this);
    Params.AddIgnoredActor(this);

    const bool bHit = GetWorld()->LineTraceSingleByChannel(
        Hit, ViewLocation, End, ECC_Visibility, Params);
    if (bHit && IsValid(Hit.GetActor()))
    {
        const float Damage = bUsingSecondaryWeapon ? SecondaryWeaponDamage : WeaponDamage;
        UGameplayStatics::ApplyPointDamage(Hit.GetActor(), Damage, ViewRotation.Vector(),
            Hit, Controller, this, UDamageType::StaticClass());
    }

    OnNukeThermalWeaponFired(ActiveNukeThermalWeapon, ViewLocation, End,
        bHit, bHit ? Hit.ImpactPoint : End);
}

void AOWPlayerCharacter::Reload()
{
    // Reload input is retained for compatibility with existing input mappings,
    // but unlimited-ammo weapons do not require magazine cycling or refills.
    CurrentAmmo = MagazineSize;
    bIsReloading = false;
    GetWorldTimerManager().ClearTimer(ReloadTimerHandle);
}

void AOWPlayerCharacter::CompleteReload()
{
    // Kept as a compatibility hook for existing Blueprint/input references.
    CurrentAmmo = MagazineSize;
    bIsReloading = false;
}

void AOWPlayerCharacter::SwitchWeapon()
{
    if (bIsReloading) return;
    bUsingSecondaryWeapon = !bUsingSecondaryWeapon;
    ActiveNukeThermalWeapon = bUsingSecondaryWeapon
        ? EOWNukeThermalWeapon::NukeThermalLaser
        : EOWNukeThermalWeapon::NukeThermalAssaultRifle;
}

void AOWPlayerCharacter::Melee()
{
    if (!GetWorld()) return;

    const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    const FVector End = Start + GetActorForwardVector() * MeleeRange;
    TArray<FHitResult> Hits;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(OWMeleeSweep), false, this);
    Params.AddIgnoredActor(this);

    const bool bHit = GetWorld()->SweepMultiByChannel(Hits, Start, End, FQuat::Identity,
        ECC_Pawn, FCollisionShape::MakeSphere(65.0f), Params);

    if (bHit)
    {
        TSet<AActor*> DamagedActors;
        for (const FHitResult& Hit : Hits)
        {
            AActor* Target = Hit.GetActor();
            if (IsValid(Target) && !DamagedActors.Contains(Target))
            {
                DamagedActors.Add(Target);
                UGameplayStatics::ApplyDamage(Target, MeleeDamage, GetController(), this,
                    UDamageType::StaticClass());
            }
        }
    }
}

void AOWPlayerCharacter::TryNukeThermalBladeExecution()
{
    if (bNukeThermalExecutionPending || !GetWorld()) return;
    const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    const FVector Forward = GetActorForwardVector();
    const FVector End = Start + Forward * NukeThermalExecutionRange;
    TArray<FHitResult> Hits;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(OWNukeThermalExecution), false, this);
    Params.AddIgnoredActor(this);
    if (!GetWorld()->SweepMultiByChannel(Hits, Start, End, FQuat::Identity,
        ECC_Pawn, FCollisionShape::MakeSphere(72.0f), Params)) return;

    AOWSupremeInfantry* BestTarget = nullptr;
    float BestDistance = TNumericLimits<float>::Max();
    for (const FHitResult& Hit : Hits)
    {
        AOWSupremeInfantry* Enemy = Cast<AOWSupremeInfantry>(Hit.GetActor());
        if (!IsValid(Enemy) || Enemy->IsExecutionPending() ||
            Enemy->GetHealthFraction() > NukeThermalExecutionHealthThreshold) continue;
        const FVector ToTarget = (Enemy->GetActorLocation() - GetActorLocation()).GetSafeNormal();
        if (FVector::DotProduct(Forward, ToTarget) < 0.45f) continue;
        const float Distance = FVector::DistSquared(GetActorLocation(), Enemy->GetActorLocation());
        if (Distance < BestDistance) { BestDistance = Distance; BestTarget = Enemy; }
    }
    if (IsValid(BestTarget))
    {
        bNukeThermalExecutionPending = true;
        PendingNukeThermalExecutionTarget = BestTarget;
        OnNukeThermalBladeExecutionStarted(BestTarget);
    }
}

void AOWPlayerCharacter::CompleteNukeThermalBladeExecution()
{
    if (!bNukeThermalExecutionPending) return;
    bNukeThermalExecutionPending = false;
    if (IsValid(PendingNukeThermalExecutionTarget))
        PendingNukeThermalExecutionTarget->ExecuteNukeThermalBlade();
    PendingNukeThermalExecutionTarget = nullptr;
}

void AOWPlayerCharacter::CancelNukeThermalBladeExecution()
{
    bNukeThermalExecutionPending = false;
    PendingNukeThermalExecutionTarget = nullptr;
}

void AOWPlayerCharacter::Dodge()
{
    if (!bCanDodge || !GetCharacterMovement()) return;

    FVector Direction = GetLastMovementInputVector().GetSafeNormal();
    if (Direction.IsNearlyZero()) Direction = GetActorForwardVector();

    bCanDodge = false;
    LaunchCharacter(Direction * DodgeStrength + FVector(0.0f, 0.0f, 120.0f), true, true);
    GetWorldTimerManager().SetTimer(DodgeTimerHandle, this,
        &AOWPlayerCharacter::ResetDodge, DodgeCooldown, false);
}

void AOWPlayerCharacter::ResetDodge() { bCanDodge = true; }

void AOWPlayerCharacter::StartBlock() { bIsBlocking = true; }
void AOWPlayerCharacter::StopBlock() { bIsBlocking = false; }

void AOWPlayerCharacter::StartSprint()
{
    bIsSprinting = true;
    GetCharacterMovement()->MaxWalkSpeed = 760.0f;
}

void AOWPlayerCharacter::StopSprint()
{
    bIsSprinting = false;
    GetCharacterMovement()->MaxWalkSpeed = 500.0f;
}

float AOWPlayerCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    const float AdjustedDamage = bIsBlocking
        ? DamageAmount * BlockDamageMultiplier
        : DamageAmount;

    const float AppliedDamage = Super::TakeDamage(AdjustedDamage, DamageEvent,
        EventInstigator, DamageCauser);

    CurrentHealth = FMath::Clamp(CurrentHealth - AppliedDamage, 0.0f, MaxHealth);
    if (CurrentHealth <= 0.0f)
    {
        DisableInput(nullptr);
        GetCharacterMovement()->DisableMovement();
    }
    return AppliedDamage;
}