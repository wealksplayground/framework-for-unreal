// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Detection/WPPositionDetectionStrategy.h"
#include "WPOrientationDetectionStrategy.generated.h"

/**
 * Detection strategy that extends the position strategy with a horizontal field
 * of view cone: a candidate must sit inside the spherical range, pass the
 * distance limits, and fall within the owner's facing cone. Use it for enemy
 * vision or for the objects in front of a character.
 *
 * The cone is evaluated on the horizontal plane (Unreal XY): the owner's forward
 * vector and the direction to the candidate are both flattened to Z = 0 before
 * the dot-product test. A candidate sitting exactly on the owner's vertical axis
 * is treated as inside the cone for a deterministic result.
 */
UCLASS(meta = (DisplayName = "Orientation"))
class WPFRAMEWORK_API UWPOrientationDetectionStrategy : public UWPPositionDetectionStrategy
{
	GENERATED_BODY()

public:
	/** Full field of view angle of the horizontal detection cone. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Detection", meta = (ClampMin = "0.0", ClampMax = "360.0", Units = "deg"))
	float FOV = 90.0f;

protected:
	virtual bool AcceptCandidate(const AActor* Owner, const AActor* Candidate) const override;
};
