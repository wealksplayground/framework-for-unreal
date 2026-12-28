// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Styling/SlateTypes.h"
#include "WPSampleButton.generated.h"

class UButton;
class UTextBlock;

/** Looks of the buttons of the samples. */
UENUM(BlueprintType)
enum class EWPSampleButtonStyle : uint8
{
	Secondary,
	Primary,
	Dark
};

/** Brushes and label color of one of the looks. */
USTRUCT(BlueprintType)
struct FWPSampleButtonLook
{
	GENERATED_BODY()

	/** Brushes of the button. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Samples")
	FButtonStyle Button;

	/** Color of the label. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Samples")
	FLinearColor LabelColor = FLinearColor::Black;
};

/** Button of the samples. It can also be one of the options of a choice, where the active one is red. */
UCLASS(Abstract)
class UWPSampleButton : public UUserWidget
{
	GENERATED_BODY()

public:
	void Setup(const FText& InLabel, EWPSampleButtonStyle InStyle, const FSimpleDelegate& InOnClicked);

	/** Marks the button as the active option of a choice: it is red and ignores the clicks. */
	void SetActive(bool bNewActive);

	/** Marks the button as switched on: it is red, and a click can switch it off. */
	void SetHighlighted(bool bNewHighlighted);

	/** Disables the options that do not apply at the moment. */
	void SetAvailable(bool bNewAvailable);

	void SetLabel(const FText& InLabel);

protected:
	virtual void NativeOnInitialized() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Label;

	/** Brushes and color of each look. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "WP|Samples")
	TMap<EWPSampleButtonStyle, FWPSampleButtonLook> Looks;

private:
	void ApplyLook(EWPSampleButtonStyle NewStyle);

	UFUNCTION()
	void HandleClicked();

	EWPSampleButtonStyle Style = EWPSampleButtonStyle::Secondary;
	TOptional<EWPSampleButtonStyle> CurrentStyle;
	FSimpleDelegate OnClicked;
};
