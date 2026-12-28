// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Shared/WPSampleOverview.h"
#include "WPInspectionOverview.generated.h"

enum class EWPInspectNavigation : uint8;
class AWPObjectInspectorPawn;

/** Inspects an object and changes the settings of the inspector while it is in use. */
UCLASS()
class AWPInspectionOverview : public AWPSampleOverview
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void BuildControls(UWPSampleOverviewWidget& Controls) override;
	virtual FString GetState() const override;

	/** Pawn that shows the object. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AWPObjectInspectorPawn> Inspector;

	/** Object to inspect. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AActor> InspectedActor;

	/** Location, rotation and scale of the object while it is inspected. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AActor> InspectionPoint;

private:
	void StartInspection();
	void EndInspection();
	void ToggleNavigation(EWPInspectNavigation Navigation);
	void ToggleLimits();
	void ToggleInvertPitch();
	void ToggleInvertYaw();
	void SetSmoothing(float Smoothing);
	bool IsNavigationEnabled(EWPInspectNavigation Navigation) const;

	// What is switched on is red, and only the call that applies can be pressed.
	void RefreshButtons();

	UFUNCTION()
	void HandleInspectionStarted();

	UFUNCTION()
	void HandleInspectionFinished();

	UPROPERTY(Transient)
	TObjectPtr<UWPSampleButton> StartButton;

	UPROPERTY(Transient)
	TObjectPtr<UWPSampleButton> EndButton;

	UPROPERTY(Transient)
	TMap<EWPInspectNavigation, TObjectPtr<UWPSampleButton>> NavigationButtons;

	UPROPERTY(Transient)
	TObjectPtr<UWPSampleButton> LimitsButton;

	UPROPERTY(Transient)
	TObjectPtr<UWPSampleButton> InvertPitchButton;

	UPROPERTY(Transient)
	TObjectPtr<UWPSampleButton> InvertYawButton;

	UPROPERTY(Transient)
	TMap<float, TObjectPtr<UWPSampleButton>> SmoothingButtons;

	/** What the player saw before the inspection. */
	UPROPERTY(Transient)
	TObjectPtr<AActor> PreviousViewTarget;
};
