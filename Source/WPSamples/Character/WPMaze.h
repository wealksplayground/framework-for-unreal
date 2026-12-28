// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Shared/WPSampleDemo.h"
#include "WPMaze.generated.h"

/** Guides the player to the treasure of a maze. The character is the third person Blueprint of the framework with a body. */
UCLASS()
class AWPMazeDemo : public AWPSampleDemo
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

	/** What the player looks for. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AActor> Treasure;

	/** Distance that finds the treasure. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", Units = "cm"))
	float FindDistance = 150.0f;

	/** Rotation of the camera at the start. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	FRotator InitialRotation = FRotator(-24.0f, 0.0f, 0.0f);
};
