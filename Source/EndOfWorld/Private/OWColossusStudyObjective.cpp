#include "OWColossusStudyObjective.h"

#include "Components/BoxComponent.h"
#include "OWCampaignDirector.h"
#include "OWColossusBoss.h"
#include "OWColossusSupportEmitter.h"
#include "OWPlayerCharacter.h"

AOWColossusStudyObjective::AOWColossusStudyObjective()
{
    PrimaryActorTick.bCanEverTick = false;

    StudyStartVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("StudyStartVolume"));
    SetRootComponent(StudyStartVolume);
    StudyStartVolume->SetBoxExtent(FVector(550.0f, 550.0f, 240.0f));
    StudyStartVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    StudyStartVolume->SetCollisionObjectType(ECC_WorldDynamic);
    StudyStartVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    StudyStartVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    StudyStartVolume->SetGenerateOverlapEvents(true);
    StudyStartVolume->OnComponentBeginOverlap.AddDynamic(
        this, &AOWColossusStudyObjective::HandleStudyStartOverlap);

    SupportScanVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("SupportNetworkScanVolume"));
    SupportScanVolume->SetupAttachment(RootComponent);
    SupportScanVolume->SetRelativeLocation(FVector(900.0f, 0.0f, 0.0f));
    SupportScanVolume->SetBoxExtent(FVector(350.0f, 350.0f, 220.0f));
    SupportScanVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SupportScanVolume->SetCollisionObjectType(ECC_WorldDynamic);
    SupportScanVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    SupportScanVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    SupportScanVolume->SetGenerateOverlapEvents(true);
    SupportScanVolume->OnComponentBeginOverlap.AddDynamic(
        this, &AOWColossusStudyObjective::HandleSupportScanOverlap);
}

bool AOWColossusStudyObjective::IsCampaignBeatCurrent() const
{
    return IsValid(CampaignDirector) &&
        CampaignDirector->GetCurrentChapterNumber() == 2 &&
        CampaignDirector->GetCurrentBeatId() == RequiredBeatId &&
        RequiredBeatId == FName(TEXT("StudyTheBeast"));
}

bool AOWColossusStudyObjective::ValidateStudyConfiguration() const
{
    if (!IsValid(Colossus) || !IsValid(Mike) ||
        RequiredAttackPatternIds.IsEmpty() || RequiredSupportEmitters.IsEmpty())
    {
        return false;
    }

    TSet<FName> UniquePatterns;
    for (const FName PatternId : RequiredAttackPatternIds)
    {
        if (PatternId.IsNone() || UniquePatterns.Contains(PatternId))
        {
            return false;
        }
        UniquePatterns.Add(PatternId);
    }

    TSet<const AOWColossusSupportEmitter*> UniqueEmitters;
    for (const AOWColossusSupportEmitter* Emitter : RequiredSupportEmitters)
    {
        if (!IsValid(Emitter) || Emitter->IsDisabled() || UniqueEmitters.Contains(Emitter))
        {
            return false;
        }
        UniqueEmitters.Add(Emitter);
    }
    return true;
}

bool AOWColossusStudyObjective::BeginStudy()
{
    if (bStudyStarted || bComplete || !IsCampaignBeatCurrent() ||
        !ValidateStudyConfiguration() || !Colossus->IsEncounterActive() ||
        Colossus->IsDefeated() || Mike->IsDowned() || Mike->IsKilled())
    {
        return false;
    }

    bStudyStarted = true;
    StudyStartVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SupportScanVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Colossus->OnColossusAttackTelegraphNative.AddUniqueDynamic(
        this, &AOWColossusStudyObjective::HandleAttackTelegraph);
    return true;
}

bool AOWColossusStudyObjective::ScanSupportNetwork()
{
    if (!bStudyStarted || bComplete || bSupportNetworkScanned ||
        !IsCampaignBeatCurrent() || !IsValid(Mike) || Mike->IsDowned() || Mike->IsKilled())
    {
        return false;
    }

    for (const AOWColossusSupportEmitter* Emitter : RequiredSupportEmitters)
    {
        if (!IsValid(Emitter) || Emitter->IsDisabled())
        {
            return false;
        }
    }

    bSupportNetworkScanned = true;
    SupportScanVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    PresentSupportNetworkScan(RequiredSupportEmitters.Num());
    OnSupportNetworkIdentified.Broadcast(RequiredSupportEmitters.Num(), RequiredSupportEmitters.Num());
    TryCompleteStudy();
    return true;
}

void AOWColossusStudyObjective::HandleStudyStartOverlap(
    UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult)
{
    AOWPlayerCharacter* OverlappingMike = Cast<AOWPlayerCharacter>(OtherActor);
    if (!OverlappingMike)
    {
        return;
    }
    if (!IsValid(Mike))
    {
        Mike = OverlappingMike;
    }
    BeginStudy();
}

void AOWColossusStudyObjective::HandleSupportScanOverlap(
    UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (Cast<AOWPlayerCharacter>(OtherActor))
    {
        ScanSupportNetwork();
    }
}

void AOWColossusStudyObjective::HandleAttackTelegraph(FName AttackId, float TelegraphSeconds)
{
    if (!bStudyStarted || bComplete || !IsCampaignBeatCurrent() || AttackId.IsNone() ||
        !RequiredAttackPatternIds.Contains(AttackId))
    {
        return;
    }

    const int32 PreviousCount = ObservedAttackPatternIds.Num();
    ObservedAttackPatternIds.Add(AttackId);
    if (ObservedAttackPatternIds.Num() == PreviousCount)
    {
        return;
    }

    PresentAttackPatternAnalysis(AttackId, ObservedAttackPatternIds.Num(), RequiredAttackPatternIds.Num());
    OnAttackPatternObserved.Broadcast(ObservedAttackPatternIds.Num(), RequiredAttackPatternIds.Num());
    TryCompleteStudy();
}

void AOWColossusStudyObjective::TryCompleteStudy()
{
    if (bComplete || !bStudyStarted || !bSupportNetworkScanned ||
        ObservedAttackPatternIds.Num() != RequiredAttackPatternIds.Num() ||
        !IsCampaignBeatCurrent() || !IsValid(Mike) || Mike->IsDowned() || Mike->IsKilled())
    {
        return;
    }

    if (!CampaignDirector->CompleteCurrentBeat(RequiredBeatId))
    {
        return;
    }

    bComplete = true;
    StudyStartVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SupportScanVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    OnStudyCompleted.Broadcast();
}
