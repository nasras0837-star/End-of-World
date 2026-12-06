#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "OWPlayerCharacter.h"
#include "OWPlayerUpgradeComponent.h"
#include "OWCampaignSaveGame.generated.h"

/** Versioned campaign checkpoint data. Add migrations when SaveFormatVersion changes. */
UCLASS()
class ENDOFWORLD_API UOWCampaignSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Save")
    int32 SaveFormatVersion = 2;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Save")
    bool bIsAutoSave = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Save")
    int32 ChapterIndex = 1;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Save")
    FName CheckpointId = NAME_None;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Save")
    FTransform PlayerTransform = FTransform::Identity;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Save")
    float PlayerHealth = 250.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Save")
    TArray<EOWWeaponType> UnlockedWeapons;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Save")
    EOWWeaponType ActiveWeapon = EOWWeaponType::NukeThermalAssaultRifle;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Save")
    TArray<FName> CompletedObjectives;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Save|Progression")
    int32 PlayerLevel = 1;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Save|Progression")
    int32 PlayerXP = 0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Save|Progression")
    int32 AvailableSkillPoints = 0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Save|Progression")
    EOWPlayerClass SelectedClass = EOWPlayerClass::Vanguard;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Save|Progression")
    TArray<EOWPlayerSkill> UnlockedSkills;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Campaign|Save|Progression")
    TArray<EOWPlayerSkill> EquippedSkillSlots;
};
