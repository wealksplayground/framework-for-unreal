// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Shared/WPSampleButton.h"
#include "WPSampleDemoWidget.generated.h"

class UHorizontalBox;
class UTextBlock;

/** Screen of the Demo samples: a title with the instructions, a banner and, when there are any, some buttons. */
UCLASS(Abstract)
class UWPSampleDemoWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void Setup(const FText& Title, const FText& Instructions);

	/** Shows the text at the top of the screen. An empty text hides the banner. */
	void SetBanner(const FText& Text);

	/** Adds a button to the bar at the bottom of the screen, which is hidden without any. */
	UWPSampleButton* AddButton(const FText& Label, const FSimpleDelegate& OnClicked, EWPSampleButtonStyle Style = EWPSampleButtonStyle::Secondary);

	void SetBarVisible(bool bNewVisible);

	/** Shows the text at the start of the bar. */
	void SetBarTitle(const FText& Text);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TitleText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> InstructionsText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> BannerPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> BannerText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> BarPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> BarTitleText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHorizontalBox> BarBox;

	/** Class of the buttons. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples")
	TSubclassOf<UWPSampleButton> ButtonClass;
};
