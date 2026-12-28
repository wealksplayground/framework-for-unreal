// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Pooling/WPShootingRange.h"
#include "Components/ArrowComponent.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Pooling/WPObjectPoolSubsystem.h"
#include "TimerManager.h"

AWPPooledProjectile::AWPPooledProjectile()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));

	Movement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movement"));
	Movement->InitialSpeed = 1600.0f;
	Movement->MaxSpeed = 1600.0f;
	Movement->ProjectileGravityScale = 0.0f;
}

void AWPPooledProjectile::OnAcquiredFromPool_Implementation()
{
	// The pool stops the movement, so each shot has to start it again.
	Movement->Velocity = GetActorForwardVector() * Movement->InitialSpeed;
	Movement->UpdateComponentVelocity();
	GetWorldTimerManager().SetTimer(LifetimeTimer, this, &AWPPooledProjectile::Finish, Lifetime);
}

void AWPPooledProjectile::OnReleasedToPool_Implementation()
{
	GetWorldTimerManager().ClearTimer(LifetimeTimer);
}

void AWPPooledProjectile::Finish()
{
	GetWorld()->GetSubsystem<UWPObjectPoolSubsystem>()->Release(this);
}

AWPProjectileCannon::AWPProjectileCannon()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));

	Muzzle = CreateDefaultSubobject<UArrowComponent>(TEXT("Muzzle"));
	Muzzle->SetupAttachment(RootComponent);
}

void AWPProjectileCannon::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	CastChecked<UEnhancedInputComponent>(PlayerInputComponent)->BindActionValue(FireAction);
}

void AWPProjectileCannon::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const float NewAngle = FMath::Clamp(Angle + GetMoveInput().X * TurnSpeed * DeltaSeconds, -MaxAngle, MaxAngle);
	AddActorWorldRotation(FRotator(0.0, NewAngle - Angle, 0.0));
	Angle = NewAngle;

	Cooldown -= DeltaSeconds;
	const UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(InputComponent);
	if (Input && Input->GetBoundActionValue(FireAction).Get<bool>() && Cooldown <= 0.0f)
	{
		Fire();
	}
}

void AWPProjectileCannon::Fire()
{
	const FTransform Start(Muzzle->GetComponentRotation(), Muzzle->GetComponentLocation());
	Projectiles.Add(GetWorld()->GetSubsystem<UWPObjectPoolSubsystem>()->AcquireAtTransform(ProjectileClass, Start));
	Cooldown = ShotInterval;
	++NumShots;
}

void AWPShootingRangeDemo::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	SetBanner(FString::Printf(TEXT("SHOTS  %d     CREATED  %d"), Cannon->GetNumShots(), Cannon->GetNumCreated()));
}
