// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "WPInspectNavigation.generated.h"

/**
 * Bitmask of the interactions allowed while an object is being inspected. Values
 * combine with the bitwise OR operator, letting a single inspector enable any
 * mix of rotate, zoom, and pan.
 */
UENUM(meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class EWPInspectNavigation : uint8
{
	None   = 0      UMETA(Hidden),
	Rotate = 1 << 0,
	Zoom   = 1 << 1,
	Pan    = 1 << 2
};
ENUM_CLASS_FLAGS(EWPInspectNavigation);
