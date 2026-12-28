// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WPShoulderSwapComponent.generated.h"

class APawn;
class UInputAction;
class USpringArmComponent;

/**
 * Moves the camera of an over-the-shoulder pawn from one shoulder to the other.
 *
 * It mirrors the Y of the SocketOffset of the owner's spring arm, so the arm keeps
 * defining how far the camera is from the center. It only ticks while the camera moves.
 */
UCLASS(ClassGroup = (WP), meta = (BlueprintSpawnableComponent))
class WPFRAMEWORK_API UWPShoulderSwapComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWPShoulderSwapComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Moves the camera to the other shoulder. */
	UFUNCTION(BlueprintCallable, Category = "WP|Character")
	void SwapShoulder();

	/** Moves the camera to the right shoulder, or to the left one. */
	UFUNCTION(BlueprintCallable, Category = "WP|Character")
	void SetRightShoulder(bool bNewRightShoulder);

	/** Returns true when the camera is on the right shoulder, or on its way there. */
	UFUNCTION(BlueprintPure, Category = "WP|Character")
	bool IsRightShoulder() const { return bRightShoulder; }

	/** Shoulder of the camera when the game starts. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "WP|Character")
	bool bStartRightShoulder = true;

	/** Smoothing time of the change of shoulder; 0 changes it at once. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Character", meta = (ClampMin = "0.0", Units = "s"))
	float SwapSmoothTime = 0.25f;

	/** Action that swaps the shoulder. Its mapping context is the one of the character. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "WP|Input")
	TObjectPtr<UInputAction> SwapAction;

private:
	UFUNCTION()
	void HandleRestarted(APawn* Pawn);

	// Binds SwapAction to the input of the owner, which loses its bindings with each possession.
	void BindInput();

	TWeakObjectPtr<USpringArmComponent> SpringArm;

	// Distance to the center, taken from the spring arm.
	double SideOffset = 0.0;
	double OffsetVelocity = 0.0;
	bool bRightShoulder = true;
};
