// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Tests/WPTestWorld.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Internationalization/Internationalization.h"
#include "Misc/ScopeExit.h"
#include "Settings/WPLanguageLibrary.h"
#include "Settings/WPProjectSettings.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPSettingsLanguageTest, "WP.Settings.Language", WPTestFlags)
bool FWPSettingsLanguageTest::RunTest(const FString& Parameters)
{
	// The engine does not store the language in the editor, so restoring it leaves no trace.
	FInternationalization& Internationalization = FInternationalization::Get();
	FInternationalization::FCultureStateSnapshot OriginalCulture;
	Internationalization.BackupCultureState(OriginalCulture);
	ON_SCOPE_EXIT { Internationalization.RestoreCultureState(OriginalCulture); };

	const UEnum* LanguageEnum = StaticEnum<EWPLanguage>();
	for (int32 Index = 0; Index < LanguageEnum->NumEnums() - 1; ++Index)
	{
		const EWPLanguage Language = static_cast<EWPLanguage>(LanguageEnum->GetValueByIndex(Index));
		if (Language != EWPLanguage::None)
		{
			const FString Case = LanguageEnum->GetNameStringByIndex(Index);
			TestTrue(Case + TEXT(" is applied"), UWPLanguageLibrary::SetLanguage(Language));
			TestTrue(Case + TEXT(" is read back"), UWPLanguageLibrary::GetLanguage() == Language);
		}
	}

	AddExpectedMessagePlain(TEXT("could not apply the language"), ELogVerbosity::Warning);
	TestFalse(TEXT("None is rejected"), UWPLanguageLibrary::SetLanguage(EWPLanguage::None));

	const TPair<const TCHAR*, EWPLanguage> Cultures[] =
	{
		{ TEXT("es-MX"), EWPLanguage::Spanish },
		{ TEXT("pt-BR"), EWPLanguage::Portuguese },
		{ TEXT("zh-CN"), EWPLanguage::ChineseSimplified },
		{ TEXT("zh-TW"), EWPLanguage::ChineseTraditional },
		{ TEXT("sv"), GetDefault<UWPProjectSettings>()->DefaultLanguage }
	};
	for (const TPair<const TCHAR*, EWPLanguage>& Culture : Cultures)
	{
		Internationalization.SetCurrentCulture(Culture.Key);
		TestTrue(FString::Printf(TEXT("The culture %s is recognised"), Culture.Key), UWPLanguageLibrary::GetLanguage() == Culture.Value);
	}

	return true;
}

#endif
