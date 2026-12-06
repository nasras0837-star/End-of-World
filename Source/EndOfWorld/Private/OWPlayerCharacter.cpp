#include "OWPlayerCharacter.h"
#include "OWUpgradeMenuWidget.h"
#include "OWLevelUpNotificationWidget.h"
#include "OWCampaignSaveSubsystem.h"
#include "OWChapterOneCivilian.h"
#include "Engine/GameInstance.h"
#include "OWSupremeInfantry.h"
#include "OWCoverPoint.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AOWPlayerCharacter::AOWPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    UpgradeComponent = CreateDefaultSubobject<UOWPlayerUpgradeComponent>(TEXT("PlayerUpgradeComponent"));
    UpgradeMenuWidgetClass = UOWUpgradeMenuWidget::StaticClass();
    LevelUpNotificationWidgetClass = UOWLevelUpNotificationWidget::StaticClass();

    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    UCharacterMovementComponent* Movement = GetCharacterMovement();
    Movement->bOrientRotationToMovement = true;
    Movement->RotationRate = FRotator(0.0f, 720.0f, 0.0f);
    Movement->MaxWalkSpeed = 500.0f;
    Movement->MaxAcceleration = 2200.0f;
    Movement->BrakingDecelerationWalking = 2200.0f;
    Movement->GroundFriction = 8.0f;
    Movement->BrakingFrictionFactor = 2.0f;
    Movement->AirControl = 0.35f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = DefaultCameraArmLength;
    CameraBoom->SocketOffset = FVector(0.0f, 65.0f, 70.0f);
    CameraBoom->bUsePawnControlRotation = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
    FollowCamera->SetFieldOfView(DefaultCameraFOV);
}

void AOWPlayerCharacter::SetNearbyRescueCivilian(AOWChapterOneCivilian* Civilian)
{
    if (IsValid(Civilian) && !Civilian->IsRescued())
        NearbyRescueCivilian = Civilian;
}

void AOWPlayerCharacter::ClearNearbyRescueCivilian(AOWChapterOneCivilian* Civilian)
{
    if (NearbyRescueCivilian == Civilian)
        NearbyRescueCivilian = nullptr;
}

void AOWPlayerCharacter::InteractWithNearbyCivilian()
{
    if (bIsDowned || bIsKilled || !IsValid(NearbyRescueCivilian))
        return;
    NearbyRescueCivilian->TryRescue();
}

void AOWPlayerCharacter::RestoreCampaignState(float SavedHealth,
    const TArray<EOWWeaponType>& SavedWeapons, EOWWeaponType SavedActiveWeapon,
    int32 SavedLevel, int32 SavedXP, int32 SavedSkillPoints, EOWPlayerClass SavedClass,
    const TArray<EOWPlayerSkill>& SavedSkills, const TArray<EOWPlayerSkill>& SavedEquippedSkills)
{
    CurrentHealth = FMath::Clamp(SavedHealth, 1.0f, MaxHealth);
    UnlockedWeapons = SavedWeapons;
    if (!UnlockedWeapons.Contains(EOWWeaponType::NukeThermalAssaultRifle))
        UnlockedWeapons.Insert(EOWWeaponType::NukeThermalAssaultRifle, 0);
    if (!UnlockedWeapons.Contains(EOWWeaponType::NukeThermalLaser))
        UnlockedWeapons.Add(EOWWeaponType::NukeThermalLaser);

    ActiveWeapon = UnlockedWeapons.Contains(SavedActiveWeapon)
        ? SavedActiveWeapon : EOWWeaponType::NukeThermalAssaultRifle;
    bUsingSecondaryWeapon = ActiveWeapon == EOWWeaponType::NukeThermalLaser;
    if (ActiveWeapon == EOWWeaponType::NukeThermalAssaultRifle ||
        ActiveWeapon == EOWWeaponType::NukeThermalLaser)
    {
        ActiveNukeThermalWeapon = bUsingSecondaryWeapon
            ? EOWNukeThermalWeapon::NukeThermalLaser
            : EOWNukeThermalWeapon::NukeThermalAssaultRifle;
    }
    CurrentAmmo = MagazineSize;
    bIsReloading = false;
    bNukeThermalExecutionPending = false;
    PendingNukeThermalExecutionTarget = nullptr;
    if (UpgradeComponent)
        UpgradeComponent->RestoreProgress(SavedLevel, SavedXP, SavedSkillPoints,
            SavedClass, SavedSkills, SavedEquippedSkills);
}

void AOWPlayerCharacter::ActivateUpgradeSlot1() { if (UpgradeComponent) UpgradeComponent->ActivateEquippedSkill(0); }
void AOWPlayerCharacter::ActivateUpgradeSlot2() { if (UpgradeComponent) UpgradeComponent->ActivateEquippedSkill(1); }
void AOWPlayerCharacter::ActivateUpgradeSlot3() { if (UpgradeComponent) UpgradeComponent->ActivateEquippedSkill(2); }
void AOWPlayerCharacter::ActivateUpgradeSlot4() { if (UpgradeComponent) UpgradeComponent->ActivateEquippedSkill(3); }

int32 AOWPlayerCharacter::AwardCampaignXP(int32 Amount, FName Reason)
{
    if (!UpgradeComponent) return 0;
    const int32 LevelsGained = UpgradeComponent->AwardExperience(Amount, Reason);
    const bool bUpgradeMenuAlreadyPresentsLevelUp = IsValid(ActiveUpgradeMenu) && ActiveUpgradeMenu->IsInViewport();
    if (LevelsGained > 0 && !bUpgradeMenuAlreadyPresentsLevelUp)
    {
        APlayerController* PC = Cast<APlayerController>(GetController());
        if (PC && LevelUpNotificationWidgetClass)
        {
            if (!IsValid(ActiveLevelUpNotification))
                ActiveLevelUpNotification = CreateWidget<UOWLevelUpNotificationWidget>(PC, LevelUpNotificationWidgetClass);
            if (IsValid(ActiveLevelUpNotification))
            {
                ActiveLevelUpNotification->InitializeForLevel(UpgradeComponent->GetPlayerLevel());
                if (!ActiveLevelUpNotification->IsInViewport())
                    ActiveLevelUpNotification->AddToViewport(90);
            }
        }
    }
    if (IsValid(ActiveUpgradeMenu) && ActiveUpgradeMenu->IsInViewport())
        ActiveUpgradeMenu->RefreshMenu();
    return LevelsGained;
}

void AOWPlayerCharacter::RefreshUpgradeMenu()
{
    if (IsValid(ActiveUpgradeMenu) && ActiveUpgradeMenu->IsInViewport())
        ActiveUpgradeMenu->RefreshMenu();
}

void AOWPlayerCharacter::ToggleUpgradeMenu()
{
    if (bIsDowned || bIsKilled) return;
    if (IsValid(ActiveUpgradeMenu) && ActiveUpgradeMenu->IsInViewport())
    {
        ActiveUpgradeMenu->CloseMenu();
        ActiveUpgradeMenu = nullptr;
        return;
    }
    OpenUpgradeMenu();
}

void AOWPlayerCharacter::OpenUpgradeMenu()
{
    APlayerController* PC = Cast<APlayerController>(GetController());
    if (!PC || !UpgradeComponent || !UpgradeMenuWidgetClass) return;

    ActiveUpgradeMenu = CreateWidget<UOWUpgradeMenuWidget>(PC, UpgradeMenuWidgetClass);
    if (!IsValid(ActiveUpgradeMenu)) return;

    ActiveUpgradeMenu->InitializeForPlayer(UpgradeComponent);
    ActiveUpgradeMenu->AddToViewport(50);
    PC->bShowMouseCursor = true;

    FInputModeGameAndUI InputMode;
    InputMode.SetWidgetToFocus(ActiveUpgradeMenu->TakeWidget());
    InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    PC->SetInputMode(InputMode);
    ActiveUpgradeMenu->FocusFirstAvailableControl(PC);
}

void AOWPlayerCharacter::HealFromUpgrade(float Amount)
{
    if (Amount <= 0.0f || bIsDowned || bIsKilled) return;
    CurrentHealth = FMath::Clamp(CurrentHealth + Amount, 0.0f, MaxHealth);
}

void AOWPlayerCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (CameraBoom)
    {
        const float TargetArm = bIsAiming ? AimCameraArmLength : DefaultCameraArmLength;
        CameraBoom->TargetArmLength = FMath::FInterpTo(
            CameraBoom->TargetArmLength, TargetArm, DeltaSeconds, CameraTransitionSpeed);
    }
    if (FollowCamera)
    {
        const float TargetFOV = bIsAiming ? AimCameraFOV : DefaultCameraFOV;
        FollowCamera->SetFieldOfView(FMath::FInterpTo(
            FollowCamera->FieldOfView, TargetFOV, DeltaSeconds, CameraTransitionSpeed));
    }
}

void AOWPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
    CurrentHealth = MaxHealth;
    CurrentAmmo = MagazineSize;
    UnlockedWeapons = { EOWWeaponType::NukeThermalAssaultRifle, EOWWeaponType::NukeThermalLaser };
    ActiveWeapon = EOWWeaponType::NukeThermalAssaultRifle;
    if (UGameInstance* GI = GetGameInstance())
        if (UOWCampaignSaveSubsystem* SaveSubsystem = GI->GetSubsystem<UOWCampaignSaveSubsystem>()) SaveSubsystem->StartAutoSave(this);
}

void AOWPlayerCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (IsValid(ActiveUpgradeMenu)) ActiveUpgradeMenu->RemoveFromParent();
    ExitCover();
    if (UGameInstance* GI = GetGameInstance())
        if (UOWCampaignSaveSubsystem* SaveSubsystem = GI->GetSubsystem<UOWCampaignSaveSubsystem>()) SaveSubsystem->StopAutoSave(this);
    Super::EndPlay(EndPlayReason);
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
    PlayerInputComponent->BindAction("Fire", IE_Released, this, &AOWPlayerCharacter::StopFire);
    PlayerInputComponent->BindAction("ThrowGrenade", IE_Pressed, this, &AOWPlayerCharacter::ThrowGrenade);
    PlayerInputComponent->BindAction("FireMissile", IE_Pressed, this, &AOWPlayerCharacter::FireMissile);
    PlayerInputComponent->BindAction("Reload", IE_Pressed, this, &AOWPlayerCharacter::Reload);
    PlayerInputComponent->BindAction("SwitchWeapon", IE_Pressed, this, &AOWPlayerCharacter::SwitchWeapon);
    PlayerInputComponent->BindAction("Melee", IE_Pressed, this, &AOWPlayerCharacter::Melee);
    PlayerInputComponent->BindAction("NukeThermalExecution", IE_Pressed, this, &AOWPlayerCharacter::TryNukeThermalBladeExecution);
    PlayerInputComponent->BindAction("Interact", IE_Pressed, this, &AOWPlayerCharacter::InteractWithNearbyCivilian);
    PlayerInputComponent->BindAction("Dodge", IE_Pressed, this, &AOWPlayerCharacter::Dodge);
    PlayerInputComponent->BindAction("Block", IE_Pressed, this, &AOWPlayerCharacter::StartBlock);
    PlayerInputComponent->BindAction("Block", IE_Released, this, &AOWPlayerCharacter::StopBlock);
    PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &AOWPlayerCharacter::StartSprint);
    PlayerInputComponent->BindAction("Sprint", IE_Released, this, &AOWPlayerCharacter::StopSprint);
    PlayerInputComponent->BindAction("Cover", IE_Pressed, this, &AOWPlayerCharacter::ToggleCover);
    PlayerInputComponent->BindAction("CoverPeek", IE_Pressed, this, &AOWPlayerCharacter::StartCoverPeek);
    PlayerInputComponent->BindAction("CoverPeek", IE_Released, this, &AOWPlayerCharacter::StopCoverPeek);
    PlayerInputComponent->BindAction("Aim", IE_Pressed, this, &AOWPlayerCharacter::StartAim);
    PlayerInputComponent->BindAction("Aim", IE_Released, this, &AOWPlayerCharacter::StopAim);
    PlayerInputComponent->BindAction("SkillAbility1", IE_Pressed, this, &AOWPlayerCharacter::ActivateUpgradeSlot1);
    PlayerInputComponent->BindAction("SkillAbility2", IE_Pressed, this, &AOWPlayerCharacter::ActivateUpgradeSlot2);
    PlayerInputComponent->BindAction("SkillAbility3", IE_Pressed, this, &AOWPlayerCharacter::ActivateUpgradeSlot3);
    PlayerInputComponent->BindAction("SkillAbility4", IE_Pressed, this, &AOWPlayerCharacter::ActivateUpgradeSlot4);
    PlayerInputComponent->BindAction("OpenUpgradeMenu", IE_Pressed, this, &AOWPlayerCharacter::ToggleUpgradeMenu);
}

void AOWPlayerCharacter::MoveForward(float Value)
{
    if (bIsInCover) return;
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}

void AOWPlayerCharacter::MoveRight(float Value)
{
    if (bIsInCover)
    {
        MoveAlongCover(Value);
        return;
    }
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
    if (!Controller || !GetWorld() || bIsDowned || bIsKilled || bIsBlocking) return;
    OnPlayerFireAnimationRequested(ActiveWeapon);
    CurrentAmmo = MagazineSize; // Unlimited-ammo campaign rule.
    if (ActiveWeapon == EOWWeaponType::MissileLauncher) { FireMissile(); return; }
    if (ActiveWeapon == EOWWeaponType::AutomaticMachineGun)
    {
        if (!bAutomaticFireActive)
        {
            bAutomaticFireActive = true;
            FireCurrentWeapon();
            GetWorldTimerManager().SetTimer(AutomaticFireTimerHandle, this,
                &AOWPlayerCharacter::FireCurrentWeapon, 0.09f, true);
        }
        return;
    }
    FireCurrentWeapon();
}

void AOWPlayerCharacter::StopFire()
{
    bAutomaticFireActive = false;
    GetWorldTimerManager().ClearTimer(AutomaticFireTimerHandle);
}

void AOWPlayerCharacter::FireCurrentWeapon()
{
    if (!Controller || !GetWorld()) return;
    FVector Origin;
    FRotator ViewRotation;
    Controller->GetPlayerViewPoint(Origin, ViewRotation);
    const FVector Direction = ViewRotation.Vector();
    const float Range = ActiveWeapon == EOWWeaponType::SniperRifle ? 20000.0f :
        (ActiveWeapon == EOWWeaponType::Shotgun ? 5500.0f : 12000.0f);
    const int32 TraceCount = ActiveWeapon == EOWWeaponType::Shotgun ? FMath::Max(1, ShotgunPelletCount) : 1;
    bool bAnyHit = false;
    FVector FirstImpactPoint = Origin + Direction * Range;
    for (int32 i = 0; i < TraceCount; ++i)
    {
        FVector ShotDirection = Direction;
        if (TraceCount > 1)
            ShotDirection = FMath::VRandCone(Direction, FMath::DegreesToRadians(ShotgunPelletSpreadDegrees));
        const FVector End = Origin + ShotDirection * Range;
        FHitResult Hit;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(OWArsenalTrace), true, this);
        Params.AddIgnoredActor(this);
        const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Origin, End, ECC_Visibility, Params);
        if (bHit && IsValid(Hit.GetActor()))
        {
            if (!bAnyHit) FirstImpactPoint = Hit.ImpactPoint;
            bAnyHit = true;
            float Damage = WeaponDamage;
            switch (ActiveWeapon)
            {
            case EOWWeaponType::NukeThermalLaser: Damage = SecondaryWeaponDamage; break;
            case EOWWeaponType::Shotgun: Damage = ShotgunDamagePerPellet; break;
            case EOWWeaponType::SniperRifle: Damage = SniperDamage; break;
            case EOWWeaponType::AutomaticMachineGun: Damage = MachineGunDamage; break;
            default: break;
            }
            Damage *= UpgradeComponent ? UpgradeComponent->GetWeaponDamageMultiplier() : 1.0f;
            UGameplayStatics::ApplyPointDamage(Hit.GetActor(), Damage, ShotDirection,
                Hit, Controller, this, UDamageType::StaticClass());
        }
    }
    OnWeaponFired(ActiveWeapon, Origin, Direction);
    if (ActiveWeapon == EOWWeaponType::NukeThermalAssaultRifle ||
        ActiveWeapon == EOWWeaponType::NukeThermalLaser)
    {
        ActiveNukeThermalWeapon = ActiveWeapon == EOWWeaponType::NukeThermalLaser
            ? EOWNukeThermalWeapon::NukeThermalLaser : EOWNukeThermalWeapon::NukeThermalAssaultRifle;
        OnNukeThermalWeaponFired(ActiveNukeThermalWeapon, Origin,
            Origin + Direction * Range, bAnyHit, FirstImpactPoint);
    }
}

void AOWPlayerCharacter::ThrowGrenade()
{
    if (!Controller || !bCanThrowGrenade) return;
    FVector Origin;
    FRotator Rotation;
    Controller->GetPlayerViewPoint(Origin, Rotation);
    bCanThrowGrenade = false;
    OnGrenadeThrowRequested(Origin, Rotation.Vector(), GrenadeDamage);
    GetWorldTimerManager().SetTimer(GrenadeCooldownTimerHandle, this,
        &AOWPlayerCharacter::ResetGrenadeCooldown, FMath::Max(0.1f, GrenadeCooldown), false);
}

void AOWPlayerCharacter::FireMissile()
{
    if (!Controller || !bCanFireMissile || ActiveWeapon != EOWWeaponType::MissileLauncher) return;
    FVector Origin;
    FRotator Rotation;
    Controller->GetPlayerViewPoint(Origin, Rotation);
    bCanFireMissile = false;
    OnExplosiveWeaponRequested(EOWWeaponType::MissileLauncher, Origin,
        Rotation.Vector(), MissileDamage);
    GetWorldTimerManager().SetTimer(MissileCooldownTimerHandle, this,
        &AOWPlayerCharacter::ResetMissileCooldown, FMath::Max(0.1f, MissileCooldown), false);
}

void AOWPlayerCharacter::ResetGrenadeCooldown()
{
    bCanThrowGrenade = true;
}

void AOWPlayerCharacter::ResetMissileCooldown()
{
    bCanFireMissile = true;
}

void AOWPlayerCharacter::Reload()
{
    if (bIsDowned || bIsKilled) return;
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
    if (bIsDowned || bIsKilled) return;
    if (bIsReloading || UnlockedWeapons.Num() == 0) return;
    StopFire();
    const EOWWeaponType PreviousWeapon = ActiveWeapon;
    int32 Index = UnlockedWeapons.IndexOfByKey(ActiveWeapon);
    Index = (Index + 1) % UnlockedWeapons.Num();
    ActiveWeapon = UnlockedWeapons[Index];
    OnPlayerWeaponSwitchAnimationRequested(PreviousWeapon, ActiveWeapon);
    bUsingSecondaryWeapon = ActiveWeapon == EOWWeaponType::NukeThermalLaser;
    if (ActiveWeapon == EOWWeaponType::NukeThermalAssaultRifle ||
        ActiveWeapon == EOWWeaponType::NukeThermalLaser)
    {
        ActiveNukeThermalWeapon = bUsingSecondaryWeapon
            ? EOWNukeThermalWeapon::NukeThermalLaser
            : EOWNukeThermalWeapon::NukeThermalAssaultRifle;
    }
}

void AOWPlayerCharacter::UnlockWeapon(EOWWeaponType Weapon)
{
    if (!UnlockedWeapons.Contains(Weapon)) UnlockedWeapons.Add(Weapon);
}

void AOWPlayerCharacter::Melee()
{
    if (bIsDowned || bIsKilled) return;
    if (!GetWorld()) return;
    StopAim();
    OnPlayerMeleeAnimationRequested();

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
                UGameplayStatics::ApplyDamage(Target, MeleeDamage * (UpgradeComponent ? UpgradeComponent->GetMeleeDamageMultiplier() : 1.0f), GetController(), this,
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
        const float ExecutionThreshold = NukeThermalExecutionHealthThreshold +
            (UpgradeComponent ? UpgradeComponent->GetExecutionThresholdBonus() : 0.0f);
        if (!IsValid(Enemy) || Enemy->IsExecutionPending() ||
            Enemy->GetHealthFraction() > ExecutionThreshold) continue;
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

bool AOWPlayerCharacter::IsInHighCover() const
{
    return IsValid(CurrentCoverPoint) && CurrentCoverPoint->bHighCover;
}

void AOWPlayerCharacter::ToggleCover()
{
    if (bIsDowned || bIsKilled) return;
    if (bIsInCover) { ExitCover(); return; }
    if (!GetWorld()) return;

    TArray<AActor*> CoverActors;
    UGameplayStatics::GetAllActorsOfClass(this, AOWCoverPoint::StaticClass(), CoverActors);
    AOWCoverPoint* BestCover = nullptr;
    float BestDistance = FMath::Square(CoverSearchRadius);
    for (AActor* Actor : CoverActors)
    {
        AOWCoverPoint* Candidate = Cast<AOWCoverPoint>(Actor);
        if (!IsValid(Candidate)) continue;
        const float Distance = FVector::DistSquared(GetActorLocation(), Candidate->GetActorLocation());
        if (Distance < BestDistance)
        {
            const FVector ToPlayer = (GetActorLocation() - Candidate->GetActorLocation()).GetSafeNormal();
            if (FVector::DotProduct(Candidate->GetCoverFacingVector(), ToPlayer) < 0.15f)
                continue;
            BestDistance = Distance;
            BestCover = Candidate;
        }
    }

    if (!IsValid(BestCover) || !BestCover->TryClaimCover(this)) return;
    StopAim();
    const FVector TargetLocation = BestCover->GetActorLocation() + BestCover->PlayerOffset;
    if (!SetActorLocation(TargetLocation, true))
    {
        BestCover->ReleaseCover(this);
        return;
    }

    CurrentCoverPoint = BestCover;
    bIsInCover = true;
    bIsPeekingFromCover = false;
    StopFire();
    StopSprint();
    GetCharacterMovement()->bOrientRotationToMovement = false;
    SetActorRotation(BestCover->GetCoverFacingVector().Rotation());
    OnCoverStateChanged(true, BestCover->bHighCover);
}

void AOWPlayerCharacter::ExitCover()
{
    if (!bIsInCover) return;
    if (bIsPeekingFromCover)
    {
        bIsPeekingFromCover = false;
        OnCoverPeekChanged(false, IsValid(CurrentCoverPoint) && CurrentCoverPoint->bHighCover);
    }
    if (IsValid(CurrentCoverPoint)) CurrentCoverPoint->ReleaseCover(this);
    CurrentCoverPoint = nullptr;
    bIsInCover = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    OnCoverStateChanged(false, false);
}

void AOWPlayerCharacter::MoveAlongCover(float Value)
{
    if (!bIsInCover || !IsValid(CurrentCoverPoint) || !GetWorld() ||
        FMath::IsNearlyZero(Value)) return;
    const FVector Right = CurrentCoverPoint->GetCoverRightVector();
    const FVector Origin = CurrentCoverPoint->GetActorLocation() + CurrentCoverPoint->PlayerOffset;
    const float CurrentOffset = FVector::DotProduct(GetActorLocation() - Origin, Right);
    const float DesiredOffset = FMath::Clamp(
        CurrentOffset + Value * GetCharacterMovement()->MaxWalkSpeed * GetWorld()->GetDeltaSeconds(),
        -CurrentCoverPoint->CoverHalfWidth, CurrentCoverPoint->CoverHalfWidth);
    const float Delta = DesiredOffset - CurrentOffset;
    const float MaxStep = GetCharacterMovement()->MaxWalkSpeed * GetWorld()->GetDeltaSeconds();
    const float AllowedInput = MaxStep > KINDA_SMALL_NUMBER
        ? FMath::Clamp(Delta / MaxStep, -1.0f, 1.0f) : 0.0f;
    if (!FMath::IsNearlyZero(AllowedInput))
        AddMovementInput(Right, AllowedInput);
}

void AOWPlayerCharacter::StartCoverPeek()
{
    if (!bIsInCover || bIsPeekingFromCover || bIsDowned || bIsKilled ||
        !IsValid(CurrentCoverPoint))
    {
        return;
    }

    bIsPeekingFromCover = true;
    OnCoverPeekChanged(true, CurrentCoverPoint->bHighCover);
}

void AOWPlayerCharacter::StopCoverPeek()
{
    if (!bIsPeekingFromCover) return;

    const bool bWasHighCover = IsValid(CurrentCoverPoint) && CurrentCoverPoint->bHighCover;
    bIsPeekingFromCover = false;
    OnCoverPeekChanged(false, bWasHighCover);
}

void AOWPlayerCharacter::StartAim()
{
    if (bIsDowned || bIsKilled || bIsBlocking) return;
    if (!bIsAiming)
    {
        bIsAiming = true;
        OnPlayerAimChanged(true);
    }
}

void AOWPlayerCharacter::StopAim()
{
    if (bIsAiming)
    {
        bIsAiming = false;
        OnPlayerAimChanged(false);
    }
}

void AOWPlayerCharacter::Dodge()
{
    if (bIsDowned || bIsKilled || !bCanDodge || !GetCharacterMovement()) return;
    if (bIsInCover) ExitCover();

    FVector Direction = GetLastMovementInputVector().GetSafeNormal();
    if (Direction.IsNearlyZero()) Direction = GetActorForwardVector();

    StopFire();
    StopBlock();
    StopAim();
    bIsSprinting = false;
    if (GetCharacterMovement()) GetCharacterMovement()->MaxWalkSpeed = 500.0f;
    bCanDodge = false;
    OnPlayerDodgeAnimationRequested(Direction);
    LaunchCharacter(Direction * DodgeStrength + FVector(0.0f, 0.0f, 65.0f), true, true);
    GetWorldTimerManager().SetTimer(DodgeTimerHandle, this,
        &AOWPlayerCharacter::ResetDodge, DodgeCooldown, false);
}

void AOWPlayerCharacter::ResetDodge() { bCanDodge = true; }

void AOWPlayerCharacter::StartBlock()
{
    if (bIsDowned || bIsKilled) return;
    StopAim();
    bIsBlocking = true;
    OnPlayerBlockChanged(true);
}

void AOWPlayerCharacter::StopBlock()
{
    if (bIsBlocking) OnPlayerBlockChanged(false);
    bIsBlocking = false;
}

void AOWPlayerCharacter::StartSprint()
{
    if (bIsDowned || bIsKilled || bIsInCover || bIsBlocking || !GetCharacterMovement()) return;
    StopAim();
    bIsSprinting = true;
    GetCharacterMovement()->MaxWalkSpeed = 680.0f;
}

void AOWPlayerCharacter::StopSprint()
{
    bIsSprinting = false;
    GetCharacterMovement()->MaxWalkSpeed = 500.0f;
}

float AOWPlayerCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    if (bIsDowned || bIsKilled || DamageAmount <= 0.0f) return 0.0f;

    if (UpgradeComponent && UpgradeComponent->IsPhaseProtected()) return 0.0f;
    const float ClassReduction = UpgradeComponent ? UpgradeComponent->GetDamageReduction() : 0.0f;
    const float AdjustedDamage = (bIsBlocking ? DamageAmount * BlockDamageMultiplier : DamageAmount) * (1.0f - ClassReduction);
    const float AppliedDamage = Super::TakeDamage(AdjustedDamage, DamageEvent,
        EventInstigator, DamageCauser);
    CurrentHealth = FMath::Clamp(CurrentHealth - AppliedDamage, 0.0f, MaxHealth);
    if (AppliedDamage > 0.0f) OnPlayerDamaged(AppliedDamage);
    if (CurrentHealth <= 0.0f) EnterDownedState();
    return AppliedDamage;
}

void AOWPlayerCharacter::EnterDownedState()
{
    if (bIsDowned || bIsKilled) return;
    if (IsValid(ActiveUpgradeMenu)) { ActiveUpgradeMenu->CloseMenu(); ActiveUpgradeMenu = nullptr; }
    ++KnockdownCount;
    ExitCover();
    StopFire();
    StopBlock();
    StopSprint();
    StopAim();
    bIsDowned = true;
    CurrentHealth = 0.0f;
    ActiveReviver = nullptr;
    GetCharacterMovement()->StopMovementImmediately();
    GetCharacterMovement()->DisableMovement();
    OnMikeKnockedDown(KnockdownCount);
    if (KnockdownCount >= 3) { HandleFinalDeath(); return; }
    OnSquadReviveStarted(nullptr);
}

bool AOWPlayerCharacter::TryClaimReviver(AOWLethalSquadMember* SquadMember)
{
    if (!bIsDowned || bIsKilled || !IsValid(SquadMember)) return false;
    if (IsValid(ActiveReviver) && ActiveReviver != SquadMember) return false;
    ActiveReviver = SquadMember;
    OnSquadReviveStarted(SquadMember);
    return true;
}

void AOWPlayerCharacter::ReleaseReviver(AOWLethalSquadMember* SquadMember)
{
    if (ActiveReviver == SquadMember) ActiveReviver = nullptr;
}

bool AOWPlayerCharacter::CompleteSquadRevive(AOWLethalSquadMember* SquadMember)
{
    if (!bIsDowned || bIsKilled || !IsValid(SquadMember) || ActiveReviver != SquadMember ||
        FVector::DistSquared(GetActorLocation(), SquadMember->GetActorLocation()) > FMath::Square(250.0f)) return false;
    bIsDowned = false;
    ActiveReviver = nullptr;
    CurrentHealth = FMath::Clamp(ReviveHealth, 1.0f, MaxHealth);
    GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    EnableInput(Cast<APlayerController>(GetController()));
    OnMikeRevived(KnockdownCount);
    return true;
}

void AOWPlayerCharacter::HandleFinalDeath()
{
    if (bIsKilled) return;
    bIsKilled = true;
    bIsDowned = false;
    ActiveReviver = nullptr;
    ExitCover();
    StopFire();
    DisableInput(nullptr);
    GetCharacterMovement()->StopMovementImmediately();
    GetCharacterMovement()->DisableMovement();
    OnMikeKilled();
    GetWorldTimerManager().SetTimer(FinalDeathRespawnTimer, this,
        &AOWPlayerCharacter::RespawnAtSavedCheckpoint, 2.5f, false);
}

void AOWPlayerCharacter::RespawnAtSavedCheckpoint()
{
    UGameInstance* GameInstance = GetGameInstance();
    UOWCampaignSaveSubsystem* SaveSubsystem = GameInstance
        ? GameInstance->GetSubsystem<UOWCampaignSaveSubsystem>() : nullptr;
    FName CheckpointId;
    int32 ChapterIndex = 0;
    TArray<FName> CompletedObjectives;
    const bool bRestored = SaveSubsystem &&
        SaveSubsystem->LoadLatestCheckpoint(this, CheckpointId, ChapterIndex, CompletedObjectives);
    if (bRestored)
    {
        bIsKilled = false;
        bIsDowned = false;
        KnockdownCount = 0;
        ActiveReviver = nullptr;
        GetCharacterMovement()->SetMovementMode(MOVE_Walking);
        EnableInput(Cast<APlayerController>(GetController()));
    }
    OnCheckpointRespawn(bRestored);
}