// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Shared/WPSampleButton.h"
#include "WPSampleOverviewWidget.generated.h"

class UHorizontalBox;
class USizeBox;
class UTextBlock;
class UVerticalBox;

/** Screen of the Overview samples: the controls on the left, and the state and the messages on the right. */
UCLASS(Abstract)
class UWPSampleOverviewWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Texts of the panels. A height of zero hides the messages, and the state takes only the room that it needs. */
	void Setup(const FText& Title, const FText& Description, const FText& StateTitle, float StateHeight, bool bShowMessages);

	/** Adds a title and a new row to the controls. */
	void AddGroup(const FText& Title);

	/** Adds a new row to the controls. The next buttons go there and share its width. */
	void AddRow();

	UWPSampleButton* AddButton(const FText& Label, const FSimpleDelegate& OnClicked, EWPSampleButtonStyle Style = EWPSampleButtonStyle::Secondary);

	void SetState(const FString& State);
	void AddMessage(const FString& Message);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TitleText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> DescriptionText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> ControlsBox;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USizeBox> StateSize;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> StateTitleText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> StateText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> MessagesPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> MessagesText;

	/** Class of the buttons. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples")
	TSubclassOf<UWPSampleButton> ButtonClass;

	/** Font of the group titles. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples")
	FSlateFontInfo GroupFont;

	/** Color of the group titles. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples")
	FLinearColor GroupColor = FLinearColor::Black;

	/** Messages that fit in the panel. The oldest ones are removed. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples", meta = (ClampMin = "1"))
	int32 MaxMessages = 18;

private:
	UPROPERTY(Transient)
	TObjectPtr<UHorizontalBox> CurrentRow;

	TArray<FString> Messages;
};
