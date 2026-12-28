// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "WPDetectable.generated.h"

UINTERFACE(BlueprintType, Blueprintable)
class UWPDetectable : public UInterface
{
	GENERATED_BODY()
};

/**
 * Contract for actors that can be tracked by a UWPObjectDetectorComponent.
 * Implementers decide whether they are currently detectable and react when they
 * enter or leave the detected set.
 *
 * All members are BlueprintNativeEvents so targets may be authored in C++ or
 * Blueprint; call them through the generated Execute_ thunks.
 */
class WPFRAMEWORK_API IWPDetectable
{
	GENERATED_BODY()

public:
	/** True when this actor is currently eligible to be detected. */
	UFUNCTION(BlueprintNativeEvent, Category = "WP|Detection")
	bool CanBeDetected() const;

	/** Invoked once when the actor enters the detected set. */
	UFUNCTION(BlueprintNativeEvent, Category = "WP|Detection")
	void OnDetected();

	/** Invoked once when the actor leaves the detected set. */
	UFUNCTION(BlueprintNativeEvent, Category = "WP|Detection")
	void OnLostDetection();
};
