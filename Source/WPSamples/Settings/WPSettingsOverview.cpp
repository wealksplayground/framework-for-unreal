// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Settings/WPSettingsOverview.h"
#include "Internationalization/Culture.h"
#include "Shared/WPSampleLabel.h"
#include "Settings/WPLanguageLibrary.h"
#include "Settings/WPProjectSettings.h"

namespace
{
	FString GetLanguageName(EWPLanguage Language)
	{
		return StaticEnum<EWPLanguage>()->GetNameStringByValue(static_cast<int64>(Language));
	}
}

void AWPSettingsOverview::BeginPlay()
{
	EditorCulture.Backup();
	Super::BeginPlay();
	Refresh();
}

void AWPSettingsOverview::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	EditorCulture.Restore();
	Super::EndPlay(EndPlayReason);
}

void AWPSettingsOverview::BuildControls(UWPSampleOverviewWidget& Controls)
{
	const auto AddLanguage = [this, &Controls](EWPLanguage Language)
	{
		Controls.AddButton(FText::FromString(GetLanguageName(Language)), FSimpleDelegate::CreateUObject(this, &AWPSettingsOverview::ChangeLanguage, Language));
	};

	Controls.AddGroup(INVTEXT("SetLanguage"));
	AddLanguage(EWPLanguage::Spanish);
	AddLanguage(EWPLanguage::English);
	Controls.AddRow();
	AddLanguage(EWPLanguage::Catalonian);
	AddLanguage(EWPLanguage::None);
}

FString AWPSettingsOverview::GetState() const
{
	return FString::Printf(TEXT("GetLanguage: %s"), *GetLanguageName(UWPLanguageLibrary::GetLanguage()));
}

void AWPSettingsOverview::ChangeLanguage(EWPLanguage Language)
{
	AddMessage(FString::Printf(TEXT("SetLanguage(%s)"), *GetLanguageName(Language)), UWPLanguageLibrary::SetLanguage(Language));
	Refresh();
}

void AWPSettingsOverview::Refresh()
{
	const UWPProjectSettings* Settings = GetDefault<UWPProjectSettings>();
	const FString Languages = FString::JoinBy(Settings->IncludedLanguages, TEXT(", "), &GetLanguageName);
	ProjectLabel->SetText(FText::FromString(FString::Printf(TEXT("UWPProjectSettings\nDefault language: %s\nIncluded languages:\n%s\nLogger enabled: %s\nMinimum log level: %s"),
		*GetLanguageName(Settings->DefaultLanguage), *Languages, *LexToString(Settings->bEnableLogger),
		*StaticEnum<EWPLogLevel>()->GetNameStringByValue(static_cast<int64>(Settings->MinimumLogLevel)))));

	// The numbers and the dates follow the language without any translation.
	PlayerLabel->SetText(FText::FromString(FString::Printf(TEXT("Language of the player\n%s (%s)\n\n%s\n%s"), *GetLanguageName(UWPLanguageLibrary::GetLanguage()),
		*FInternationalization::Get().GetCurrentLanguage()->GetName(), *FText::AsDate(FDateTime::UtcNow(), EDateTimeStyle::Long).ToString(), *FText::AsNumber(12345.6).ToString())));
}
