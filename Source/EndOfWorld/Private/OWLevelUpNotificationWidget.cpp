#include "OWLevelUpNotificationWidget.h"

#include "Components/Border.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Blueprint/WidgetTree.h"
#include "Styling/CoreStyle.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Sound/SoundBase.h"

namespace
{
    const FLinearColor BannerFill(0.006f, 0.025f, 0.055f, 0.94f);
    const FLinearColor ElectricBlue(0.02f, 0.62f, 1.0f, 1.0f);
    const FLinearColor BrightGreen(0.10f, 1.0f, 0.68f, 1.0f);
    const FLinearColor WhiteText(0.90f, 0.97f, 1.0f, 1.0f);
}

void UOWLevelUpNotificationWidget::NativeConstruct()
{
    Super::NativeConstruct();
    BuildLayout();
    if (bHasPendingLevel)
        PlayPresentation();
}

void UOWLevelUpNotificationWidget::InitializeForLevel(int32 NewLevel)
{
    PendingLevel = FMath::Max(1, NewLevel);
    bHasPendingLevel = true;
    if (Banner && TitleText)
        PlayPresentation();
}

void UOWLevelUpNotificationWidget::BuildLayout()
{
    if (!WidgetTree || WidgetTree->RootWidget)
        return;

    UOverlay* Root = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass());
    WidgetTree->RootWidget = Root;

    Banner = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
    Banner->SetBrushColor(BannerFill);
    Banner->SetPadding(FMargin(56.0f, 24.0f));
    Banner->SetVisibility(ESlateVisibility::Collapsed);
    Banner->SetRenderOpacity(0.0f);
    Banner->SetRenderScale(FVector2D(0.90f, 0.90f));

    UVerticalBox* Copy = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
    UTextBlock* Eyebrow = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Eyebrow->SetText(FText::FromString(TEXT("COMBAT EVOLUTION")));
    Eyebrow->SetColorAndOpacity(ElectricBlue);
    Eyebrow->SetFont(FCoreStyle::GetDefaultFontStyle(FName(TEXT("Bold")), 17));
    Eyebrow->SetJustification(ETextJustify::Center);
    Copy->AddChildToVerticalBox(Eyebrow);

    TitleText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    TitleText->SetText(FText::FromString(TEXT("LEVEL 02 REACHED")));
    TitleText->SetColorAndOpacity(BrightGreen);
    TitleText->SetFont(FCoreStyle::GetDefaultFontStyle(FName(TEXT("Bold")), 48));
    TitleText->SetJustification(ETextJustify::Center);
    Copy->AddChildToVerticalBox(TitleText);

    SubtitleText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    SubtitleText->SetText(FText::FromString(TEXT("NEW SKILL POINT AVAILABLE")));
    SubtitleText->SetColorAndOpacity(WhiteText);
    SubtitleText->SetFont(FCoreStyle::GetDefaultFontStyle(FName(TEXT("Regular")), 17));
    SubtitleText->SetJustification(ETextJustify::Center);
    Copy->AddChildToVerticalBox(SubtitleText);

    Banner->SetContent(Copy);
    UOverlaySlot* Slot = Root->AddChildToOverlay(Banner);
    Slot->SetHorizontalAlignment(HAlign_Center);
    Slot->SetVerticalAlignment(VAlign_Top);
    Slot->SetPadding(FMargin(24.0f, 110.0f, 24.0f, 0.0f));
}

void UOWLevelUpNotificationWidget::PlayPresentation()
{
    if (!Banner || !TitleText)
        return;

    TitleText->SetText(FText::FromString(FString::Printf(TEXT("LEVEL %02d REACHED"), PendingLevel)));
    if (SubtitleText)
        SubtitleText->SetText(FText::FromString(TEXT("NEW SKILL POINT AVAILABLE")));
    Banner->SetVisibility(ESlateVisibility::Visible);
    Banner->SetRenderOpacity(0.0f);
    Banner->SetRenderScale(FVector2D(0.90f, 0.90f));
    RemainingTime = 3.25f;
    bHasPendingLevel = false;

    if (LevelUpSound)
        UGameplayStatics::PlaySound2D(this, LevelUpSound);

    if (LevelUpVFX)
    {
        if (APlayerController* PC = GetOwningPlayer())
        {
            if (APawn* PlayerPawn = PC->GetPawn())
            {
                UNiagaraFunctionLibrary::SpawnSystemAtLocation(
                    GetWorld(), LevelUpVFX, PlayerPawn->GetActorLocation(),
                    PlayerPawn->GetActorRotation(), FVector(1.0f), true, true,
                    ENCPoolMethod::AutoRelease, true);
            }
        }
    }
}

void UOWLevelUpNotificationWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    if (!Banner || RemainingTime <= 0.0f)
        return;

    RemainingTime = FMath::Max(0.0f, RemainingTime - InDeltaTime);
    const float Elapsed = 3.25f - RemainingTime;
    const float FadeIn = FMath::Clamp(Elapsed / 0.24f, 0.0f, 1.0f);
    const float FadeOut = FMath::Clamp(RemainingTime / 0.42f, 0.0f, 1.0f);
    const float Alpha = FMath::Min(FadeIn, FadeOut);
    const float Scale = 0.90f + 0.10f * FMath::Clamp(Elapsed / 0.24f, 0.0f, 1.0f);
    Banner->SetRenderOpacity(Alpha);
    Banner->SetRenderScale(FVector2D(Scale, Scale));
    Banner->SetRenderTranslation(FVector2D(0.0f, 14.0f * (1.0f - FadeIn)));

    if (RemainingTime <= 0.0f)
    {
        Banner->SetVisibility(ESlateVisibility::Collapsed);
        RemoveFromParent();
    }
}
