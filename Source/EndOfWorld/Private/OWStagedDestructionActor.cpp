#include "OWStagedDestructionActor.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

AOWStagedDestructionActor::AOWStagedDestructionActor()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    IntactMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("IntactMesh"));
    IntactMesh->SetupAttachment(SceneRoot);
    IntactMesh->SetMobility(EComponentMobility::Movable);

    DamagedMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DamagedMesh"));
    DamagedMesh->SetupAttachment(SceneRoot);
    DamagedMesh->SetMobility(EComponentMobility::Movable);

    DestroyedMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DestroyedMesh"));
    DestroyedMesh->SetupAttachment(SceneRoot);
    DestroyedMesh->SetMobility(EComponentMobility::Movable);

    RefreshStagePresentation();
}

void AOWStagedDestructionActor::ApplyDestructionDamage(float Damage)
{
    if (CurrentStage == EOWDestructionStage::Destroyed || Damage <= 0.0f)
    {
        return;
    }

    AccumulatedDamage += Damage;
    while (AccumulatedDamage >= DamageToAdvanceStage && CurrentStage != EOWDestructionStage::Destroyed)
    {
        AccumulatedDamage -= DamageToAdvanceStage;
        const EOWDestructionStage NextStage = CurrentStage == EOWDestructionStage::Intact
            ? EOWDestructionStage::Damaged
            : EOWDestructionStage::Destroyed;
        SetDestructionStage(NextStage);
    }
}

void AOWStagedDestructionActor::SetDestructionStage(EOWDestructionStage NewStage)
{
    if (CurrentStage == NewStage)
    {
        return;
    }

    const EOWDestructionStage PreviousStage = CurrentStage;
    CurrentStage = NewStage;
    RefreshStagePresentation();

    OnDestructionStageChanged.Broadcast(PreviousStage, CurrentStage);
    ReceiveDestructionStageChanged(PreviousStage, CurrentStage);
}

void AOWStagedDestructionActor::ResetDestruction()
{
    AccumulatedDamage = 0.0f;
    SetDestructionStage(EOWDestructionStage::Intact);
}

void AOWStagedDestructionActor::RefreshStagePresentation()
{
    const bool bShowIntact = CurrentStage == EOWDestructionStage::Intact;
    const bool bShowDamaged = CurrentStage == EOWDestructionStage::Damaged;
    const bool bShowDestroyed = CurrentStage == EOWDestructionStage::Destroyed;

    if (IntactMesh)
    {
        IntactMesh->SetVisibility(bShowIntact, true);
        IntactMesh->SetCollisionEnabled(bShowIntact ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
    }

    if (DamagedMesh)
    {
        DamagedMesh->SetVisibility(bShowDamaged, true);
        DamagedMesh->SetCollisionEnabled(bShowDamaged ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
    }

    if (DestroyedMesh)
    {
        DestroyedMesh->SetVisibility(bShowDestroyed, true);
        DestroyedMesh->SetCollisionEnabled(bShowDestroyed ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
    }
}
