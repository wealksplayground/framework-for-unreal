// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Shared/WPSample.h"
#include "Shared/WPSampleOverviewWidget.h"
#include "WPSampleOverview.generated.h"

/** Base of the Overview samples, which call every operation of a module with a button. */
UCLASS(Abstract)
class AWPSampleOverview : public AWPSample
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

	/** Adds the buttons of the sample. */
	virtual void BuildControls(UWPSampleOverviewWidget& Controls) {}

	/** Text of the state panel. It is read every frame. */
	virtual FString GetState() const { return FString(); }

	/** Adds a line to the messages. */
	void AddMessage(const FString& Message);

	/** Adds a call and what it returned to the messages. */
	void AddMessage(const FString& Call, bool bResult);

	/** Screen of the sample. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TSubclassOf<UWPSampleOverviewWidget> WidgetClass;

	/** Title of the state panel. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	FText StateTitle;

	/** Height of the state panel, in pixels of a 1080p screen. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0"))
	float StateHeight = 200.0f;

	/** Shows the panel of the messages. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	bool bShowMessages = true;

private:
	UPROPERTY(Transient)
	TObjectPtr<UWPSampleOverviewWidget> Widget;
};
