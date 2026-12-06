#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OWPlayerUpgradeComponent.generated.h"

UENUM(BlueprintType)
enum class EOWPlayerClass : uint8
{
    Vanguard UMETA(DisplayName="Vanguard"),
    Phantom UMETA(DisplayName="Phantom"),
    Tactician UMETA(DisplayName="Tactician"),
    Survivor UMETA(DisplayName="Survivor")
};

UENUM(BlueprintType)
enum class EOWPlayerSkill : uint8
{
    None UMETA(DisplayName="Empty"),
    KineticRush UMETA(DisplayName="Kinetic Rush"),
    Groundbreaker UMETA(DisplayName="Groundbreaker"),
    PhaseDodge UMETA(DisplayName="Phase Dodge"),
    ExecutionerFocus UMETA(DisplayName="Executioner Focus"),
    Overdrive UMETA(DisplayName="Overdrive"),
    ShockwaveGrenade UMETA(DisplayName="Shockwave Grenade"),
    AdrenalSurge UMETA(DisplayName="Adrenal Surge"),
    IronWill UMETA(DisplayName="Iron Will")
};

/** Campaign-persistent class specialization, XP, skill-point and active-skill progression for Mike. */
UCLASS(ClassGroup=(EndOfWorld), meta=(BlueprintSpawnableComponent))
class ENDOFWORLD_API UOWPlayerUpgradeComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UOWPlayerUpgradeComponent();

    UFUNCTION(BlueprintPure, Category="Progression")
    int32 GetPlayerLevel() const { return PlayerLevel; }
    UFUNCTION(BlueprintPure, Category="Progression")
    int32 GetCurrentXP() const { return CurrentXP; }
    UFUNCTION(BlueprintPure, Category="Progression")
    int32 GetXPToNextLevel() const { return XPToNextLevel; }
    UFUNCTION(BlueprintPure, Category="Progression")
    int32 GetAvailableSkillPoints() const { return AvailableSkillPoints; }
    UFUNCTION(BlueprintPure, Category="Progression")
    EOWPlayerClass GetSelectedClass() const { return SelectedClass; }
    UFUNCTION(BlueprintPure, Category="Progression")
    TArray<EOWPlayerSkill> GetUnlockedSkills() const { return UnlockedSkills; }
    UFUNCTION(BlueprintPure, Category="Progression")
    TArray<EOWPlayerSkill> GetEquippedSkillSlots() const { return EquippedSkillSlots; }

    UFUNCTION(BlueprintCallable, Category="Progression")
    int32 AwardExperience(int32 Amount, FName Reason);
    UFUNCTION(BlueprintCallable, Category="Progression")
    bool SelectClass(EOWPlayerClass NewClass);
    UFUNCTION(BlueprintCallable, Category="Progression")
    void SetClassSelectionAvailable(bool bAvailable);
    UFUNCTION(BlueprintPure, Category="Progression")
    bool IsClassSelectionAvailable() const { return bClassSelectionAvailable; }
    UFUNCTION(BlueprintPure, Category="Progression")
    bool CanUnlockSkill(EOWPlayerSkill Skill) const;
    UFUNCTION(BlueprintPure, Category="Progression")
    int32 GetSkillRequiredLevel(EOWPlayerSkill Skill) const;
    UFUNCTION(BlueprintCallable, Category="Progression")
    bool UnlockSkill(EOWPlayerSkill Skill);
    UFUNCTION(BlueprintCallable, Category="Progression")
    bool EquipSkill(EOWPlayerSkill Skill, int32 Slot);
    UFUNCTION(BlueprintCallable, Category="Progression")
    bool ActivateEquippedSkill(int32 Slot);
    UFUNCTION(BlueprintCallable, Category="Progression|Save")
    void RestoreProgress(int32 SavedLevel, int32 SavedXP, int32 SavedSkillPoints,
        EOWPlayerClass SavedClass, const TArray<EOWPlayerSkill>& SavedSkills,
        const TArray<EOWPlayerSkill>& SavedEquippedSkills);

    UFUNCTION(BlueprintPure, Category="Progression|Combat")
    bool IsPhaseProtected() const { return bPhaseProtected; }
    UFUNCTION(BlueprintPure, Category="Progression|Combat")
    float GetWeaponDamageMultiplier() const { return bOverdriveActive ? 1.5f : 1.0f; }
    UFUNCTION(BlueprintPure, Category="Progression|Combat")
    float GetMeleeDamageMultiplier() const { return bOverdriveActive ? 1.5f : 1.0f; }
    UFUNCTION(BlueprintPure, Category="Progression|Combat")
    float GetExecutionThresholdBonus() const { return SelectedClass == EOWPlayerClass::Phantom && UnlockedSkills.Contains(EOWPlayerSkill::ExecutionerFocus) ? 0.15f : 0.0f; }
    UFUNCTION(BlueprintPure, Category="Progression|Combat")
    float GetDamageReduction() const { return SelectedClass == EOWPlayerClass::Survivor && UnlockedSkills.Contains(EOWPlayerSkill::IronWill) ? 0.15f : 0.0f; }

    UFUNCTION(BlueprintImplementableEvent, Category="Progression|UI")
    void OnExperienceAwarded(int32 Amount, FName Reason, int32 NewXPIntoLevel);
    UFUNCTION(BlueprintImplementableEvent, Category="Progression|UI")
    void OnProgressionChanged(int32 NewLevel, int32 NewXP, int32 XPRequired, int32 SkillPoints);
    UFUNCTION(BlueprintImplementableEvent, Category="Progression|UI")
    void OnSkillUnlocked(EOWPlayerSkill Skill);
    UFUNCTION(BlueprintImplementableEvent, Category="Progression|UI")
    void OnClassChanged(EOWPlayerClass NewClass);
    UFUNCTION(BlueprintImplementableEvent, Category="Progression|Combat")
    void OnSkillActivated(EOWPlayerSkill Skill);
    UFUNCTION(BlueprintImplementableEvent, Category="Progression|Combat")
    void OnSkillCooldownStarted(EOWPlayerSkill Skill, float CooldownSeconds);

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Progression", meta=(AllowPrivateAccess="true"))
    int32 PlayerLevel = 1;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Progression", meta=(AllowPrivateAccess="true"))
    int32 CurrentXP = 0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Progression", meta=(AllowPrivateAccess="true"))
    int32 XPToNextLevel = 100;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Progression", meta=(AllowPrivateAccess="true"))
    int32 AvailableSkillPoints = 0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Progression", meta=(AllowPrivateAccess="true"))
    EOWPlayerClass SelectedClass = EOWPlayerClass::Vanguard;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Progression", meta=(AllowPrivateAccess="true"))
    TArray<EOWPlayerSkill> UnlockedSkills;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Progression", meta=(AllowPrivateAccess="true"))
    TArray<EOWPlayerSkill> EquippedSkillSlots;

    UPROPERTY(EditDefaultsOnly, Category="Progression|Combat")
    float KineticRushDamage = 85.0f;
    UPROPERTY(EditDefaultsOnly, Category="Progression|Combat")
    float KineticRushDistance = 900.0f;
    UPROPERTY(EditDefaultsOnly, Category="Progression|Combat")
    float GroundbreakerDamage = 110.0f;
    UPROPERTY(EditDefaultsOnly, Category="Progression|Combat")
    float GroundbreakerRadius = 550.0f;
    UPROPERTY(EditDefaultsOnly, Category="Progression|Combat")
    float ShockwaveDamage = 95.0f;
    UPROPERTY(EditDefaultsOnly, Category="Progression|Combat")
    float ShockwaveRadius = 475.0f;
    UPROPERTY(EditDefaultsOnly, Category="Progression|Combat")
    float PhaseDuration = 1.25f;
    UPROPERTY(EditDefaultsOnly, Category="Progression|Combat")
    float OverdriveDuration = 10.0f;
    UPROPERTY(EditDefaultsOnly, Category="Progression|Combat")
    float AdrenalHealAmount = 100.0f;

    bool bClassSelectionAvailable = false;
    bool bPhaseProtected = false;
    bool bOverdriveActive = false;
    FTimerHandle PhaseTimerHandle;
    FTimerHandle OverdriveTimerHandle;
    TMap<EOWPlayerSkill, float> SkillCooldowns;

    int32 GetXPRequirementForLevel(int32 Level) const;
    bool IsSkillAvailableForClass(EOWPlayerSkill Skill) const;
    float GetSkillCooldown(EOWPlayerSkill Skill) const;
    bool IsSkillOnCooldown(EOWPlayerSkill Skill) const;
    void StartSkillCooldown(EOWPlayerSkill Skill);
    bool IsHostileTarget(const AActor* Target) const;
    void ApplyRadialDamage(float Damage, float Radius);
    void ActivateKineticRush();
    void ActivateGroundbreaker();
    void ActivatePhaseDodge();
    void ActivateOverdrive();
    void ActivateShockwaveGrenade();
    void ActivateAdrenalSurge();
    void EndPhaseProtection();
    void EndOverdrive();
};
