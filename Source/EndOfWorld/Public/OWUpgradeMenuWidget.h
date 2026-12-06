#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OWPlayerUpgradeComponent.h"
#include "OWUpgradeMenuWidget.generated.h"

class UBorder;
class UOverlay;
class USoundBase;
class UNiagaraSystem;
class UButton;
class UProgressBar;
class UScaleBox;
class USizeBox;
class UScrollBox;
class UTextBlock;
class UVerticalBox;
class APlayerController;

/**
 * Native, runtime-built dark sci-fi class and skill-tree screen for Mike.
 * Can be used directly or subclassed in UMG for project-specific artwork.
 */
UCLASS()
class ENDOFWORLD_API UOWUpgradeMenuWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="Progression|UI")
    void InitializeForPlayer(UOWPlayerUpgradeComponent* InProgression);

    UFUNCTION(BlueprintCallable, Category="Progression|UI")
    void CloseMenu();

    UFUNCTION(BlueprintCallable, Category="Progression|UI")
    void RefreshMenu();

    UFUNCTION(BlueprintCallable, Category="Progression|UI")
    void FocusFirstAvailableControl(APlayerController* PlayerController);

protected:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
    virtual FReply NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

private:
    UPROPERTY(Transient)
    TObjectPtr<UOWPlayerUpgradeComponent> Progression;

    UPROPERTY(Transient)
    TObjectPtr<UVerticalBox> MainColumn;

    UPROPERTY(Transient)
    TObjectPtr<UBorder> LevelUpBanner;

    UPROPERTY(Transient)
    TObjectPtr<UTextBlock> LevelUpBannerText;

    UPROPERTY(EditDefaultsOnly, Category="Progression|Presentation")
    TObjectPtr<USoundBase> LevelUpSound;

    UPROPERTY(EditDefaultsOnly, Category="Progression|Presentation")
    TObjectPtr<UNiagaraSystem> LevelUpVFX;

    int32 LastKnownLevel = 0;
    float LevelUpPresentationTime = 0.0f;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UBorder>> SkillCards;

    UPROPERTY(Transient)
    TArray<EOWPlayerSkill> SkillCardSkills;

    UPROPERTY(Transient)
    TArray<EOWPlayerSkill> PreviousUnlockedSkills;

    UPROPERTY(Transient)
    TArray<EOWPlayerSkill> RecentUnlockSkills;

    bool bHasUnlockBaseline = false;
    float UnlockPulseTimeRemaining = 0.0f;

    UPROPERTY(Transient)
    TObjectPtr<UVerticalBox> SkillList;

    UPROPERTY(Transient)
    TObjectPtr<UTextBlock> LevelText;

    UPROPERTY(Transient)
    TObjectPtr<UTextBlock> XPText;

    UPROPERTY(Transient)
    TObjectPtr<UTextBlock> SkillPointsText;

    UPROPERTY(Transient)
    TObjectPtr<UTextBlock> ClassStatusText;

    UPROPERTY(Transient)
    TObjectPtr<UTextBlock> ClassDescriptionText;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UButton>> ClassButtons;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UButton>> SlotButtons;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UButton>> SkillActionButtons;

    UPROPERTY(Transient)
    TObjectPtr<UTextBlock> SelectedSlotText;

    UPROPERTY(Transient)
    TObjectPtr<UProgressBar> XPProgress;

    int32 SelectedSlot = 0;

    void BuildLayout();
    void PlayLevelUpPresentation(int32 NewLevel);
    void HandleSelectClass(EOWPlayerClass NewClass);
    void HandleSelectSlot(int32 Slot);
    void HandleSelectSkill(EOWPlayerSkill Skill);
    UTextBlock* MakeText(const FString& Text, int32 Size, const FLinearColor& Color);
    UButton* MakeButton(const FString& Label);
    static FText GetClassName(EOWPlayerClass Class);
    static FText GetClassDescription(EOWPlayerClass Class);
    static FText GetSkillName(EOWPlayerSkill Skill);
    static FText GetSkillDescription(EOWPlayerSkill Skill);
    static bool IsPassiveSkill(EOWPlayerSkill Skill);
    static FText GetClassEmblem(EOWPlayerClass Class);
    static FText GetSkillEmblem(EOWPlayerSkill Skill);
    static FLinearColor GetClassAccent(EOWPlayerClass Class);
};
