// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Shared/WPSampleDemo.h"
#include "WPMuseum.generated.h"

class AWPObjectInspectorPawn;

/** Piece of the museum that can be clicked to look at it closely. */
UCLASS(Abstract)
class AWPExhibitItem : public AActor
{
	GENERATED_BODY()

public:
	AWPExhibitItem();

	/** Name of the piece. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	FText Title;

	/** Scale of the piece in front of the camera. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0"))
	float InspectionScale = 1.0f;
};

/** Brings the clicked piece in front of the camera and returns it to its place. */
UCLASS()
class AWPMuseumDemo : public AWPSampleDemo
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void BuildControls(UWPSampleDemoWidget& Controls) override;

	/** Pawn that shows the pieces. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AWPObjectInspectorPawn> Inspector;

	/** Location and rotation of the inspected piece. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AActor> InspectionPoint;

private:
	void PutBack();

	UFUNCTION()
	void HandleItemClicked(AActor* TouchedActor, FKey ButtonPressed);

	UFUNCTION()
	void HandleInspectionFinished();

	/** What the player saw before the inspection. */
	UPROPERTY(Transient)
	TObjectPtr<AActor> PreviousViewTarget;
};
