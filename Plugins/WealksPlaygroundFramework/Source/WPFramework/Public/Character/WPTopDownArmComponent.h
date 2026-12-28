// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WPTopDownArmComponent.generated.h"

class USpringArmComponent;

/**
 * Smoothly changes the distance and the angles of a fixed top-down camera during the game.
 *
 * It drives the spring arm of the owner, which keeps the initial values. The arm already
 * smooths the follow (Camera Lag) and moves the focus point (Target Offset). It only ticks
 * while the arm moves.
 */
UCLASS(ClassGroup = (WP), meta = (BlueprintSpawnableComponent))
class WPFRAMEWORK_API UWPTopDownArmComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWPTopDownArmComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Changes the distance from the camera to the pawn, in centimeters. */
	UFUNCTION(BlueprintCallable, Category = "WP|Character")
	void SetArmLength(float NewArmLength);

	/** Changes the direction where the camera looks, in degrees around the vertical axis. */
	UFUNCTION(BlueprintCallable, Category = "WP|Character")
	void SetHorizontalAngle(float NewHorizontalAngle);

	/** Changes how much the camera looks down, from 1 (almost horizontal) to 89 degrees (almost vertical). */
	UFUNCTION(BlueprintCallable, Category = "WP|Character")
	void SetVerticalAngle(float NewVerticalAngle);

	/** Distance that the camera has or is going to. */
	UFUNCTION(BlueprintPure, Category = "WP|Character")
	float GetArmLength() const { return ArmLength; }

	/** Horizontal angle that the camera has or is going to. */
	UFUNCTION(BlueprintPure, Category = "WP|Character")
	float GetHorizontalAngle() const { return HorizontalAngle; }

	/** Vertical angle that the camera has or is going to. */
	UFUNCTION(BlueprintPure, Category = "WP|Character")
	float GetVerticalAngle() const { return VerticalAngle; }

	/** Smoothing time of the changes; 0 applies them at once. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Character", meta = (ClampMin = "0.0", Units = "s"))
	float SmoothTime = 0.2f;

private:
	TWeakObjectPtr<USpringArmComponent> SpringArm;

	// Values that the arm goes to.
	float ArmLength = 0.0f;
	float HorizontalAngle = 0.0f;
	float VerticalAngle = 0.0f;

	float ArmLengthVelocity = 0.0f;
	float HorizontalVelocity = 0.0f;
	float VerticalVelocity = 0.0f;
};
