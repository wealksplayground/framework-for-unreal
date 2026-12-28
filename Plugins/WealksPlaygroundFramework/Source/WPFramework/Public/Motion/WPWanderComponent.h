// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Motion/WPAxis.h"
#include "WPWanderComponent.generated.h"

/**
 * Softly wanders the owner around its original local position by repeatedly
 * picking a random nearby target and moving towards it at a constant speed. For hits
 * or explosions, use the Camera Shakes of the engine instead.
 *
 * The original local position is captured when the component activates and
 * restored when it deactivates or ends play, so disabling it returns the owner to
 * its resting pose. Frozen axes are left untouched when picking a target.
 */
UCLASS(ClassGroup = (WP), meta = (BlueprintSpawnableComponent))
class WPFRAMEWORK_API UWPWanderComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWPWanderComponent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Activate(bool bReset = false) override;
	virtual void Deactivate() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Radius of the random offset applied around the original position. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Motion", meta = (ClampMin = "0.0", Units = "cm"))
	float Radius = 50.0f;

	/** Constant movement speed towards the current wander target. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Motion", meta = (ClampMin = "0.0", Units = "cm/s"))
	float Speed = 50.0f;

	/** Axes kept fixed; their offset component is zeroed when picking a target. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (Bitmask, BitmaskEnum = "/Script/WPFramework.EWPAxis"), Category = "WP|Motion")
	int32 FrozenAxes = 0;

private:
	/** Caches the owner root and seeds the first wander target from the current position. */
	void CaptureOriginAndRetarget();

	/** Restores the owner to its captured original local position. */
	void RestoreOriginalLocation();

	/** Returns a random local position around the origin, respecting the frozen axes. */
	FVector PickTargetLocation() const;

	// Resolved owner root used to read/write the local position.
	UPROPERTY()
	TObjectPtr<USceneComponent> TargetRoot;

	// Resting local position the wander oscillates around and restores to.
	FVector OriginalLocation = FVector::ZeroVector;

	// Local position currently being approached.
	FVector TargetLocation = FVector::ZeroVector;
};
