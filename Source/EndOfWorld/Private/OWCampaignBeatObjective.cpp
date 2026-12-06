#include "OWCampaignBeatObjective.h"

#include "Components/BoxComponent.h"
#include "OWCampaignDirector.h"
#include "OWEncounterDirector.h"
#include "OWPlayerCharacter.h"

AOWCampaignBeatObjective::AOWCampaignBeatObjective()
{
    PrimaryActorTick.bCanEverTick = false;
    PlayerStartVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("PlayerStartVolume"));
    SetRootComponent(PlayerStartVolume);
    PlayerStartVolume->SetBoxExtent(FVector(180.0f, 180.0f, 140.0f));
    PlayerStartVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    PlayerStartVolume->SetCollisionObjectType(ECC_WorldDynamic);
    PlayerStartVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    PlayerStartVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    PlayerStartVolume->SetGenerateOverlapEvents(true);
}

void AOWCampaignBeatObjective::BeginPlay()
{
    Super::BeginPlay();
    if (bStartOnPlayerOverlap && PlayerStartVolume)
    {
        PlayerStartVolume->OnComponentBeginOverlap.AddUniqueDynamic(
            this, &AOWCampaignBeatObjective::HandlePlayerOverlap);
    }
}

void AOWCampaignBeatObjective::HandlePlayerOverlap(UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    if (Cast<AOWPlayerCharacter>(OtherActor))
    {
        BeginObjective();
    }
}

bool AOWCampaignBeatObjective::ValidateConfiguration() const
{
    if (!IsValid(CampaignDirector) || RequiredChapterNumber < 1 ||
        RequiredChapterNumber > 10 || RequiredBeatId.IsNone())
    {
        return false;
    }

    TSet<const AActor*> UniqueTargets;
    for (const AActor* Target : RequiredDestroyedTargets)
    {
        if (!IsValid(Target) || UniqueTargets.Contains(Target))
        {
            return false;
        }
        UniqueTargets.Add(Target);
    }

    TSet<FName> UniqueActions;
    for (const FName ActionId : RequiredActionIds)
    {
        if (ActionId.IsNone() || UniqueActions.Contains(ActionId))
        {
            return false;
        }
        UniqueActions.Add(ActionId);
    }
    return true;
}

bool AOWCampaignBeatObjective::BeginObjective()
{
    if (bObjectiveActive || bObjectiveComplete || !ValidateConfiguration() ||
        CampaignDirector->GetCurrentChapterNumber() != RequiredChapterNumber ||
        CampaignDirector->GetCurrentBeatId() != RequiredBeatId)
    {
        OnObjectiveRejected(NAME_None);
        UE_LOG(LogTemp, Warning,
            TEXT("Campaign beat objective rejected: invalid configuration or out-of-order chapter/beat."));
        return false;
    }

    bObjectiveActive = true;
    for (AActor* Target : RequiredDestroyedTargets)
    {
        Target->OnDestroyed.AddUniqueDynamic(this, &AOWCampaignBeatObjective::HandleTargetDestroyed);
    }

    if (IsValid(RequiredEncounter))
    {
        RequiredEncounter->OnEncounterCompletedNative.AddUniqueDynamic(
            this, &AOWCampaignBeatObjective::HandleEncounterCompleted);
        if (!RequiredEncounter->IsEncounterActive() && !RequiredEncounter->StartEncounter())
        {
            RequiredEncounter->OnEncounterCompletedNative.RemoveDynamic(
                this, &AOWCampaignBeatObjective::HandleEncounterCompleted);
            for (AActor* Target : RequiredDestroyedTargets)
            {
                if (IsValid(Target))
                {
                    Target->OnDestroyed.RemoveDynamic(this, &AOWCampaignBeatObjective::HandleTargetDestroyed);
                }
            }
            bObjectiveActive = false;
            OnObjectiveRejected(FName(TEXT("EncounterStartFailed")));
            return false;
        }
        bEncounterComplete = false;
    }
    else
    {
        bEncounterComplete = true;
    }

    if (PlayerStartVolume)
    {
        PlayerStartVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }

    OnObjectiveBegan();
    OnObjectiveProgressChanged.Broadcast(GetRemainingRequirements());
    TryCompleteObjective();
    return true;
}

bool AOWCampaignBeatObjective::RegisterObjectiveAction(FName ActionId)
{
    if (!bObjectiveActive || bObjectiveComplete || ActionId.IsNone() ||
        !RequiredActionIds.Contains(ActionId) || RegisteredActionIds.Contains(ActionId))
    {
        return false;
    }

    RegisteredActionIds.Add(ActionId);
    const int32 Remaining = GetRemainingRequirements();
    OnObjectiveActionAccepted(ActionId, Remaining);
    OnObjectiveProgressChanged.Broadcast(Remaining);
    TryCompleteObjective();
    return true;
}

void AOWCampaignBeatObjective::HandleTargetDestroyed(AActor* DestroyedActor)
{
    if (!bObjectiveActive || bObjectiveComplete || !DestroyedActor ||
        !RequiredDestroyedTargets.Contains(DestroyedActor))
    {
        return;
    }
    DestroyedTargets.Add(DestroyedActor);
    OnObjectiveProgressChanged.Broadcast(GetRemainingRequirements());
    TryCompleteObjective();
}

void AOWCampaignBeatObjective::HandleEncounterCompleted()
{
    if (!bObjectiveActive || bObjectiveComplete)
    {
        return;
    }
    bEncounterComplete = true;
    OnObjectiveProgressChanged.Broadcast(GetRemainingRequirements());
    TryCompleteObjective();
}

int32 AOWCampaignBeatObjective::GetRemainingRequirements() const
{
    const int32 TargetRemaining = FMath::Max(0, RequiredDestroyedTargets.Num() - DestroyedTargets.Num());
    const int32 ActionRemaining = FMath::Max(0, RequiredActionIds.Num() - RegisteredActionIds.Num());
    return TargetRemaining + ActionRemaining + (bEncounterComplete ? 0 : 1);
}

void AOWCampaignBeatObjective::TryCompleteObjective()
{
    if (!bObjectiveActive || bObjectiveComplete || GetRemainingRequirements() != 0 ||
        !IsValid(CampaignDirector) ||
        CampaignDirector->GetCurrentChapterNumber() != RequiredChapterNumber ||
        CampaignDirector->GetCurrentBeatId() != RequiredBeatId)
    {
        return;
    }

    if (!CampaignDirector->CompleteCurrentBeat(RequiredBeatId))
    {
        OnObjectiveRejected(FName(TEXT("CampaignProgressionRejected")));
        return;
    }

    bObjectiveComplete = true;
    bObjectiveActive = false;
    if (PlayerStartVolume)
    {
        PlayerStartVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
    if (IsValid(RequiredEncounter))
    {
        RequiredEncounter->OnEncounterCompletedNative.RemoveDynamic(
            this, &AOWCampaignBeatObjective::HandleEncounterCompleted);
    }
    for (AActor* Target : RequiredDestroyedTargets)
    {
        if (IsValid(Target))
        {
            Target->OnDestroyed.RemoveDynamic(this, &AOWCampaignBeatObjective::HandleTargetDestroyed);
        }
    }
    OnObjectiveProgressChanged.Broadcast(0);
    OnObjectiveCompleted.Broadcast(RequiredBeatId);
}

