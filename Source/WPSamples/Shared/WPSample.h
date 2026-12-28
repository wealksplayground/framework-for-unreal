// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WPSample.generated.h"

/** Base of the actor that runs each sample. It shows the cursor and lets the player use the interface and the world. */
UCLASS(Abstract)
class AWPSample : public AActor
{
	GENERATED_BODY()

public:
	AWPSample();

protected:
	virtual void BeginPlay() override;

	/** Name of the sample, as the screen shows it. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	FText Title;

	/** What the sample shows and how to use it. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (MultiLine = "true"))
	FText Description;
};
