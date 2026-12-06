#include "OWSupremeAerialEnemy.h"

#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "OWPlayerCharacter.h"
#include "TimerManager.h"

AOWSupremeAerialEnemy::AOWSupremeAerialEnemy()
{
    PrimaryActorTick.bCanEverTick = false;
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    GetCharacterMovement()->SetMovementMode(MOVE_Flying);
    GetCharacterMovement()->GravityScale = 0.0f;
    GetCharacterMovement()->MaxFlySpeed = FlightSpeed;
    GetCharacterMovement()->BrakingDecelerationFlying = 420.0f;
    GetCharacterMovement()->AirControl = 1.0f;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    bUseControllerRotationYaw = false;
}

void AOWSupremeAerialEnemy::BeginPlay()
{
    Super::BeginPlay();

    switch (EnemyType)
    {
    case EOWSupremeAerialEnemyType::ScoutDrone:
        FlightSpeed = 780.0f;
        PreferredAltitude = 1150.0f;
        OrbitRadius = 1350.0f;
        MaxHealth = 100.0f;
        AttackDamage = 9.0f;
        AttackWindup = 0.55f;
        AttackCooldown = 1.0f;
        break;
    case EOWSupremeAerialEnemyType::Interceptor:
        FlightSpeed = 980.0f;
        PreferredAltitude = 650.0f;
        OrbitRadius = 850.0f;
        MaxHealth = 145.0f;
        AttackDamage = 18.0f;
        AttackWindup = 0.8f;
        AttackCooldown = 1.8f;
        break;
    case EOWSupremeAerialEnemyType::Striker:
        FlightSpeed = 820.0f;
        PreferredAltitude = 420.0f;
        OrbitRadius = 620.0f;
        MaxHealth = 210.0f;
        AttackDamage = 32.0f;
        AttackWindup = 1.15f;
        AttackCooldown = 2.6f;
        break;
    case EOWSupremeAerialEnemyType::Bomber:
        FlightSpeed = 430.0f;
        PreferredAltitude = 1050.0f;
        OrbitRadius = 1150.0f;
        MaxHealth = 420.0f;
        AttackDamage = 48.0f;
        AttackRange = 2300.0f;
        AttackWindup = 1.9f;
        AttackCooldown = 4.0f;
        break;
    case EOWSupremeAerialEnemyType::Gunship:
        FlightSpeed = 300.0f;
        PreferredAltitude = 1450.0f;
        OrbitRadius = 1750.0f;
        MaxHealth = 1250.0f;
        AttackDamage = 58.0f;
        AttackRange = 3000.0f;
        AttackWindup = 2.2f;
        AttackCooldown = 4.2f;
        break;
    default:
        break;
    }

    CurrentHealth = MaxHealth;
    GetCharacterMovement()->MaxFlySpeed = FlightSpeed;
    OrbitDirection = (GetUniqueID() % 2 == 0) ? 1.0f : -1.0f;
    CurrentAltitude = GetActorLocation().Z;
    GetCharacterMovement()->SetMovementMode(MOVE_Flying);
    OnFlightModeStarted();
    GetWorldTimerManager().SetTimer(FlightTimer, this,
        &AOWSupremeAerialEnemy::UpdateFlightBehavior, 0.2f, true);
}

float AOWSupremeAerialEnemy::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    const float AppliedDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    if (bDefeated || AppliedDamage <= 0.0f) return 0.0f;

    CurrentHealth = FMath::Max(0.0f, CurrentHealth - AppliedDamage);
    OnAerialEnemyDamaged(AppliedDamage);
    if (CurrentHealth <= 0.0f)
    {
        bDefeated = true;
        GetWorldTimerManager().ClearTimer(FlightTimer);
        GetWorldTimerManager().ClearTimer(AttackTimer);
        GetWorldTimerManager().ClearTimer(AttackWindupTimer);
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
        GetCharacterMovement()->StopMovementImmediately();
        GetCharacterMovement()->DisableMovement();
        GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        OnAerialEnemyDefeated();
        OnAerialEnemyDefeatedNative.Broadcast(this);
        SetLifeSpan(5.0f);
    }
    return AppliedDamage;
}

FVector AOWSupremeAerialEnemy::GetDesiredOrbitLocation(const AActor* Player) const
{
    const FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
    const FVector Horizontal = ToPlayer.GetSafeNormal2D();
    const FVector Radial = Horizontal.RotateAngleAxis(OrbitDirection * 75.0f, FVector::UpVector);
    const FVector Center(Player->GetActorLocation().X, Player->GetActorLocation().Y,
        Player->GetActorLocation().Z + PreferredAltitude);
    return Center - Radial * OrbitRadius;
}

void AOWSupremeAerialEnemy::MoveInAir(const FVector& DesiredLocation)
{
    FVector Offset = DesiredLocation - GetActorLocation();
    const float Distance = Offset.Size();
    if (Distance <= MovementDeadZone)
    {
        GetCharacterMovement()->StopMovementImmediately();
        return;
    }

    const FVector Direction = Offset.GetSafeNormal();
    AddMovementInput(Direction, FMath::Clamp(Distance / 700.0f, 0.2f, 1.0f) * MovementAcceleration);
}

bool AOWSupremeAerialEnemy::HasClearLineToPlayer(const AActor* Player) const
{
    if (!IsValid(Player) || !GetWorld()) return false;
    const FVector Start = GetActorLocation();
    const FVector End = Player->GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(SupremeAerialAttackLOS), true, this);
    Params.AddIgnoredActor(this);
    return GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params)
        && Hit.GetActor() == Player;
}

void AOWSupremeAerialEnemy::UpdateFlightBehavior()
{
    if (bDefeated || bAttackPending || !GetController()) return;
    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(
        UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!IsValid(Player) || Player->IsDowned() || Player->IsKilled()) return;

    const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
    if (Distance > DetectionRange)
    {
        GetCharacterMovement()->StopMovementImmediately();
        return;
    }

    const FVector Desired = GetDesiredOrbitLocation(Player);
    MoveInAir(Desired);
    CurrentAltitude = GetActorLocation().Z - Player->GetActorLocation().Z;
    OnFlightModeChanged(CurrentAltitude, GetVelocity().Size());

    const float HorizontalDistance = FVector::Dist2D(GetActorLocation(), Player->GetActorLocation());
    if (HorizontalDistance <= AttackRange && HasClearLineToPlayer(Player))
        TryAerialAttack();
}

void AOWSupremeAerialEnemy::TryAerialAttack()
{
    if (!bCanAttack || bAttackPending || bDefeated) return;
    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(
        UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!IsValid(Player) || Player->IsDowned() || Player->IsKilled() ||
        !HasClearLineToPlayer(Player)) return;

    const float Distance = FVector::Dist2D(GetActorLocation(), Player->GetActorLocation());
    if (Distance > AttackRange) return;

    const FVector Direction = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal();
    SetActorRotation(FRotationMatrix::MakeFromX(Direction).Rotator());
    bCanAttack = false;
    bAttackPending = true;
    OnAerialAttackTelegraph();
    GetWorldTimerManager().SetTimer(AttackWindupTimer, this,
        &AOWSupremeAerialEnemy::ResolveAerialAttack, FMath::Max(0.2f, AttackWindup), false);
}

void AOWSupremeAerialEnemy::ResolveAerialAttack()
{
    bAttackPending = false;
    AOWPlayerCharacter* Player = Cast<AOWPlayerCharacter>(
        UGameplayStatics::GetPlayerCharacter(this, 0));
    bool bHit = false;
    if (IsValid(Player) && !Player->IsDowned() && !Player->IsKilled() &&
        HasClearLineToPlayer(Player) &&
        FVector::Dist2D(GetActorLocation(), Player->GetActorLocation()) <= AttackRange)
    {
        UGameplayStatics::ApplyDamage(Player, AttackDamage, GetController(), this,
            UDamageType::StaticClass());
        bHit = true;
    }
    OnAerialAttackResolved(bHit);
    GetWorldTimerManager().SetTimer(AttackTimer, this,
        &AOWSupremeAerialEnemy::ResetAerialAttack, FMath::Max(0.1f, AttackCooldown), false);
}

void AOWSupremeAerialEnemy::ResetAerialAttack()
{
    bCanAttack = true;
}
