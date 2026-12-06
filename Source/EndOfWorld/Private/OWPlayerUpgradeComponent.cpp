#include "OWPlayerUpgradeComponent.h"

#include "OWPlayerCharacter.h"
#include "OWSupremeInfantry.h"
#include "OWAlienCreature.h"
#include "OWSupremeWarMachine.h"
#include "OWSupremeAerialEnemy.h"
#include "OWInvasionCarrierBoss.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "CollisionShape.h"
#include "Engine/OverlapResult.h"
#include "GameFramework/Actor.h"
#include "GameFramework/DamageType.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

UOWPlayerUpgradeComponent::UOWPlayerUpgradeComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    EquippedSkillSlots.Init(EOWPlayerSkill::None, 4);
}

void UOWPlayerUpgradeComponent::BeginPlay()
{
    Super::BeginPlay();
    OnProgressionChanged(PlayerLevel, CurrentXP, XPToNextLevel, AvailableSkillPoints);
}

int32 UOWPlayerUpgradeComponent::GetXPRequirementForLevel(int32 Level) const
{
    return 100 + FMath::Max(0, Level - 1) * 75;
}

int32 UOWPlayerUpgradeComponent::AwardExperience(int32 Amount, FName Reason)
{
    if (Amount <= 0 || PlayerLevel >= 30) return 0;
    int32 Remaining = Amount;
    int32 LevelsGained = 0;
    while (Remaining > 0 && PlayerLevel < 30)
    {
        const int32 Needed = FMath::Max(1, XPToNextLevel - CurrentXP);
        const int32 Applied = FMath::Min(Remaining, Needed);
        CurrentXP += Applied;
        Remaining -= Applied;
        if (CurrentXP >= XPToNextLevel)
        {
            CurrentXP -= XPToNextLevel;
            ++PlayerLevel;
            ++AvailableSkillPoints;
            ++LevelsGained;
            XPToNextLevel = GetXPRequirementForLevel(PlayerLevel);
        }
    }
    OnExperienceAwarded(Amount, Reason, CurrentXP);
    OnProgressionChanged(PlayerLevel, CurrentXP, XPToNextLevel, AvailableSkillPoints);
    return LevelsGained;
}

bool UOWPlayerUpgradeComponent::SelectClass(EOWPlayerClass NewClass)
{
    if (!bClassSelectionAvailable || SelectedClass == NewClass) return false;
    SelectedClass = NewClass;
    for (EOWPlayerSkill& EquippedSkill : EquippedSkillSlots)
        if (EquippedSkill != EOWPlayerSkill::None && !IsSkillAvailableForClass(EquippedSkill))
            EquippedSkill = EOWPlayerSkill::None;
    OnClassChanged(SelectedClass);
    return true;
}

void UOWPlayerUpgradeComponent::SetClassSelectionAvailable(bool bAvailable)
{
    bClassSelectionAvailable = bAvailable;
}

int32 UOWPlayerUpgradeComponent::GetSkillRequiredLevel(EOWPlayerSkill Skill) const
{
    switch (Skill)
    {
    case EOWPlayerSkill::KineticRush:
    case EOWPlayerSkill::PhaseDodge:
    case EOWPlayerSkill::Overdrive:
    case EOWPlayerSkill::AdrenalSurge: return 2;
    case EOWPlayerSkill::Groundbreaker:
    case EOWPlayerSkill::ExecutionerFocus:
    case EOWPlayerSkill::ShockwaveGrenade:
    case EOWPlayerSkill::IronWill: return 5;
    default: return 99;
    }
}

bool UOWPlayerUpgradeComponent::IsSkillAvailableForClass(EOWPlayerSkill Skill) const
{
    switch (Skill)
    {
    case EOWPlayerSkill::KineticRush:
    case EOWPlayerSkill::Groundbreaker:
        return SelectedClass == EOWPlayerClass::Vanguard;
    case EOWPlayerSkill::PhaseDodge:
    case EOWPlayerSkill::ExecutionerFocus:
        return SelectedClass == EOWPlayerClass::Phantom;
    case EOWPlayerSkill::Overdrive:
    case EOWPlayerSkill::ShockwaveGrenade:
        return SelectedClass == EOWPlayerClass::Tactician;
    case EOWPlayerSkill::AdrenalSurge:
    case EOWPlayerSkill::IronWill:
        return SelectedClass == EOWPlayerClass::Survivor;
    default:
        return false;
    }
}

bool UOWPlayerUpgradeComponent::CanUnlockSkill(EOWPlayerSkill Skill) const
{
    return Skill != EOWPlayerSkill::None && IsSkillAvailableForClass(Skill) &&
        PlayerLevel >= GetSkillRequiredLevel(Skill) && AvailableSkillPoints > 0 &&
        !UnlockedSkills.Contains(Skill);
}

bool UOWPlayerUpgradeComponent::UnlockSkill(EOWPlayerSkill Skill)
{
    if (!CanUnlockSkill(Skill))
    {
        return false;
    }
    --AvailableSkillPoints;
    UnlockedSkills.Add(Skill);
    OnSkillUnlocked(Skill);
    OnProgressionChanged(PlayerLevel, CurrentXP, XPToNextLevel, AvailableSkillPoints);
    return true;
}

bool UOWPlayerUpgradeComponent::EquipSkill(EOWPlayerSkill Skill, int32 Slot)
{
    if (Slot < 0 || Slot >= 4) return false;
    if (Skill != EOWPlayerSkill::None && (!UnlockedSkills.Contains(Skill) || !IsSkillAvailableForClass(Skill))) return false;
    for (int32 Index = 0; Index < EquippedSkillSlots.Num(); ++Index)
        if (Index != Slot && EquippedSkillSlots[Index] == Skill && Skill != EOWPlayerSkill::None)
            EquippedSkillSlots[Index] = EOWPlayerSkill::None;
    EquippedSkillSlots[Slot] = Skill;
    return true;
}

float UOWPlayerUpgradeComponent::GetSkillCooldown(EOWPlayerSkill Skill) const
{
    switch (Skill)
    {
    case EOWPlayerSkill::KineticRush: return 12.0f;
    case EOWPlayerSkill::Groundbreaker: return 18.0f;
    case EOWPlayerSkill::PhaseDodge: return 16.0f;
    case EOWPlayerSkill::Overdrive: return 25.0f;
    case EOWPlayerSkill::ShockwaveGrenade: return 14.0f;
    case EOWPlayerSkill::AdrenalSurge: return 30.0f;
    default: return 0.0f;
    }
}

bool UOWPlayerUpgradeComponent::IsSkillOnCooldown(EOWPlayerSkill Skill) const
{
    const float* ReadyTime = SkillCooldowns.Find(Skill);
    return ReadyTime && GetWorld() && GetWorld()->GetTimeSeconds() < *ReadyTime;
}

void UOWPlayerUpgradeComponent::StartSkillCooldown(EOWPlayerSkill Skill)
{
    const float Cooldown = GetSkillCooldown(Skill);
    if (Cooldown > 0.0f && GetWorld())
    {
        SkillCooldowns.Add(Skill, GetWorld()->GetTimeSeconds() + Cooldown);
        OnSkillCooldownStarted(Skill, Cooldown);
    }
}

bool UOWPlayerUpgradeComponent::ActivateEquippedSkill(int32 Slot)
{
    if (Slot < 0 || Slot >= EquippedSkillSlots.Num() || !GetOwner()) return false;
    const EOWPlayerSkill Skill = EquippedSkillSlots[Slot];
    if (Skill == EOWPlayerSkill::None || !UnlockedSkills.Contains(Skill) ||
        !IsSkillAvailableForClass(Skill) || IsSkillOnCooldown(Skill))
        return false;

    AOWPlayerCharacter* Mike = Cast<AOWPlayerCharacter>(GetOwner());
    if (!IsValid(Mike) || Mike->IsDowned() || Mike->IsKilled()) return false;

    switch (Skill)
    {
    case EOWPlayerSkill::KineticRush: ActivateKineticRush(); break;
    case EOWPlayerSkill::Groundbreaker: ActivateGroundbreaker(); break;
    case EOWPlayerSkill::PhaseDodge: ActivatePhaseDodge(); break;
    case EOWPlayerSkill::ExecutionerFocus:
        OnSkillActivated(Skill);
        return true; // Passive: raises the Nuke Thermal execution health threshold.
    case EOWPlayerSkill::Overdrive: ActivateOverdrive(); break;
    case EOWPlayerSkill::ShockwaveGrenade: ActivateShockwaveGrenade(); break;
    case EOWPlayerSkill::AdrenalSurge: ActivateAdrenalSurge(); break;
    case EOWPlayerSkill::IronWill:
        OnSkillActivated(Skill);
        return true; // Passive: reduces incoming damage.
    default: return false;
    }
    OnSkillActivated(Skill);
    StartSkillCooldown(Skill);
    return true;
}

bool UOWPlayerUpgradeComponent::IsHostileTarget(const AActor* Target) const
{
    return IsValid(Target) && (Target->ActorHasTag(FName(TEXT("Hostile"))) ||
        Target->IsA(AOWSupremeInfantry::StaticClass()) ||
        Target->IsA(AOWAlienCreature::StaticClass()) ||
        Target->IsA(AOWSupremeWarMachine::StaticClass()) ||
        Target->IsA(AOWSupremeAerialEnemy::StaticClass()) ||
        Target->IsA(AOWInvasionCarrierBoss::StaticClass()));
}

void UOWPlayerUpgradeComponent::ApplyRadialDamage(float Damage, float Radius)
{
    AActor* Owner = GetOwner();
    if (!IsValid(Owner) || !GetWorld() || Damage <= 0.0f || Radius <= 0.0f) return;

    FCollisionObjectQueryParams ObjectTypes;
    ObjectTypes.AddObjectTypesToQuery(ECC_Pawn);
    ObjectTypes.AddObjectTypesToQuery(ECC_WorldDynamic);
    TArray<FOverlapResult> Overlaps;
    const FVector Origin = Owner->GetActorLocation() + FVector(0.0f, 0.0f, 40.0f);
    GetWorld()->OverlapMultiByObjectType(Overlaps, Origin, FQuat::Identity,
        ObjectTypes, FCollisionShape::MakeSphere(Radius));

    TSet<AActor*> DamagedActors;
    for (const FOverlapResult& Overlap : Overlaps)
    {
        AActor* Target = Overlap.GetActor();
        if (!IsHostileTarget(Target) || DamagedActors.Contains(Target)) continue;

        FHitResult VisibilityHit;
        FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(OWUpgradeRadialLOS), true, Owner);
        const FVector TargetPoint = Target->GetActorLocation() + FVector(0.0f, 0.0f, 40.0f);
        const bool bBlocked = GetWorld()->LineTraceSingleByChannel(
            VisibilityHit, Origin, TargetPoint, ECC_Visibility, TraceParams);
        if (bBlocked && VisibilityHit.GetActor() != Target) continue;

        DamagedActors.Add(Target);
        UGameplayStatics::ApplyDamage(Target, Damage, Owner->GetInstigatorController(),
            Owner, UDamageType::StaticClass());
    }
}

void UOWPlayerUpgradeComponent::ActivateKineticRush()
{
    AOWPlayerCharacter* Mike = Cast<AOWPlayerCharacter>(GetOwner());
    if (!IsValid(Mike) || !GetWorld()) return;
    const FVector Start = Mike->GetActorLocation();
    const FVector Direction = Mike->GetActorForwardVector();
    const FVector End = Start + Direction * KineticRushDistance;
    TArray<FHitResult> Hits;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(OWKineticRush), false, Mike);
    Params.AddIgnoredActor(Mike);
    GetWorld()->SweepMultiByChannel(Hits, Start, End, FQuat::Identity,
        ECC_Pawn, FCollisionShape::MakeSphere(115.0f), Params);
    TSet<AActor*> Damaged;
    for (const FHitResult& Hit : Hits)
    {
        AActor* Target = Hit.GetActor();
        if (!IsHostileTarget(Target) || Damaged.Contains(Target)) continue;

        FHitResult VisibilityHit;
        FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(OWKineticRushLOS), true, Mike);
        const FVector TargetPoint = Target->GetActorLocation() + FVector(0.0f, 0.0f, 40.0f);
        const bool bBlocked = GetWorld()->LineTraceSingleByChannel(
            VisibilityHit, Start + FVector(0.0f, 0.0f, 40.0f), TargetPoint,
            ECC_Visibility, TraceParams);
        if (bBlocked && VisibilityHit.GetActor() != Target) continue;

        Damaged.Add(Target);
        UGameplayStatics::ApplyDamage(Target, KineticRushDamage,
            Mike->GetController(), Mike, UDamageType::StaticClass());
    }
    Mike->LaunchCharacter(Direction * 1150.0f + FVector(0,0,120.0f), true, true);
}

void UOWPlayerUpgradeComponent::ActivateGroundbreaker()
{
    ApplyRadialDamage(GroundbreakerDamage, GroundbreakerRadius);
}

void UOWPlayerUpgradeComponent::ActivatePhaseDodge()
{
    bPhaseProtected = true;
    GetWorld()->GetTimerManager().ClearTimer(PhaseTimerHandle);
    GetWorld()->GetTimerManager().SetTimer(PhaseTimerHandle, this,
        &UOWPlayerUpgradeComponent::EndPhaseProtection, PhaseDuration, false);
}

void UOWPlayerUpgradeComponent::ActivateOverdrive()
{
    bOverdriveActive = true;
    GetWorld()->GetTimerManager().ClearTimer(OverdriveTimerHandle);
    GetWorld()->GetTimerManager().SetTimer(OverdriveTimerHandle, this,
        &UOWPlayerUpgradeComponent::EndOverdrive, OverdriveDuration, false);
}

void UOWPlayerUpgradeComponent::ActivateShockwaveGrenade()
{
    ApplyRadialDamage(ShockwaveDamage, ShockwaveRadius);
}

void UOWPlayerUpgradeComponent::ActivateAdrenalSurge()
{
    if (AOWPlayerCharacter* Mike = Cast<AOWPlayerCharacter>(GetOwner()))
        Mike->HealFromUpgrade(AdrenalHealAmount);
}

void UOWPlayerUpgradeComponent::EndPhaseProtection() { bPhaseProtected = false; }
void UOWPlayerUpgradeComponent::EndOverdrive() { bOverdriveActive = false; }

void UOWPlayerUpgradeComponent::RestoreProgress(int32 SavedLevel, int32 SavedXP,
    int32 SavedSkillPoints, EOWPlayerClass SavedClass, const TArray<EOWPlayerSkill>& SavedSkills,
    const TArray<EOWPlayerSkill>& SavedEquippedSkills)
{
    PlayerLevel = FMath::Clamp(SavedLevel, 1, 30);
    XPToNextLevel = GetXPRequirementForLevel(PlayerLevel);
    CurrentXP = FMath::Clamp(SavedXP, 0, XPToNextLevel - 1);
    AvailableSkillPoints = FMath::Max(0, SavedSkillPoints);
    SelectedClass = SavedClass;
    UnlockedSkills = SavedSkills;
    EquippedSkillSlots = SavedEquippedSkills;
    EquippedSkillSlots.SetNum(4);
    OnProgressionChanged(PlayerLevel, CurrentXP, XPToNextLevel, AvailableSkillPoints);
    OnClassChanged(SelectedClass);
}
