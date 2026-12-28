// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Detection/WPDetectable.h"
#include "GameFramework/Actor.h"
#include "Shared/WPSampleDemo.h"
#include "WPSentryTurret.generated.h"

class UBoxComponent;
class UPointLightComponent;
class URotatingMovementComponent;
class UWPObjectDetectorComponent;

/** Drone that flies in circles, with the pivot of its movement as the center, and turns on its light while the turret sees it. */
UCLASS(Abstract)
class AWPPatrolDrone : public AActor, public IWPDetectable
{
	GENERATED_BODY()

public:
	AWPPatrolDrone();

	virtual bool CanBeDetected_Implementation() const override { return true; }
	virtual void OnDetected_Implementation() override;
	virtual void OnLostDetection_Implementation() override;

protected:
	/** Volume that the detector finds. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UBoxComponent> Body;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UPointLightComponent> AlertLight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<URotatingMovementComponent> Movement;
};

/**
 * Turret that sweeps the area until something enters its field of view, and then follows the nearest target.
 * The detector looks where its owner does, so the whole actor turns and its base keeps an absolute rotation.
 */
UCLASS(Abstract)
class AWPSentryTurret : public AActor
{
	GENERATED_BODY()

public:
	AWPSentryTurret();

	virtual void Tick(float DeltaSeconds) override;

	int32 GetNumTargets() const;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UWPObjectDetectorComponent> Detector;

	/** Speed while it searches. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (Units = "deg/s"))
	float SweepSpeed = 70.0f;

	/** Speed while it follows a target. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", Units = "deg/s"))
	float FollowSpeed = 200.0f;

private:
	const AActor* FindNearestTarget() const;
};

/** Shows how many targets the turret sees. */
UCLASS()
class AWPSentryTurretDemo : public AWPSampleDemo
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaSeconds) override;

protected:
	/** Turret of the sample. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AWPSentryTurret> Turret;
};
