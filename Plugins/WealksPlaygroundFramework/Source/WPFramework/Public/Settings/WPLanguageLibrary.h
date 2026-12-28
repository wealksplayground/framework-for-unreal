// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Settings/WPLanguage.h"
#include "WPLanguageLibrary.generated.h"

/**
 * Reads and changes the language of the game as an EWPLanguage. The engine does the
 * rest: it localizes FText and stores the choice in the GameUserSettings config, so it
 * is applied again on the next run if the game is localized to that language. Inside the
 * editor the engine does not store it.
 */
UCLASS()
class WPFRAMEWORK_API UWPLanguageLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Shows the game in Language and remembers it for the next runs. Returns false when
	 * Language is None or the engine does not have its culture.
	 */
	UFUNCTION(BlueprintCallable, Category = "WP|Settings")
	static bool SetLanguage(EWPLanguage Language);

	/** Language the game is shown in, or the default one of the project when the active culture is not a studio language. */
	UFUNCTION(BlueprintPure, Category = "WP|Settings")
	static EWPLanguage GetLanguage();
};
