// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Settings/WPTitleScreen.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GeneralProjectSettings.h"
#include "Shared/WPSampleButton.h"
#include "Settings/WPLanguageLibrary.h"
#include "Settings/WPProjectSettings.h"

void UWPTitleScreenWidget::NativeConstruct()
{
	Super::NativeConstruct();
	LanguageButton->Setup(FText::GetEmpty(), EWPSampleButtonStyle::Secondary, FSimpleDelegate::CreateUObject(this, &UWPTitleScreenWidget::ChangeLanguage));
	LanguageButton->SetAvailable(!GetDefault<UWPProjectSettings>()->IncludedLanguages.IsEmpty());
	Refresh();
}

void UWPTitleScreenWidget::ChangeLanguage()
{
	// The engine saves the choice, so the game starts with this language the next time.
	const TArray<EWPLanguage>& Languages = GetDefault<UWPProjectSettings>()->IncludedLanguages;
	const int32 Index = Languages.Find(UWPLanguageLibrary::GetLanguage());
	if (UWPLanguageLibrary::SetLanguage(Languages[(Index + 1) % Languages.Num()]))
	{
		Refresh();
	}
}

void UWPTitleScreenWidget::Refresh()
{
	RecordText->SetText(FText::Format(INVTEXT("{0}   ·   {1}"), FText::AsNumber(Record), FText::AsDate(FDateTime::UtcNow(), EDateTimeStyle::Long)));
	VersionText->SetText(FText::Format(INVTEXT("Version {0}"), FText::FromString(GetDefault<UGeneralProjectSettings>()->ProjectVersion)));
	LanguageButton->SetLabel(FText::FromString(StaticEnum<EWPLanguage>()->GetNameStringByValue(static_cast<int64>(UWPLanguageLibrary::GetLanguage()))));
}

void AWPTitleScreenDemo::BeginPlay()
{
	EditorCulture.Backup();
	Super::BeginPlay();
	CreateWidget<UWPTitleScreenWidget>(GetWorld()->GetFirstPlayerController(), ScreenClass)->AddToViewport();
}

void AWPTitleScreenDemo::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	EditorCulture.Restore();
	Super::EndPlay(EndPlayReason);
}
