// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Logger/WPLogLevel.h"
#include "WPLogMessage.generated.h"

/**
 * A single captured log entry. Buffered in memory by UWPLoggerSubsystem and
 * serialized to one JSON line for persistent sessions, so every field is a value type
 * with no object references (safe to hold and copy across threads).
 */
USTRUCT(BlueprintType)
struct FWPLogMessage
{
	GENERATED_BODY()

	/** Raw log text as emitted. */
	UPROPERTY(BlueprintReadOnly, Category = "WP|Logger")
	FString Message;

	/** Severity mapped from the engine verbosity at capture time. */
	UPROPERTY(BlueprintReadOnly, Category = "WP|Logger")
	EWPLogLevel Level = EWPLogLevel::Log;

	/** Originating log category name (for example, LogWP). */
	UPROPERTY(BlueprintReadOnly, Category = "WP|Logger")
	FString Category;

	/** Local time the message was captured. */
	UPROPERTY(BlueprintReadOnly, Category = "WP|Logger")
	FDateTime Timestamp;
};
