// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Detection/WPDetectionStrategy.h"
#include "WPCursorDetectionStrategy.generated.h"

/**
 * Detection strategy that reports the detectable actor under the cursor by
 * querying the first local player controller with the detection channel.
 * Use it in games that show the cursor, such as point and click or strategy.
 */
UCLASS(meta = (DisplayName = "Cursor"))
class WPFRAMEWORK_API UWPCursorDetectionStrategy : public UWPDetectionStrategy
{
	GENERATED_BODY()

public:
	virtual void DetectObjects_Implementation(const UWPObjectDetectorComponent* Detector, TArray<AActor*>& OutActors) const override;

	/** Whether the cursor trace resolves complex (per-triangle) collision. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Detection")
	bool bTraceComplex = false;
};
