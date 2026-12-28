// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Detection/WPDetectionStrategy.h"
#include "WPCameraDetectionStrategy.generated.h"

/**
 * Detection strategy that reports the detectable actors hit by a ray cast from
 * the player camera through the center of the viewport, optionally stopping at
 * the first hit. Use it for what the player looks at, such as interactions in
 * first person.
 *
 * The ray origin and direction come from deprojecting the viewport center of the
 * first local player controller, so the strategy needs an active player camera
 * to produce any result.
 */
UCLASS(meta = (DisplayName = "Camera"))
class WPFRAMEWORK_API UWPCameraDetectionStrategy : public UWPDetectionStrategy
{
	GENERATED_BODY()

public:
	virtual void DetectObjects_Implementation(const UWPObjectDetectorComponent* Detector, TArray<AActor*>& OutActors) const override;

	/** Maximum length of the ray cast from the viewport center. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Detection", meta = (ClampMin = "0.0", Units = "cm"))
	float Distance = 1000.0f;

	/** When true, stops at the first hit; otherwise reports every detectable actor along the ray. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Detection")
	bool bSingleHit = true;
};
