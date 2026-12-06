#include "OWUpgradeMenuWidget.h"

#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/ProgressBar.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/SizeBox.h"
#include "Components/ScaleBox.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Sound/SoundBase.h"
#include "Kismet/GameplayStatics.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/Widget.h"
#include "Blueprint/WidgetTree.h"
#include "Styling/CoreStyle.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"

namespace
{
    const FLinearColor PanelColor(0.008f, 0.018f, 0.045f, 0.97f);
    const FLinearColor CardColor(0.018f, 0.045f, 0.085f, 0.98f);
    const FLinearColor AccentBlue(0.02f, 0.55f, 1.0f, 1.0f);
    const FLinearColor AccentGreen(0.08f, 0.95f, 0.68f, 1.0f);
    const FLinearColor MainText(0.88f, 0.95f, 1.0f, 1.0f);
    const FLinearColor MutedText(0.42f, 0.63f, 0.78f, 1.0f);
}

void UOWUpgradeMenuWidget::InitializeForPlayer(UOWPlayerUpgradeComponent* InProgression)
{
    Progression = InProgression;
    LastKnownLevel = IsValid(Progression) ? Progression->GetPlayerLevel() : 0;
    RefreshMenu();
}

void UOWUpgradeMenuWidget::NativeConstruct()
{
    Super::NativeConstruct();
    SetIsFocusable(true);
    BuildLayout();
    RefreshMenu();
}

void UOWUpgradeMenuWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    if (LevelUpPresentationTime > 0.0f && LevelUpBanner)
    {
        LevelUpPresentationTime = FMath::Max(0.0f, LevelUpPresentationTime - InDeltaTime);
        const float Elapsed = 2.4f - LevelUpPresentationTime;
        const float FadeIn = FMath::Clamp(Elapsed / 0.22f, 0.0f, 1.0f);
        const float FadeOut = FMath::Clamp(LevelUpPresentationTime / 0.32f, 0.0f, 1.0f);
        const float Alpha = FMath::Min(FadeIn, FadeOut);
        const float Pop = 0.88f + 0.12f * FMath::Clamp(Elapsed / 0.22f, 0.0f, 1.0f);
        LevelUpBanner->SetRenderOpacity(Alpha);
        LevelUpBanner->SetRenderScale(FVector2D(Pop, Pop));
        if (LevelUpPresentationTime <= 0.0f)
            LevelUpBanner->SetVisibility(ESlateVisibility::Collapsed);
    }
    if (UnlockPulseTimeRemaining > 0.0f)
    {
        UnlockPulseTimeRemaining = FMath::Max(0.0f, UnlockPulseTimeRemaining - InDeltaTime);
        if (UnlockPulseTimeRemaining <= 0.0f)
        {
            for (UBorder* Card : SkillCards)
                if (Card) Card->SetBrushColor(CardColor);
            RecentUnlockSkills.Reset();
            return;
        }

        const float Pulse = 0.5f + 0.5f * FMath::Sin((1.35f - UnlockPulseTimeRemaining) * 13.0f);
        for (int32 Index = 0; Index < SkillCards.Num(); ++Index)
        {
            if (SkillCards[Index] && RecentUnlockSkills.Contains(SkillCardSkills.IsValidIndex(Index) ? SkillCardSkills[Index] : EOWPlayerSkill::None))
                SkillCards[Index]->SetBrushColor(FLinearColor::LerpUsingHSV(CardColor, AccentGreen, Pulse * 0.42f));
        }
    }
}

FReply UOWUpgradeMenuWidget::NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
    if (InKeyEvent.GetKey() == EKeys::Escape || InKeyEvent.GetKey() == EKeys::Gamepad_FaceButton_Right || InKeyEvent.GetKey() == EKeys::Gamepad_Special_Right)
    {
        CloseMenu();
        return FReply::Handled();
    }
    return Super::NativeOnPreviewKeyDown(InGeometry, InKeyEvent);
}

UTextBlock* UOWUpgradeMenuWidget::MakeText(const FString& Text, int32 Size, const FLinearColor& Color)
{
    UTextBlock* Label = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Label->SetText(FText::FromString(Text));
    Label->SetColorAndOpacity(Color);
    Label->SetFont(FCoreStyle::GetDefaultFontStyle(FName(TEXT("Regular")), Size));
    Label->SetAutoWrapText(true);
    return Label;
}

UButton* UOWUpgradeMenuWidget::MakeButton(const FString& Label)
{
    UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
    Button->SetBackgroundColor(FLinearColor(0.015f, 0.16f, 0.29f, 1.0f));
    Button->SetPadding(FMargin(10.0f, 8.0f));
    Button->SetIsFocusable(true);
    UTextBlock* Text = MakeText(Label, 16, MainText);
    Text->SetJustification(ETextJustify::Center);
    Button->SetContent(Text);
    return Button;
}

FText UOWUpgradeMenuWidget::GetClassName(EOWPlayerClass Class)
{
    switch (Class)
    {
    case EOWPlayerClass::Vanguard: return FText::FromString(TEXT("VANGUARD"));
    case EOWPlayerClass::Phantom: return FText::FromString(TEXT("PHANTOM"));
    case EOWPlayerClass::Tactician: return FText::FromString(TEXT("TACTICIAN"));
    case EOWPlayerClass::Survivor: return FText::FromString(TEXT("SURVIVOR"));
    default: return FText::FromString(TEXT("UNKNOWN"));
    }
}

FText UOWUpgradeMenuWidget::GetClassDescription(EOWPlayerClass Class)
{
    switch (Class)
    {
    case EOWPlayerClass::Vanguard: return FText::FromString(TEXT("Frontline breaker • explosive melee • crowd control"));
    case EOWPlayerClass::Phantom: return FText::FromString(TEXT("Precision combat • evasive defense • blade executions"));
    case EOWPlayerClass::Tactician: return FText::FromString(TEXT("Weapon mastery • damage overdrive • thermal shockwaves"));
    case EOWPlayerClass::Survivor: return FText::FromString(TEXT("Combat endurance • emergency recovery • damage resistance"));
    default: return FText::GetEmpty();
    }
}

FText UOWUpgradeMenuWidget::GetSkillName(EOWPlayerSkill Skill)
{
    switch (Skill)
    {
    case EOWPlayerSkill::KineticRush: return FText::FromString(TEXT("KINETIC RUSH"));
    case EOWPlayerSkill::Groundbreaker: return FText::FromString(TEXT("GROUNDBREAKER"));
    case EOWPlayerSkill::PhaseDodge: return FText::FromString(TEXT("PHASE DODGE"));
    case EOWPlayerSkill::ExecutionerFocus: return FText::FromString(TEXT("EXECUTIONER FOCUS"));
    case EOWPlayerSkill::Overdrive: return FText::FromString(TEXT("OVERDRIVE"));
    case EOWPlayerSkill::ShockwaveGrenade: return FText::FromString(TEXT("SHOCKWAVE PULSE"));
    case EOWPlayerSkill::AdrenalSurge: return FText::FromString(TEXT("ADRENAL SURGE"));
    case EOWPlayerSkill::IronWill: return FText::FromString(TEXT("IRON WILL"));
    default: return FText::FromString(TEXT("LOCKED"));
    }
}

FText UOWUpgradeMenuWidget::GetSkillDescription(EOWPlayerSkill Skill)
{
    switch (Skill)
    {
    case EOWPlayerSkill::KineticRush: return FText::FromString(TEXT("Level 2 • Charge 900 cm through a hostile lane, dealing 85 damage. Cooldown: 12 sec."));
    case EOWPlayerSkill::Groundbreaker: return FText::FromString(TEXT("Level 5 • Strike the ground, dealing 110 damage in a 550 cm radius. Cooldown: 18 sec."));
    case EOWPlayerSkill::PhaseDodge: return FText::FromString(TEXT("Level 2 • Become immune to incoming damage for 1.25 seconds. Cooldown: 16 sec."));
    case EOWPlayerSkill::ExecutionerFocus: return FText::FromString(TEXT("Level 5 • PASSIVE • Raises eligible Supreme infantry blade-execution threshold to 60% health."));
    case EOWPlayerSkill::Overdrive: return FText::FromString(TEXT("Level 2 • Deal 50% more ranged and melee damage for 10 seconds. Cooldown: 25 sec."));
    case EOWPlayerSkill::ShockwaveGrenade: return FText::FromString(TEXT("Level 5 • Release a Nuke Thermal pulse for 95 damage in a 475 cm radius. Cooldown: 14 sec."));
    case EOWPlayerSkill::AdrenalSurge: return FText::FromString(TEXT("Level 2 • Restore up to 100 health. Cooldown: 30 sec."));
    case EOWPlayerSkill::IronWill: return FText::FromString(TEXT("Level 5 • PASSIVE • Reduce incoming damage by 15%."));
    default: return FText::GetEmpty();
    }
}

bool UOWUpgradeMenuWidget::IsPassiveSkill(EOWPlayerSkill Skill)
{
    return Skill == EOWPlayerSkill::ExecutionerFocus || Skill == EOWPlayerSkill::IronWill;
}


FText UOWUpgradeMenuWidget::GetClassEmblem(EOWPlayerClass Class)
{
    switch (Class)
    {
    case EOWPlayerClass::Vanguard: return FText::FromString(TEXT("⚔"));
    case EOWPlayerClass::Phantom: return FText::FromString(TEXT("◈"));
    case EOWPlayerClass::Tactician: return FText::FromString(TEXT("⌖"));
    case EOWPlayerClass::Survivor: return FText::FromString(TEXT("✚"));
    default: return FText::FromString(TEXT("?"));
    }
}

FText UOWUpgradeMenuWidget::GetSkillEmblem(EOWPlayerSkill Skill)
{
    switch (Skill)
    {
    case EOWPlayerSkill::KineticRush: return FText::FromString(TEXT("➤"));
    case EOWPlayerSkill::Groundbreaker: return FText::FromString(TEXT("✹"));
    case EOWPlayerSkill::PhaseDodge: return FText::FromString(TEXT("◉"));
    case EOWPlayerSkill::ExecutionerFocus: return FText::FromString(TEXT("⚔"));
    case EOWPlayerSkill::Overdrive: return FText::FromString(TEXT("ϟ"));
    case EOWPlayerSkill::ShockwaveGrenade: return FText::FromString(TEXT("✥"));
    case EOWPlayerSkill::AdrenalSurge: return FText::FromString(TEXT("✚"));
    case EOWPlayerSkill::IronWill: return FText::FromString(TEXT("⬡"));
    default: return FText::FromString(TEXT("•"));
    }
}

FLinearColor UOWUpgradeMenuWidget::GetClassAccent(EOWPlayerClass Class)
{
    switch (Class)
    {
    case EOWPlayerClass::Vanguard: return FLinearColor(1.0f, 0.24f, 0.12f, 1.0f);
    case EOWPlayerClass::Phantom: return FLinearColor(0.62f, 0.30f, 1.0f, 1.0f);
    case EOWPlayerClass::Tactician: return FLinearColor(0.08f, 0.72f, 1.0f, 1.0f);
    case EOWPlayerClass::Survivor: return FLinearColor(0.12f, 0.92f, 0.56f, 1.0f);
    default: return AccentBlue;
    }
}

void UOWUpgradeMenuWidget::BuildLayout()
{
    if (!WidgetTree || WidgetTree->RootWidget) return;

    UScaleBox* ResponsiveRoot = WidgetTree->ConstructWidget<UScaleBox>(UScaleBox::StaticClass());
    ResponsiveRoot->SetStretch(EStretch::ScaleToFit);
    ResponsiveRoot->SetStretchDirection(EStretchDirection::Both);
    ResponsiveRoot->SetHorizontalAlignment(HAlign_Center);
    ResponsiveRoot->SetVerticalAlignment(VAlign_Center);
    WidgetTree->RootWidget = ResponsiveRoot;

    USizeBox* DesignCanvas = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
    DesignCanvas->SetWidthOverride(2560.0f);
    DesignCanvas->SetHeightOverride(1440.0f);
    ResponsiveRoot->SetContent(DesignCanvas);

    UBorder* Root = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
    Root->SetBrushColor(PanelColor);
    Root->SetPadding(FMargin(42.0f, 30.0f));
    DesignCanvas->SetContent(Root);

    UOverlay* RootOverlay = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass());
    Root->SetContent(RootOverlay);

    UVerticalBox* Column = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
    RootOverlay->AddChildToOverlay(Column);
    MainColumn = Column;

    UHorizontalBox* Header = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
    Column->AddChildToVerticalBox(Header);
    UTextBlock* Title = MakeText(TEXT("MIKE FATE  /  COMBAT EVOLUTION"), 30, AccentBlue);
    Header->AddChildToHorizontalBox(Title);
    UButton* Close = MakeButton(TEXT("CLOSE  [ESC]"));
    Close->OnClicked.AddLambda([this]() { CloseMenu(); });
    Header->AddChildToHorizontalBox(Close);

    Column->AddChildToVerticalBox(MakeText(TEXT("SPECIALIZATIONS  •  LEVEL  •  SKILL TREE"), 15, MutedText));
    Column->AddChildToVerticalBox(MakeText(TEXT("D-PAD / LEFT STICK: NAVIGATE     A / ENTER: SELECT     B / ESC: BACK"), 12, AccentGreen));

    LevelText = MakeText(TEXT("LEVEL 01"), 23, MainText);
    Column->AddChildToVerticalBox(LevelText);
    XPText = MakeText(TEXT("0 / 100 XP"), 14, MutedText);
    Column->AddChildToVerticalBox(XPText);
    XPProgress = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass());
    XPProgress->SetFillColorAndOpacity(AccentBlue);
    XPProgress->SetPercent(0.0f);
    Column->AddChildToVerticalBox(XPProgress);

    SkillPointsText = MakeText(TEXT("AVAILABLE SKILL POINTS: 0"), 17, AccentGreen);
    Column->AddChildToVerticalBox(SkillPointsText);

    UHorizontalBox* Classes = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
    Column->AddChildToVerticalBox(Classes);
    const EOWPlayerClass ClassOptions[] = { EOWPlayerClass::Vanguard, EOWPlayerClass::Phantom,
        EOWPlayerClass::Tactician, EOWPlayerClass::Survivor };
    for (EOWPlayerClass Class : ClassOptions)
    {
        UButton* Button = MakeButton(TEXT(""));
        Button->SetBackgroundColor(FLinearColor(0.018f, 0.055f, 0.095f, 1.0f));
        UVerticalBox* ClassFace = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
        UTextBlock* Emblem = MakeText(GetClassEmblem(Class).ToString(), 54, GetClassAccent(Class));
        Emblem->SetJustification(ETextJustify::Center);
        ClassFace->AddChildToVerticalBox(Emblem);
        UTextBlock* ClassTitle = MakeText(GetClassName(Class).ToString(), 19, MainText);
        ClassTitle->SetJustification(ETextJustify::Center);
        ClassFace->AddChildToVerticalBox(ClassTitle);
        UTextBlock* ClassTagline = MakeText(GetClassDescription(Class).ToString(), 12, MutedText);
        ClassTagline->SetJustification(ETextJustify::Center);
        ClassFace->AddChildToVerticalBox(ClassTagline);
        Button->SetContent(ClassFace);
        Button->OnClicked.AddLambda([this, Class]() { HandleSelectClass(Class); });
        UHorizontalBoxSlot* ClassSlot = Classes->AddChildToHorizontalBox(Button);
        ClassSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
        ClassButtons.Add(Button);
    }

    ClassStatusText = MakeText(TEXT("Select a specialization at a safehouse briefing station."), 14, MutedText);
    Column->AddChildToVerticalBox(ClassStatusText);
    ClassDescriptionText = MakeText(TEXT(""), 14, MainText);
    Column->AddChildToVerticalBox(ClassDescriptionText);

    UHorizontalBox* Slots = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
    Column->AddChildToVerticalBox(Slots);
    for (int32 Slot = 0; Slot < 4; ++Slot)
    {
        UButton* Button = MakeButton(FString::Printf(TEXT("SKILL SLOT %d"), Slot + 1));
        Button->OnClicked.AddLambda([this, Slot]() { HandleSelectSlot(Slot); });
        Slots->AddChildToHorizontalBox(Button);
        SlotButtons.Add(Button);
    }
    SelectedSlotText = MakeText(TEXT("Choose a skill slot to equip an unlocked active ability."), 14, AccentGreen);
    Column->AddChildToVerticalBox(SelectedSlotText);

    UScrollBox* Scroll = WidgetTree->ConstructWidget<UScrollBox>(UScrollBox::StaticClass());
    Scroll->SetScrollBarVisibility(ESlateVisibility::Visible);
    UVerticalBoxSlot* ScrollSlot = Column->AddChildToVerticalBox(Scroll);
    ScrollSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
    SkillList = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
    Scroll->AddChild(SkillList);

    LevelUpBanner = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
    LevelUpBanner->SetBrushColor(FLinearColor(0.008f, 0.055f, 0.10f, 0.96f));
    LevelUpBanner->SetPadding(FMargin(64.0f, 36.0f));
    LevelUpBanner->SetVisibility(ESlateVisibility::Collapsed);
    LevelUpBanner->SetRenderOpacity(0.0f);
    LevelUpBannerText = MakeText(TEXT("LEVEL UP"), 58, AccentGreen);
    LevelUpBannerText->SetJustification(ETextJustify::Center);
    LevelUpBanner->SetContent(LevelUpBannerText);
    UOverlaySlot* BannerSlot = RootOverlay->AddChildToOverlay(LevelUpBanner);
    BannerSlot->SetHorizontalAlignment(HAlign_Center);
    BannerSlot->SetVerticalAlignment(VAlign_Center);
}

void UOWUpgradeMenuWidget::PlayLevelUpPresentation(int32 NewLevel)
{
    if (LevelUpBanner && LevelUpBannerText)
    {
        LevelUpBannerText->SetText(FText::FromString(FString::Printf(TEXT("LEVEL %02d  •  NEW SKILL POINT"), NewLevel)));
        LevelUpBanner->SetVisibility(ESlateVisibility::Visible);
        LevelUpBanner->SetRenderOpacity(0.0f);
        LevelUpBanner->SetRenderScale(FVector2D(0.88f, 0.88f));
        LevelUpPresentationTime = 2.4f;
    }

    if (LevelUpSound)
        UGameplayStatics::PlaySound2D(this, LevelUpSound);

    if (LevelUpVFX)
    {
        if (APlayerController* PC = GetOwningPlayer())
        {
            if (APawn* OwnerPawn = PC->GetPawn())
            {
                UNiagaraFunctionLibrary::SpawnSystemAtLocation(
                    GetWorld(), LevelUpVFX, OwnerPawn->GetActorLocation(),
                    OwnerPawn->GetActorRotation(), FVector(1.0f), true, true,
                    ENCPoolMethod::AutoRelease, true);
            }
        }
    }
}

void UOWUpgradeMenuWidget::RefreshMenu()
{
    if (!Progression || !WidgetTree) return;
    if (!MainColumn) BuildLayout();
    if (!SkillList) return;

    const int32 Level = Progression->GetPlayerLevel();
    if (LastKnownLevel > 0 && Level > LastKnownLevel)
        PlayLevelUpPresentation(Level);
    LastKnownLevel = Level;

    const int32 XP = Progression->GetCurrentXP();
    const int32 Required = FMath::Max(1, Progression->GetXPToNextLevel());
    const int32 Points = Progression->GetAvailableSkillPoints();
    LevelText->SetText(FText::FromString(FString::Printf(TEXT("LEVEL %02d  /  30"), Level)));
    const bool bMaxLevel = Level >= 30;
    XPText->SetText(bMaxLevel ? FText::FromString(TEXT("MAX LEVEL REACHED"))
        : FText::FromString(FString::Printf(TEXT("%d / %d XP TO NEXT LEVEL"), XP, Required)));
    XPProgress->SetPercent(bMaxLevel ? 1.0f : FMath::Clamp(static_cast<float>(XP) / Required, 0.0f, 1.0f));
    SkillPointsText->SetText(FText::FromString(FString::Printf(TEXT("AVAILABLE SKILL POINTS: %d"), Points)));

    const bool bAtStation = Progression->IsClassSelectionAvailable();
    const EOWPlayerClass SelectedClass = Progression->GetSelectedClass();
    const EOWPlayerClass ClassOptions[] = { EOWPlayerClass::Vanguard, EOWPlayerClass::Phantom,
        EOWPlayerClass::Tactician, EOWPlayerClass::Survivor };
    for (int32 Index = 0; Index < ClassButtons.Num(); ++Index)
    {
        if (!ClassButtons[Index]) continue;
        ClassButtons[Index]->SetIsEnabled(bAtStation);
        ClassButtons[Index]->SetBackgroundColor(ClassOptions[Index] == SelectedClass
            ? FLinearColor(0.02f, 0.32f, 0.48f, 1.0f)
            : FLinearColor(0.015f, 0.16f, 0.29f, 1.0f));
    }
    ClassStatusText->SetText(FText::FromString(bAtStation
        ? FString::Printf(TEXT("CLASS CHANGE AVAILABLE  •  CURRENT: %s"), *GetClassName(Progression->GetSelectedClass()).ToString())
        : FString::Printf(TEXT("CURRENT CLASS: %s  •  CLASS CHANGES REQUIRE A SAFEHOUSE STATION"),
            *GetClassName(Progression->GetSelectedClass()).ToString())));
    ClassDescriptionText->SetText(GetClassDescription(Progression->GetSelectedClass()));

    const TArray<EOWPlayerSkill> CurrentSlots = Progression->GetEquippedSkillSlots();
    for (int32 Index = 0; Index < SlotButtons.Num(); ++Index)
    {
        if (!SlotButtons[Index]) continue;
        const EOWPlayerSkill EquippedSkill = CurrentSlots.IsValidIndex(Index) ? CurrentSlots[Index] : EOWPlayerSkill::None;
        SlotButtons[Index]->SetBackgroundColor(Index == SelectedSlot
            ? FLinearColor(0.02f, 0.32f, 0.48f, 1.0f) : FLinearColor(0.015f, 0.16f, 0.29f, 1.0f));
        if (UTextBlock* SlotLabel = Cast<UTextBlock>(SlotButtons[Index]->GetContent()))
            SlotLabel->SetText(FText::FromString(FString::Printf(TEXT("SLOT %d  •  %s"), Index + 1, *GetSkillName(EquippedSkill).ToString())));
    }
    if (SelectedSlotText)
    {
        const EOWPlayerSkill EquippedSkill = CurrentSlots.IsValidIndex(SelectedSlot) ? CurrentSlots[SelectedSlot] : EOWPlayerSkill::None;
        SelectedSlotText->SetText(FText::FromString(FString::Printf(TEXT("SELECTED SLOT %d  •  %s"), SelectedSlot + 1, *GetSkillName(EquippedSkill).ToString())));
    }

    SkillList->ClearChildren();
    SkillActionButtons.Reset();
    const EOWPlayerClass CurrentClass = Progression->GetSelectedClass();
    TArray<EOWPlayerSkill> ClassSkills;
    switch (CurrentClass)
    {
    case EOWPlayerClass::Vanguard: ClassSkills = { EOWPlayerSkill::KineticRush, EOWPlayerSkill::Groundbreaker }; break;
    case EOWPlayerClass::Phantom: ClassSkills = { EOWPlayerSkill::PhaseDodge, EOWPlayerSkill::ExecutionerFocus }; break;
    case EOWPlayerClass::Tactician: ClassSkills = { EOWPlayerSkill::Overdrive, EOWPlayerSkill::ShockwaveGrenade }; break;
    case EOWPlayerClass::Survivor: ClassSkills = { EOWPlayerSkill::AdrenalSurge, EOWPlayerSkill::IronWill }; break;
    }

    const TArray<EOWPlayerSkill> Unlocked = Progression->GetUnlockedSkills();
    const TArray<EOWPlayerSkill> Equipped = Progression->GetEquippedSkillSlots();
    if (!bHasUnlockBaseline)
    {
        PreviousUnlockedSkills = Unlocked;
        bHasUnlockBaseline = true;
    }
    else
    {
        for (EOWPlayerSkill Skill : Unlocked)
            if (!PreviousUnlockedSkills.Contains(Skill))
                RecentUnlockSkills.AddUnique(Skill);
        if (RecentUnlockSkills.Num() > 0)
            UnlockPulseTimeRemaining = 1.35f;
        PreviousUnlockedSkills = Unlocked;
    }
    SkillCards.Reset();
    SkillCardSkills.Reset();
    for (EOWPlayerSkill Skill : ClassSkills)
    {
        const bool bUnlocked = Unlocked.Contains(Skill);
        const bool bPassive = IsPassiveSkill(Skill);
        const bool bCanUnlock = Progression->CanUnlockSkill(Skill);
        const int32 NeededLevel = Progression->GetSkillRequiredLevel(Skill);

        UBorder* Card = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
        Card->SetBrushColor(CardColor);
        Card->SetPadding(FMargin(22.0f, 18.0f));
        UHorizontalBox* CardFace = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
        Card->SetContent(CardFace);
        UBorder* IconPlate = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
        IconPlate->SetBrushColor(FLinearColor(0.015f, 0.11f, 0.18f, 1.0f));
        IconPlate->SetPadding(FMargin(18.0f));
        UTextBlock* IconGlyph = MakeText(GetSkillEmblem(Skill).ToString(), 46, GetClassAccent(CurrentClass));
        IconGlyph->SetJustification(ETextJustify::Center);
        IconPlate->SetContent(IconGlyph);
        CardFace->AddChildToHorizontalBox(IconPlate);
        UVerticalBox* CardColumn = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
        CardFace->AddChildToHorizontalBox(CardColumn);
        CardColumn->AddChildToVerticalBox(MakeText(GetSkillName(Skill).ToString(), 22, GetClassAccent(CurrentClass)));
        CardColumn->AddChildToVerticalBox(MakeText(GetSkillDescription(Skill).ToString(), 16, MainText));
        SkillCards.Add(Card);
        SkillCardSkills.Add(Skill);

        FString State = bUnlocked ? (bPassive ? TEXT("UNLOCKED  •  PASSIVE ACTIVE") : TEXT("UNLOCKED  •  READY TO EQUIP"))
            : (Level < NeededLevel ? FString::Printf(TEXT("LOCKED  •  REQUIRES LEVEL %d"), NeededLevel)
                : FString::Printf(TEXT("COST: 1 SKILL POINT  •  %s"), bCanUnlock ? TEXT("AVAILABLE") : TEXT("NEED A SKILL POINT")));
        CardColumn->AddChildToVerticalBox(MakeText(State, 13, bUnlocked ? AccentGreen : MutedText));

        if (!bPassive)
        {
            const int32 TargetSlot = SelectedSlot;
            const bool bInSlot = Equipped.IsValidIndex(TargetSlot) && Equipped[TargetSlot] == Skill;
            const FString Action = bUnlocked
                ? (bInSlot ? FString::Printf(TEXT("EQUIPPED IN SLOT %d"), TargetSlot + 1)
                    : FString::Printf(TEXT("EQUIP IN SLOT %d"), TargetSlot + 1))
                : (bCanUnlock ? TEXT("UNLOCK SKILL") : TEXT("UNAVAILABLE"));
            UButton* ActionButton = MakeButton(Action);
            ActionButton->SetIsEnabled(bUnlocked || bCanUnlock);
            ActionButton->OnClicked.AddLambda([this, Skill]() { HandleSelectSkill(Skill); });
            CardColumn->AddChildToVerticalBox(ActionButton);
            SkillActionButtons.Add(ActionButton);
        }
        SkillList->AddChildToVerticalBox(Card);
    }
}

void UOWUpgradeMenuWidget::FocusFirstAvailableControl(APlayerController* PlayerController)
{
    if (!PlayerController) return;

    UButton* FocusTarget = nullptr;
    if (Progression && Progression->IsClassSelectionAvailable())
    {
        for (UButton* Button : ClassButtons)
        {
            if (Button && Button->GetIsEnabled())
            {
                FocusTarget = Button;
                break;
            }
        }
    }

    if (!FocusTarget)
    {
        for (UButton* Button : SlotButtons)
        {
            if (Button && Button->GetIsEnabled())
            {
                FocusTarget = Button;
                break;
            }
        }
    }

    if (!FocusTarget)
    {
        for (UButton* Button : SkillActionButtons)
        {
            if (Button && Button->GetIsEnabled())
            {
                FocusTarget = Button;
                break;
            }
        }
    }

    if (FocusTarget)
        FocusTarget->SetUserFocus(PlayerController);
    else
        SetUserFocus(PlayerController);
}

void UOWUpgradeMenuWidget::HandleSelectClass(EOWPlayerClass NewClass)
{
    if (!Progression) return;
    Progression->SelectClass(NewClass);
    RefreshMenu();
}

void UOWUpgradeMenuWidget::HandleSelectSlot(int32 Slot)
{
    SelectedSlot = FMath::Clamp(Slot, 0, 3);
    if (SelectedSlotText)
    {
        const TArray<EOWPlayerSkill> Equipped = Progression ? Progression->GetEquippedSkillSlots() : TArray<EOWPlayerSkill>();
        const EOWPlayerSkill Skill = Equipped.IsValidIndex(SelectedSlot) ? Equipped[SelectedSlot] : EOWPlayerSkill::None;
        SelectedSlotText->SetText(FText::FromString(FString::Printf(TEXT("SELECTED SLOT %d  •  %s"),
            SelectedSlot + 1, *GetSkillName(Skill).ToString())));
    }
    RefreshMenu();
}

void UOWUpgradeMenuWidget::HandleSelectSkill(EOWPlayerSkill Skill)
{
    if (!Progression) return;
    if (Progression->CanUnlockSkill(Skill))
        Progression->UnlockSkill(Skill);
    else if (Progression->GetUnlockedSkills().Contains(Skill) && !IsPassiveSkill(Skill))
        Progression->EquipSkill(Skill, SelectedSlot);
    RefreshMenu();
}

void UOWUpgradeMenuWidget::CloseMenu()
{
    if (APlayerController* PC = GetOwningPlayer())
    {
        PC->SetInputMode(FInputModeGameOnly());
        PC->bShowMouseCursor = false;
    }
    RemoveFromParent();
}
