#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OWLevelUpNotificationWidget.generated.h"

class UBorder;
class UTextBlock;
class USoundBase;
class UNiagaraSystem;

/** Short gameplay HUD announcement shown whenever Mike earns one or more levels. */
UCLASS()
class ENDOFWORLD_API UOWLevelUpNotificationWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="Progression|UI")
    void InitializeForLevel(int32 NewLevel);

protected:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
    UPROPERTY(Transient)
    TObjectPtr<UBorder> Banner;

    UPROPERTY(Transient)
    TObjectPtr<UTextBlock> TitleText;

    UPROPERTY(Transient)
    TObjectPtr<UTextBlock> SubtitleText;

    UPROPERTY(EditDefaultsOnly, Category="Progression|Presentation")
    TObjectPtr<USoundBase> LevelUpSound;

    UPROPERTY(EditDefaultsOnly, Category="Progression|Presentation")
    TObjectPtr<UNiagaraSystem> LevelUpVFX;

    int32 PendingLevel = 1;
    float RemainingTime = 0.0f;
    bool bHasPendingLevel = false;

    void BuildLayout();
    void PlayPresentation();
};
