#include "OWColossusFirstSightObjective.h"

#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "OWCampaignDirector.h"
#include "OWColossusBoss.h"
#include "OWPlayerCharacter.h"
#include "TimerManager.h"

AOWColossusFirstSightObjective::AOWColossusFirstSightObjective()
{
    PrimaryActorTick.bCanEverTick = false;

    StartVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("FirstSightStartVolume"));
    SetRootComponent(StartVolume);
    StartVolume->SetBoxExtent(FVector(700.0f, 900.0f, 300.0f));
    StartVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    StartVolume->SetCollisionObjectType(ECC_WorldDynamic);
    StartVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    StartVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    StartVolume->SetGenerateOverlapEvents(true);
    StartVolume->OnComponentBeginOverlap.AddDynamic(
        this, &AOWColossusFirstSightObjective::HandleStartVolumeOverlap);
}

bool AOWColossusFirstSightObjective::BeginFirstSight()
{
    if (bFirstSightComplete || bSurvivalActive ||
        !IsValid(CampaignDirector) || !IsValid(Colossus) || !IsValid(Mike) ||
        CampaignDirector->GetCurrentChapterNumber() != 2 ||
        CampaignDirector->GetCurrentBeatId() != RequiredBeatId ||
        RequiredBeatId != FName(TEXT("FirstSight")) ||
        Mike->IsDowned() || Mike->IsKilled() || Colossus->IsDefeated())
    {
        return false;
    }

    if (!Colossus->IsEncounterActive() && !Colossus->StartEncounter())
    {
        return false;
    }

    if (!bRevealPlayed)
    {
        bRevealPlayed = true;
        PlayColossusRevealSequence();
        OnColossusRevealStarted.Broadcast();
    }

    SurvivalElapsedSeconds = 0.0f;
    bSurvivalActive = true;
    OnSurvivalStarted.Broadcast();

    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().SetTimer(
            SurvivalTimerHandle, this, &AOWColossusFirstSightObjective::PollSurvival,
            FMath::Max(0.05f, SurvivalPollInterval), true);
        return true;
    }

    bSurvivalActive = false;
    return false;
}

void AOWColossusFirstSightObjective::HandleStartVolumeOverlap(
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
    BeginFirstSight();
}

void AOWColossusFirstSightObjective::PollSurvival()
{
    if (!bSurvivalActive)
    {
        return;
    }

    if (!IsValid(Mike) || Mike->IsDowned() || Mike->IsKilled() ||
        !IsValid(Colossus) || Colossus->IsDefeated() ||
        !Colossus->IsEncounterActive() ||
        !IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != 2 ||
        CampaignDirector->GetCurrentBeatId() != RequiredBeatId)
    {
        FailSurvival();
        return;
    }

    SurvivalElapsedSeconds += FMath::Max(0.05f, SurvivalPollInterval);
    if (SurvivalElapsedSeconds >= FMath::Max(1.0f, RequiredSurvivalSeconds))
    {
        CompleteFirstSight();
    }
}

void AOWColossusFirstSightObjective::FailSurvival()
{
    if (!bSurvivalActive)
    {
        return;
    }

    bSurvivalActive = false;
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(SurvivalTimerHandle);
    }

    PresentSurvivalFailure();
    OnSurvivalFailed.Broadcast();
}

void AOWColossusFirstSightObjective::CompleteFirstSight()
{
    if (!bSurvivalActive || !IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != 2 ||
        CampaignDirector->GetCurrentBeatId() != RequiredBeatId ||
        !CampaignDirector->CompleteCurrentBeat(RequiredBeatId))
    {
        FailSurvival();
        return;
    }

    bSurvivalActive = false;
    bFirstSightComplete = true;
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(SurvivalTimerHandle);
    }

    StartVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    OnFirstSightCompleted.Broadcast();
}
