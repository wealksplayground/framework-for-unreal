// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Settings/WPProjectSettings.h"

UWPProjectSettings::UWPProjectSettings()
{
	CategoryName = TEXT("Wealk's Playground");
}

FName UWPProjectSettings::GetCategoryName() const
{
	return TEXT("Wealk's Playground");
}
