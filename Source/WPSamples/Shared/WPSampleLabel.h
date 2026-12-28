// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/Actor.h"
#include "WPSampleLabel.generated.h"

class UTextBlock;
class UWidgetComponent;

/** Text of the labels of the world. */
UCLASS(Abstract)
class UWPSampleLabelWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void Setup(const FText& Text, const FLinearColor& Color, bool bBodyFont, float WrapWidth);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LabelText;

	/** Font of the labels. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples")
	FSlateFontInfo TitleFont;

	/** Font of the labels with longer texts, such as the ones on a screen. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples")
	FSlateFontInfo BodyFont;
};

/** Text placed in the world of a sample. */
UCLASS(Abstract)
class AWPSampleLabel : public AActor
{
	GENERATED_BODY()

public:
	AWPSampleLabel();

	virtual void OnConstruction(const FTransform& Transform) override;

	void SetText(const FText& NewText);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UWidgetComponent> WidgetComponent;

	/** Text of the label. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (MultiLine = "true"))
	FText Text;

	/** Color of the text. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	FLinearColor Color = FLinearColor::Black;

	/** Uses the font of the longer texts, aligned to the left. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	bool bBodyFont = false;

	/** Width where the lines break, in pixels of the widget. Zero keeps them whole. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0"))
	float WrapWidth = 0.0f;

private:
	void Refresh();
};
