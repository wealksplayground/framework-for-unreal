// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Settings/WPLanguageLibrary.h"

#include "Internationalization/Culture.h"
#include "Internationalization/Internationalization.h"
#include "Kismet/KismetInternationalizationLibrary.h"
#include "Settings/WPProjectSettings.h"
#include "WPFramework.h"

namespace
{
	/** Maps a studio language onto its engine culture code; empty for None. */
	FString GetCultureCode(EWPLanguage Language)
	{
		switch (Language)
		{
		case EWPLanguage::Spanish: return TEXT("es");
		case EWPLanguage::English: return TEXT("en");
		case EWPLanguage::French: return TEXT("fr");
		case EWPLanguage::German: return TEXT("de");
		case EWPLanguage::Italian: return TEXT("it");
		case EWPLanguage::Russian: return TEXT("ru");
		case EWPLanguage::Portuguese: return TEXT("pt");
		case EWPLanguage::Japanese: return TEXT("ja");
		case EWPLanguage::ChineseSimplified: return TEXT("zh-Hans");
		case EWPLanguage::ChineseTraditional: return TEXT("zh-Hant");
		case EWPLanguage::Korean: return TEXT("ko");
		case EWPLanguage::Polish: return TEXT("pl");
		case EWPLanguage::Arabic: return TEXT("ar");
		case EWPLanguage::Catalonian: return TEXT("ca");
		default: return FString();
		}
	}
}

bool UWPLanguageLibrary::SetLanguage(EWPLanguage Language)
{
	const FString CultureCode = GetCultureCode(Language);
	if (CultureCode.IsEmpty() || !UKismetInternationalizationLibrary::SetCurrentCulture(CultureCode, true))
	{
		UE_LOG(LogWP, Warning, TEXT("UWPLanguageLibrary: could not apply the language (culture '%s')."), *CultureCode);
		return false;
	}

	return true;
}

EWPLanguage UWPLanguageLibrary::GetLanguage()
{
	// From the most specific name to the least one, so that "es-MX" is found as "es" and "zh-TW" as "zh-Hant".
	FInternationalization& Internationalization = FInternationalization::Get();
	const UEnum* LanguageEnum = StaticEnum<EWPLanguage>();
	for (const FString& CultureName : Internationalization.GetPrioritizedCultureNames(Internationalization.GetCurrentLanguage()->GetName()))
	{
		for (int32 Index = 0; Index < LanguageEnum->NumEnums() - 1; ++Index)
		{
			const EWPLanguage Language = static_cast<EWPLanguage>(LanguageEnum->GetValueByIndex(Index));
			if (CultureName == GetCultureCode(Language))
			{
				return Language;
			}
		}
	}

	return GetDefault<UWPProjectSettings>()->DefaultLanguage;
}
