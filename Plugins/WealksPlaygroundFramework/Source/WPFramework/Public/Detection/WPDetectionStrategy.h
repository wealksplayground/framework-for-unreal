// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "WPDetectionStrategy.generated.h"

class AActor;
class UWPObjectDetectorComponent;

/**
 * Strategy that resolves which detectable actors are currently visible to a
 * UWPObjectDetectorComponent. Each implementation defines a different detection
 * rule (camera ray, cursor ray, position, orientation).
 *
 * Authored as an Instanced, EditInlineNew UObject so the owning component can
 * hold a concrete strategy inline and expose its settings in the details panel.
 * DetectObjects is a BlueprintNativeEvent, letting designers add bespoke
 * strategies in Blueprint.
 */
UCLASS(Abstract, EditInlineNew, Blueprintable, DefaultToInstanced, meta = (DisplayName = "WP Detection Strategy"))
class WPFRAMEWORK_API UWPDetectionStrategy : public UObject
{
	GENERATED_BODY()

public:
	/**
	 * Evaluates the detection rule and appends the actors that currently satisfy
	 * it to OutActors. The buffer is reset by the caller before each evaluation.
	 * The detector ignores the actors that do not implement IWPDetectable.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "WP|Detection")
	void DetectObjects(const UWPObjectDetectorComponent* Detector, TArray<AActor*>& OutActors) const;
	virtual void DetectObjects_Implementation(const UWPObjectDetectorComponent* Detector, TArray<AActor*>& OutActors) const;
};
