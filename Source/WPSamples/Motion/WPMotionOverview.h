// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Shared/WPSampleOverview.h"
#include "WPMotionOverview.generated.h"

class UCurveFloat;
class USplineComponent;
class UTimelineComponent;

/** Actor moved by a timeline of the engine, with a curve: along a spline, to a rotation or to a scale. */
UCLASS(Abstract)
class AWPTimelineMotion : public AActor
{
	GENERATED_BODY()

public:
	AWPTimelineMotion();

	/** Notifies the end of the movement, or each lap when it loops. */
	FSimpleDelegate OnFinished;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<USceneComponent> Item;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<USplineComponent> Path;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UTimelineComponent> Timeline;

	/** Progress of the movement, from 0 to 1, in one second. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TObjectPtr<UCurveFloat> Curve;

	/** Duration of the movement. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.01", Units = "s"))
	float Duration = 1.0f;

	/** Starts again when it ends. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	bool bLoop = false;

	/** Moves the item along the path. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	bool bFollowPath = false;

	/** Rotation at the end of the movement. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (EditCondition = "!bFollowPath"))
	FRotator FinalRotation = FRotator::ZeroRotator;

	/** Scale at the end of the movement. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0"))
	float FinalScale = 1.0f;

private:
	UFUNCTION()
	void HandleProgress(float Alpha);

	UFUNCTION()
	void HandleFinished();
};

/** Actor of the sample with its place. */
USTRUCT()
struct FWPMotionExhibit
{
	GENERATED_BODY()

	/** Actor that moves. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TSubclassOf<AActor> ActorClass;

	/** Optional actor that goes with it: the target of its component, or the marks of its path. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TSubclassOf<AActor> CompanionClass;

	/** Place of both actors. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TObjectPtr<AActor> Stand;

	/** Location of the actor from its place, in centimeters. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	FVector ActorOffset = FVector::ZeroVector;

	/** Location of the companion from its place, in centimeters. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	FVector CompanionOffset = FVector::ZeroVector;
};

/** Exhibits that appear at the same time. */
USTRUCT()
struct FWPMotionFamily
{
	GENERATED_BODY()

	/** Text of its button. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	FText Title;

	/** Whether the movements are components of the framework or of the engine. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	bool bFramework = true;

	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TArray<FWPMotionExhibit> Exhibits;

	/** Time until its movements start again, for the ones that never stop. Zero never restarts them. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", Units = "s"))
	float RestartInterval = 0.0f;
};

/** Shows the movements of the framework next to the ones of the engine. Each family appears and disappears with its button. */
UCLASS()
class AWPMotionOverview : public AWPSampleOverview
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void BuildControls(UWPSampleOverviewWidget& Controls) override;
	virtual FString GetState() const override;

	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TArray<FWPMotionFamily> Families;

	/** Events that fit in the panel. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "1"))
	int32 MaxEvents = 5;

private:
	void Toggle(int32 Family);
	void Show(int32 Family);
	void Hide(int32 Family);
	void Subscribe(AActor& Actor);
	void AddEvent(FString Event);

	UFUNCTION()
	void HandleInterpToStop(const FHitResult& ImpactResult, float Time);

	UFUNCTION()
	void HandleInterpToReverse(const FHitResult& ImpactResult, float Time);

	UFUNCTION()
	void HandleInterpToReset(const FHitResult& ImpactResult, float Time);

	struct FActiveFamily
	{
		TWeakObjectPtr<UWPSampleButton> Button;
		TArray<TWeakObjectPtr<AActor>> Actors;
		FTimerHandle RestartTimer;
		bool bVisible = false;
	};

	TArray<FActiveFamily> ActiveFamilies;
	TArray<FString> Events;
};
