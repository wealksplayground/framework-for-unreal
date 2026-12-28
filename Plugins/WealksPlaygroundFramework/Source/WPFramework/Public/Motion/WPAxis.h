// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "WPAxis.generated.h"

/**
 * Axis selector used as a bitmask to freeze axes in the motion components. Values
 * combine with the bitwise OR operator and are tested with EnumHasAnyFlags.
 *
 * None and All are helper values hidden from the editor bitmask: None means "no
 * axis frozen" and All is the convenience "every axis" mask.
 */
UENUM(meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class EWPAxis : uint8
{
	None = 0         UMETA(Hidden),
	X    = 1 << 0,
	Y    = 1 << 1,
	Z    = 1 << 2,
	All  = X | Y | Z UMETA(Hidden)
};
ENUM_CLASS_FLAGS(EWPAxis);
