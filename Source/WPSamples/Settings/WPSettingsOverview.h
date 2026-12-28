// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Settings/WPEditorCulture.h"
#include "Shared/WPSampleOverview.h"
#include "Settings/WPLanguage.h"
#include "WPSettingsOverview.generated.h"

class AWPSampleLabel;

/** Shows the settings of the project, which never change while playing, and the language of the player, which is saved. */
UCLASS()
class AWPSettingsOverview : public AWPSampleOverview
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void BuildControls(UWPSampleOverviewWidget& Controls) override;
	virtual FString GetState() const override;

	/** Screen with the settings of the project. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AWPSampleLabel> ProjectLabel;

	/** Screen with the texts that follow the language of the player. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AWPSampleLabel> PlayerLabel;

private:
	void ChangeLanguage(EWPLanguage Language);
	void Refresh();

	FWPEditorCulture EditorCulture;
};
