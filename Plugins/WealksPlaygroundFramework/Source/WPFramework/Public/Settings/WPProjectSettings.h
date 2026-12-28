// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "Logger/WPLogLevel.h"
#include "Settings/WPLanguage.h"
#include "WPProjectSettings.generated.h"

/**
 * Read-only configuration of the framework, shipped with the game. It is edited in
 * Project Settings (serialized to Config/DefaultGame.ini) and never written at
 * runtime: the language chosen by the player is stored by UWPLanguageLibrary.
 */
UCLASS(config = Game, defaultconfig, meta = (DisplayName = "WP Project"))
class WPFRAMEWORK_API UWPProjectSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UWPProjectSettings();

	/** Groups the settings under the studio section in the Project Settings window. */
	virtual FName GetCategoryName() const override;

	/** Language reported when the active culture is not one of the studio languages. */
	UPROPERTY(config, EditAnywhere, Category = "WP|Settings")
	EWPLanguage DefaultLanguage = EWPLanguage::English;

	/** Languages the project ships with and offers to the player. */
	UPROPERTY(config, EditAnywhere, Category = "WP|Settings")
	TArray<EWPLanguage> IncludedLanguages;

	/** Captures the engine log into session files under Saved/WPLogger. When disabled, UWPLoggerSubsystem does not exist. */
	UPROPERTY(config, EditAnywhere, Category = "WP|Logger")
	bool bEnableLogger = false;

	/** Messages below this severity are discarded by UWPLoggerSubsystem. */
	UPROPERTY(config, EditAnywhere, Category = "WP|Logger", meta = (EditCondition = "bEnableLogger"))
	EWPLogLevel MinimumLogLevel = EWPLogLevel::Log;

	/** Session files kept on disk, counting the current one. The oldest ones are deleted when a session starts. */
	UPROPERTY(config, EditAnywhere, Category = "WP|Logger", meta = (EditCondition = "bEnableLogger", ClampMin = "1"))
	int32 MaxSessions = 20;
};
