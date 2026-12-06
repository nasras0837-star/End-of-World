#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OWPlayerUpgradeComponent.h"
#include "OWPlayerCharacter.generated.h"

UENUM(BlueprintType)
enum class EOWWeaponType : uint8
{
    NukeThermalAssaultRifle UMETA(DisplayName="Nuke Thermal Assault Rifle"),
    NukeThermalLaser UMETA(DisplayName="Nuke Thermal Laser"),
    Shotgun UMETA(DisplayName="Shotgun"),
    SniperRifle UMETA(DisplayName="Sniper Rifle"),
    AutomaticMachineGun UMETA(DisplayName="Automatic Machine Gun"),
    MissileLauncher UMETA(DisplayName="Missile Launcher")
};

UENUM(BlueprintType)
enum class EOWNukeThermalWeapon : uint8
{
    NukeThermalAssaultRifle UMETA(DisplayName="Nuke Thermal Assault Rifle"),
    NukeThermalLaser UMETA(DisplayName="Nuke Thermal Laser")
};

class USpringArmComponent;
class UCameraComponent;
class AOWCoverPoint;
class AOWLethalSquadMember;
class AOWChapterOneCivilian;
class UOWUpgradeMenuWidget;
class UOWLevelUpNotificationWidget;

UCLASS()
class ENDOFWORLD_API AOWPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AOWPlayerCharacter();

    UFUNCTION(BlueprintCallable, Category="Mission|Interaction")
    void SetNearbyRescueCivilian(AOWChapterOneCivilian* Civilian);
    UFUNCTION(BlueprintCallable, Category="Mission|Interaction")
    void ClearNearbyRescueCivilian(AOWChapterOneCivilian* Civilian);

    UFUNCTION(BlueprintPure, Category="Campaign|Save")
    TArray<EOWWeaponType> GetUnlockedWeaponsForSave() const { return UnlockedWeapons; }
    UFUNCTION(BlueprintPure, Category="Progression")
    UOWPlayerUpgradeComponent* GetUpgradeComponent() const { return UpgradeComponent; }
    UFUNCTION(BlueprintCallable, Category="Progression|Combat")
    void ActivateUpgradeSlot1();
    void ActivateUpgradeSlot2();
    void ActivateUpgradeSlot3();
    void ActivateUpgradeSlot4();
    UFUNCTION(BlueprintCallable, Category="Progression|Combat")
    void HealFromUpgrade(float Amount);
    UFUNCTION(BlueprintCallable, Category="Progression")
    int32 AwardCampaignXP(int32 Amount, FName Reason);
    UFUNCTION(BlueprintCallable, Category="Progression|UI")
    void ToggleUpgradeMenu();
    UFUNCTION(BlueprintCallable, Category="Progression|UI")
    void RefreshUpgradeMenu();

    UFUNCTION(BlueprintPure, Category="Campaign|Save")
    float GetCurrentHealthForSave() const { return CurrentHealth; }

    UFUNCTION(BlueprintPure, Category="Campaign|Save")
    EOWWeaponType GetActiveWeaponForSave() const { return ActiveWeapon; }

    UFUNCTION(BlueprintPure, Category="Player|Recovery")
    bool IsDowned() const { return bIsDowned; }
    UFUNCTION(BlueprintPure, Category="Player|Recovery")
    bool IsKilled() const { return bIsKilled; }
    UFUNCTION(BlueprintPure, Category="Combat|Cover")
    bool IsInCover() const { return bIsInCover; }
    UFUNCTION(BlueprintPure, Category="Combat|Cover")
    bool IsPeekingFromCover() const { return bIsPeekingFromCover; }
    UFUNCTION(BlueprintPure, Category="Combat|Cover")
    bool IsInHighCover() const;
    UFUNCTION(BlueprintPure, Category="Player")
    bool IsSprinting() const { return bIsSprinting; }
    UFUNCTION(BlueprintPure, Category="Combat|Defense")
    bool IsBlocking() const { return bIsBlocking; }
    UFUNCTION(BlueprintPure, Category="Combat|Aim")
    bool IsAiming() const { return bIsAiming; }
    UFUNCTION(BlueprintPure, Category="Combat|Weapons")
    EOWWeaponType GetActiveWeaponType() const { return ActiveWeapon; }
    UFUNCTION(BlueprintPure, Category="Player|Recovery")
    int32 GetKnockdownCount() const { return KnockdownCount; }
    UFUNCTION(BlueprintCallable, Category="Player|Recovery")
    bool TryClaimReviver(AOWLethalSquadMember* SquadMember);
    UFUNCTION(BlueprintCallable, Category="Player|Recovery")
    void ReleaseReviver(AOWLethalSquadMember* SquadMember);
    UFUNCTION(BlueprintCallable, Category="Player|Recovery")
    bool CompleteSquadRevive(AOWLethalSquadMember* SquadMember);

    UFUNCTION(BlueprintCallable, Category="Campaign|Save")
    void NotifyAutoSaveCompleted(bool bSuccess) { OnCampaignAutoSaveCompleted(bSuccess); }
    UFUNCTION(BlueprintImplementableEvent, Category="Campaign|Save|Auto")
    void OnCampaignAutoSaveCompleted(bool bSuccess);

    UFUNCTION(BlueprintCallable, Category="Campaign|Save")
    void RestoreCampaignState(float SavedHealth, const TArray<EOWWeaponType>& SavedWeapons,
        EOWWeaponType SavedActiveWeapon, int32 SavedLevel, int32 SavedXP, int32 SavedSkillPoints,
        EOWPlayerClass SavedClass, const TArray<EOWPlayerSkill>& SavedSkills,
        const TArray<EOWPlayerSkill>& SavedEquippedSkills);

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void Fire();
    void StopFire();
    void FireCurrentWeapon();
    void ThrowGrenade();
    void FireMissile();
    void ResetGrenadeCooldown();
    void ResetMissileCooldown();
    void Reload();
    void CompleteReload();
    void SwitchWeapon();
    void Melee();
    void TryNukeThermalBladeExecution();
    void Dodge();
    void StartBlock();
    void StopBlock();
    void StartSprint();
    void StopSprint();
    void ResetDodge();
    void ToggleCover();
    void ExitCover();
    void MoveAlongCover(float Value);
    void StartCoverPeek();
    void StopCoverPeek();
    void StartAim();
    void StopAim();
    void OpenUpgradeMenu();
    void InteractWithNearbyCivilian();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Camera|Aim")
    float DefaultCameraArmLength = 360.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Camera|Aim")
    float AimCameraArmLength = 235.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Camera|Aim")
    float CameraTransitionSpeed = 12.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Camera|Aim")
    float DefaultCameraFOV = 90.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Camera|Aim")
    float AimCameraFOV = 78.0f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat|Aim")
    bool bIsAiming = false;

    UFUNCTION(BlueprintImplementableEvent, Category="Animation|Combat")
    void OnPlayerFireAnimationRequested(EOWWeaponType Weapon);
    UFUNCTION(BlueprintImplementableEvent, Category="Animation|Combat")
    void OnPlayerMeleeAnimationRequested();
    UFUNCTION(BlueprintImplementableEvent, Category="Animation|Combat")
    void OnPlayerDodgeAnimationRequested(FVector Direction);
    UFUNCTION(BlueprintImplementableEvent, Category="Animation|Combat")
    void OnPlayerWeaponSwitchAnimationRequested(EOWWeaponType PreviousWeapon, EOWWeaponType NewWeapon);
    UFUNCTION(BlueprintImplementableEvent, Category="Animation|Combat")
    void OnPlayerAimChanged(bool bAiming);
    UFUNCTION(BlueprintImplementableEvent, Category="Animation|Combat")
    void OnPlayerBlockChanged(bool bBlocking);
    UFUNCTION(BlueprintImplementableEvent, Category="Animation|Combat")
    void OnPlayerDamaged(float AppliedDamage);

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Ranged")
    float WeaponDamage = 25.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Ranged")
    float WeaponRange = 12000.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Ranged")
    float SecondaryWeaponDamage = 40.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Ranged")
    float SecondaryWeaponRange = 9000.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Ranged")
    int32 MagazineSize = 30;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat|Ranged")
    int32 CurrentAmmo = 30;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat|Ranged")
    bool bUnlimitedAmmo = true;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Ranged")
    float ReloadDuration = 1.8f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat|Ranged")
    bool bUsingSecondaryWeapon = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat|Arsenal")
    EOWWeaponType ActiveWeapon = EOWWeaponType::NukeThermalAssaultRifle;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat|Arsenal")
    TArray<EOWWeaponType> UnlockedWeapons;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat|Arsenal")
    bool bAutomaticFireActive = false;

    FTimerHandle AutomaticFireTimerHandle;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Arsenal")
    float ShotgunPelletSpreadDegrees = 5.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Arsenal")
    int32 ShotgunPelletCount = 8;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Arsenal")
    float ShotgunDamagePerPellet = 12.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Arsenal")
    float SniperDamage = 125.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Arsenal")
    float MachineGunDamage = 13.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Arsenal")
    float MissileDamage = 180.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Arsenal")
    float GrenadeDamage = 150.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Arsenal")
    float GrenadeCooldown = 4.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Arsenal")
    float MissileCooldown = 1.8f;

    bool bCanThrowGrenade = true;
    bool bCanFireMissile = true;
    FTimerHandle GrenadeCooldownTimerHandle;
    FTimerHandle MissileCooldownTimerHandle;

    UFUNCTION(BlueprintCallable, Category="Combat|Arsenal")
    void UnlockWeapon(EOWWeaponType Weapon);

    UFUNCTION(BlueprintImplementableEvent, Category="Combat|Arsenal")
    void OnWeaponFired(EOWWeaponType Weapon, FVector Origin, FVector Direction);

    UFUNCTION(BlueprintImplementableEvent, Category="Combat|Arsenal")
    void OnExplosiveWeaponRequested(EOWWeaponType Weapon, FVector Origin, FVector Direction, float Damage);

    UFUNCTION(BlueprintImplementableEvent, Category="Combat|Arsenal")
    void OnGrenadeThrowRequested(FVector Origin, FVector Direction, float Damage);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat|Ranged")
    EOWNukeThermalWeapon ActiveNukeThermalWeapon = EOWNukeThermalWeapon::NukeThermalAssaultRifle;

    UFUNCTION(BlueprintImplementableEvent, Category="Combat|Ranged")
    void OnNukeThermalWeaponFired(EOWNukeThermalWeapon Weapon, FVector TraceStart, FVector TraceEnd, bool bHit, FVector ImpactPoint);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat|Ranged")
    bool bIsReloading = false;

    FTimerHandle ReloadTimerHandle;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Melee")
    float MeleeDamage = 45.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Melee")
    float MeleeRange = 190.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Melee|Nuke Thermal Blade")
    float NukeThermalExecutionRange = 210.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Melee|Nuke Thermal Blade", meta=(ClampMin="0.0", ClampMax="1.0"))
    float NukeThermalExecutionHealthThreshold = 0.45f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat|Melee|Nuke Thermal Blade")
    bool bNukeThermalExecutionPending = false;

    UPROPERTY(Transient)
    TObjectPtr<class AOWSupremeInfantry> PendingNukeThermalExecutionTarget;

    UPROPERTY(Transient)
    TObjectPtr<AOWChapterOneCivilian> NearbyRescueCivilian;

    UFUNCTION(BlueprintImplementableEvent, Category="Combat|Melee|Nuke Thermal Blade")
    void OnNukeThermalBladeExecutionStarted(AActor* Target);

    UFUNCTION(BlueprintCallable, Category="Combat|Melee|Nuke Thermal Blade")
    void CompleteNukeThermalBladeExecution();

    UFUNCTION(BlueprintCallable, Category="Combat|Melee|Nuke Thermal Blade")
    void CancelNukeThermalBladeExecution();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Cover")
    float CoverSearchRadius = 450.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat|Cover")
    bool bIsInCover = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat|Cover")
    bool bIsPeekingFromCover = false;

    UPROPERTY(Transient, VisibleAnywhere, BlueprintReadOnly, Category="Combat|Cover")
    TObjectPtr<AOWCoverPoint> CurrentCoverPoint;

    UFUNCTION(BlueprintImplementableEvent, Category="Combat|Cover")
    void OnCoverStateChanged(bool bEnteringCover, bool bHighCover);

    UFUNCTION(BlueprintImplementableEvent, Category="Combat|Cover")
    void OnCoverPeekChanged(bool bPeeking, bool bHighCover);

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Defense")
    float BlockDamageMultiplier = 0.25f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Defense")
    float DodgeStrength = 950.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Defense")
    float DodgeCooldown = 1.1f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Player")
    float MaxHealth = 250.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Player")
    float CurrentHealth = 250.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat|Defense")
    bool bIsBlocking = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Player")
    bool bIsSprinting = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Player|Recovery") bool bIsDowned = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Player|Recovery") bool bIsKilled = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Player|Recovery") int32 KnockdownCount = 0;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Player|Recovery") float ReviveHealth = 90.0f;
    UPROPERTY(Transient) TObjectPtr<AOWLethalSquadMember> ActiveReviver;
    FTimerHandle FinalDeathRespawnTimer;

    UFUNCTION(BlueprintImplementableEvent, Category="Player|Recovery") void OnMikeKnockedDown(int32 KnockdownNumber);
    UFUNCTION(BlueprintImplementableEvent, Category="Player|Recovery") void OnSquadReviveStarted(AActor* RevivingMember);
    UFUNCTION(BlueprintImplementableEvent, Category="Player|Recovery") void OnMikeRevived(int32 KnockdownNumber);
    UFUNCTION(BlueprintImplementableEvent, Category="Player|Recovery") void OnMikeKilled();
    UFUNCTION(BlueprintImplementableEvent, Category="Player|Recovery") void OnCheckpointRespawn(bool bSuccess);

private:
    UPROPERTY(EditDefaultsOnly, Category="Progression|UI")
    TSubclassOf<UOWUpgradeMenuWidget> UpgradeMenuWidgetClass;
    UPROPERTY(Transient)
    TObjectPtr<UOWUpgradeMenuWidget> ActiveUpgradeMenu;

    UPROPERTY(EditDefaultsOnly, Category="Progression|UI")
    TSubclassOf<UOWLevelUpNotificationWidget> LevelUpNotificationWidgetClass;

    UPROPERTY(Transient)
    TObjectPtr<UOWLevelUpNotificationWidget> ActiveLevelUpNotification;

    void EnterDownedState();
    void HandleFinalDeath();
    void RespawnAtSavedCheckpoint();

    bool bCanDodge = true;
    FTimerHandle DodgeTimerHandle;
};