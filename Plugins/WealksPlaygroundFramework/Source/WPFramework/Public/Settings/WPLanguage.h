// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "WPLanguage.generated.h"

/**
 * Business-level language selection used across the framework (project config
 * and user preferences). This is NOT Unreal's localization layer: display text
 * is localized natively through FText and the active FInternationalization
 * culture. This enum only identifies which studio language a project ships and
 * which one the player selected.
 */
UENUM(BlueprintType)
enum class EWPLanguage : uint8
{
	None,
	Spanish,
	English,
	French,
	German,
	Italian,
	Russian,
	Portuguese,
	Japanese,
	ChineseSimplified,
	ChineseTraditional,
	Korean,
	Polish,
	Arabic,
	Catalonian
};
