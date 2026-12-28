// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Motion/WPAxis.h"
#include "WPLookAtComponent.generated.h"

/**
 * Smoothly rotates the owner towards a target, optionally freezing individual
 * axes.
 *
 * Each frozen axis keeps the owner's current euler angle while the free axes aim
 * at the target, so freezing all axes would leave nothing to rotate (not allowed;
 * logged and skipped). The axis mapping is Roll = X, Pitch = Y, Yaw = Z.
 */
UCLASS(ClassGroup = (WP), meta = (BlueprintSpawnableComponent))
class WPFRAMEWORK_API UWPLookAtComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWPLookAtComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Actor the owner rotates towards. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Motion")
	TObjectPtr<AActor> Target;

	/** Axes kept fixed; at least one axis must stay free (All is rejected). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (Bitmask, BitmaskEnum = "/Script/WPFramework.EWPAxis"), Category = "WP|Motion")
	int32 FrozenAxes = 0;

	/** Interpolation speed towards the look-at rotation; higher values turn faster and 0 disables the smoothing. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Motion", meta = (ClampMin = "0.0"))
	float RotationSpeed = 5.0f;

private:
	/** FrozenAxes is an integer because the editor only draws bitmasks on those; read it as EWPAxis. */
	EWPAxis GetFrozenAxes() const { return static_cast<EWPAxis>(FrozenAxes) & EWPAxis::All; }
};
