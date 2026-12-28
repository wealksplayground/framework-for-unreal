// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Settings/WPEditorCulture.h"
#include "Shared/WPSampleDemo.h"
#include "WPTitleScreen.generated.h"

class UTextBlock;
class UWPSampleButton;

/** Title screen that takes the version and the languages of the game from the project settings. */
UCLASS(Abstract)
class UWPTitleScreenWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> RecordText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> VersionText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWPSampleButton> LanguageButton;

	/** Points of the record, which the screen writes like the language of the player does. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples", meta = (ClampMin = "0"))
	int32 Record = 128500;

private:
	void ChangeLanguage();
	void Refresh();
};

/** Shows the title screen of a game. */
UCLASS()
class AWPTitleScreenDemo : public AWPSampleDemo
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Screen of the game. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TSubclassOf<UWPTitleScreenWidget> ScreenClass;

private:
	FWPEditorCulture EditorCulture;
};
