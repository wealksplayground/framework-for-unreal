// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Detection/WPDetectionStrategy.h"
#include "WPPositionDetectionStrategy.generated.h"

/**
 * Detection strategy that reports detectable actors within a spherical range of
 * the detector's owner, further constrained by a maximum horizontal and vertical
 * distance. Use it for proximity, such as pickups or areas of effect.
 */
UCLASS(meta = (DisplayName = "Position"))
class WPFRAMEWORK_API UWPPositionDetectionStrategy : public UWPDetectionStrategy
{
	GENERATED_BODY()

public:
	virtual void DetectObjects_Implementation(const UWPObjectDetectorComponent* Detector, TArray<AActor*>& OutActors) const override;

	/** Radius of the overlap sphere used to gather candidate actors. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Detection", meta = (ClampMin = "0.0", Units = "cm"))
	float Radius = 500.0f;

	/** Maximum horizontal (XY plane) distance from the owner a candidate may be to count as detected. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Detection", meta = (ClampMin = "0.0", Units = "cm"))
	float MaxDistanceXY = 500.0f;

	/** Maximum vertical (Z axis) distance from the owner a candidate may be to count as detected. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Detection", meta = (ClampMin = "0.0", Units = "cm"))
	float MaxDistanceZ = 500.0f;

protected:
	// Returns true when the candidate passes this strategy's acceptance test relative to the owner.
	virtual bool AcceptCandidate(const AActor* Owner, const AActor* Candidate) const;
};
