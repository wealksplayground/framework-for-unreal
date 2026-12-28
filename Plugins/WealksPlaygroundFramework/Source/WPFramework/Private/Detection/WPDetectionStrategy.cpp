// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Detection/WPDetectionStrategy.h"

void UWPDetectionStrategy::DetectObjects_Implementation(const UWPObjectDetectorComponent* Detector, TArray<AActor*>& OutActors) const
{
	// Base strategy detects nothing; concrete subclasses override this.
}
