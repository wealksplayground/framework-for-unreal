// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Pooling/WPPoolable.h"
#include "Shared/WPSampleDemo.h"
#include "Shared/WPSamplePawn.h"
#include "WPShootingRange.generated.h"

class UArrowComponent;
class UInputAction;
class UProjectileMovementComponent;

/** Projectile that flies straight and goes back to the pool some time later. */
UCLASS(Abstract)
class AWPPooledProjectile : public AActor, public IWPPoolable
{
	GENERATED_BODY()

public:
	AWPPooledProjectile();

	virtual void OnAcquiredFromPool_Implementation() override;
	virtual void OnReleasedToPool_Implementation() override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UProjectileMovementComponent> Movement;

	/** Time until the projectile can be reused. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", Units = "s"))
	float Lifetime = 0.95f;

private:
	void Finish();

	FTimerHandle LifetimeTimer;
};

/** Cannon that fires while the action is held. The pool only creates a projectile when it has none free. */
UCLASS(Abstract)
class AWPProjectileCannon : public AWPSamplePawn
{
	GENERATED_BODY()

public:
	AWPProjectileCannon();

	virtual void Tick(float DeltaSeconds) override;

	int32 GetNumShots() const { return NumShots; }
	int32 GetNumCreated() const { return Projectiles.Num(); }

protected:
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	/** Where the projectiles start. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UArrowComponent> Muzzle;

	/** Action that fires while it is held. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples")
	TObjectPtr<UInputAction> FireAction;

	/** Class of the projectiles. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TSubclassOf<AWPPooledProjectile> ProjectileClass;

	/** Time between two shots. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", Units = "s"))
	float ShotInterval = 0.12f;

	/** Speed of the cannon when it aims. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", Units = "deg/s"))
	float TurnSpeed = 40.0f;

	/** Maximum angle to each side. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", ClampMax = "180.0", Units = "deg"))
	float MaxAngle = 16.0f;

private:
	void Fire();

	// Every projectile that the pool has given, to count the ones that it created.
	TSet<TWeakObjectPtr<AActor>> Projectiles;

	float Angle = 0.0f;
	float Cooldown = 0.0f;
	int32 NumShots = 0;
};

/** Shows how many projectiles were enough for all the shots. */
UCLASS()
class AWPShootingRangeDemo : public AWPSampleDemo
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaSeconds) override;

protected:
	/** Cannon of the sample. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AWPProjectileCannon> Cannon;
};
