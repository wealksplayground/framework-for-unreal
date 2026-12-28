// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Inspection/WPInspectNavigation.h"
#include "WPInspectorConfiguration.generated.h"

/**
 * Settings that drive an AWPObjectInspectorPawn: allowed interactions, transition
 * timing, per-channel smoothing, and the ranges that clamp rotation, pan, and
 * scale input.
 *
 * Ranges are expressed as FVector2D(Min, Max). The rotation ranges are optional:
 * they only clamp while their matching bClamp* flag is set.
 */
USTRUCT(BlueprintType)
struct FWPInspectorConfiguration
{
	GENERATED_BODY()

	/** Bitmask of the interactions allowed while inspecting (rotate, zoom, pan). All of them by default. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (Bitmask, BitmaskEnum = "/Script/WPFramework.EWPInspectNavigation"), Category = "WP|Inspection")
	int32 Navigation = static_cast<int32>(EWPInspectNavigation::Rotate | EWPInspectNavigation::Zoom | EWPInspectNavigation::Pan);

	/** Duration of the transition towards the anchor and back; 0 makes it instant. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Inspection", meta = (ClampMin = "0.0", Units = "s"))
	float TransitionDuration = 0.25f;

	/** How fast the object eases toward its target rotation; higher values react faster and 0 leaves it still. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Inspection", meta = (ClampMin = "0.0"))
	float RotationSmooth = 12.0f;

	/** How fast the object eases toward its target scale; higher values react faster and 0 leaves it still. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Inspection", meta = (ClampMin = "0.0"))
	float ZoomSmooth = 12.0f;

	/** How fast the object eases toward its target position; higher values react faster and 0 leaves it still. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Inspection", meta = (ClampMin = "0.0"))
	float PanSmooth = 12.0f;

	/** When true, the accumulated pitch is clamped to PitchRange. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Inspection")
	bool bClampPitch = false;

	/** Clamp (Min, Max) for the accumulated pitch, in degrees. Applied when bClampPitch is set. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "bClampPitch"), Category = "WP|Inspection")
	FVector2D PitchRange = FVector2D(-80.0f, 80.0f);

	/** When true, the accumulated yaw is clamped to YawRange. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Inspection")
	bool bClampYaw = false;

	/** Clamp (Min, Max) for the accumulated yaw, in degrees. Applied when bClampYaw is set. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "bClampYaw"), Category = "WP|Inspection")
	FVector2D YawRange = FVector2D(-180.0f, 180.0f);

	/** Clamp (Min, Max) for the accumulated horizontal pan offset, in centimeters. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Inspection")
	FVector2D PanXRange = FVector2D(-50.0f, 50.0f);

	/** Clamp (Min, Max) for the accumulated vertical pan offset, in centimeters. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Inspection")
	FVector2D PanYRange = FVector2D(-50.0f, 50.0f);

	/** Clamp (Min, Max) for the accumulated zoom, which is added to the scale of the anchor. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Inspection")
	FVector2D ScaleRange = FVector2D(-0.5f, 0.5f);

	/** When true, inverts the pitch input. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Inspection")
	bool bInvertPitch = false;

	/** When true, inverts the yaw input. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Inspection")
	bool bInvertYaw = false;
};
