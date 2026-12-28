// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "WPLogLevel.generated.h"

/**
 * Severity of a captured log message, ordered from least to most severe so that
 * values compare directly against a configured minimum level. They are mapped from
 * the engine's ELogVerbosity.
 *
 * None is only used as the "no verbosity" result when mapping a non-message
 * verbosity; a real captured message always carries Verbose..Fatal.
 */
UENUM(BlueprintType)
enum class EWPLogLevel : uint8
{
	None,
	Verbose,
	Debug,
	Log,
	Warning,
	Error,
	Fatal
};
