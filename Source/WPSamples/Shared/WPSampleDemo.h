// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Shared/WPSample.h"
#include "Shared/WPSampleDemoWidget.h"
#include "WPSampleDemo.generated.h"

/** Base of the Demo samples, which solve a small case of a game with the part of the module that it needs. */
UCLASS(Abstract)
class AWPSampleDemo : public AWPSample
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	/** Adds the buttons of the sample. */
	virtual void BuildControls(UWPSampleDemoWidget& Controls) {}

	/** Shows the text at the top of the screen. */
	void SetBanner(const FString& Text);

	/** Screen of the sample. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TSubclassOf<UWPSampleDemoWidget> WidgetClass;

	UPROPERTY(Transient)
	TObjectPtr<UWPSampleDemoWidget> Widget;
};
