// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "WPInspectorState.generated.h"

/**
 * Lifecycle phases of an AWPObjectInspectorPawn as it eases an object in, holds
 * it for interaction, and eases it back to its original pose.
 */
UENUM(BlueprintType)
enum class EWPInspectorState : uint8
{
	/** Idle: no object is being inspected. */
	None,

	/** Easing the object from its original pose toward the inspection anchor. */
	Starting,

	/** Holding the object at the anchor and consuming rotate, zoom, and pan input. */
	Inspecting,

	/** Easing the object from its current pose back to its original one. */
	Finishing
};
