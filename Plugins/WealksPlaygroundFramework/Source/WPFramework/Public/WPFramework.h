// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleInterface.h"

/** Framework-wide log category for the Wealk's Playground runtime module. */
WPFRAMEWORK_API DECLARE_LOG_CATEGORY_EXTERN(LogWP, Log, All);

/**
 * Runtime module for the Wealk's Playground Framework plugin.
 */
class FWPFrameworkModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
