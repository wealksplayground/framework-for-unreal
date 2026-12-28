// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "WPCharacterMovementComponent.generated.h"

/**
 * Broadcasts the normalized crouch transition progress, where 0 is fully
 * standing and 1 is fully crouched. Fed to head-bob / animation so the visual
 * crouch reads smoothly even though the collision capsule resizes instantly.
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FWPCrouchProgressSignature, float, Progress);

/**
 * Studio movement component derived from UCharacterMovementComponent, the engine
 * extension point for customizing character locomotion.
 *
 * CMC already resolves collide-and-slide, slopes, step-up, gravity, variable jump
 * and crouch. This subclass only gathers the properties that define the feel of the
 * character (under the WP|Movement category) and adds a smooth, progress-emitting
 * crouch.
 *
 * The WP|Movement properties are the authoritative tuning surface: they are
 * pushed onto the inherited CMC fields at BeginPlay (and live in the editor),
 * so edit these rather than the raw inherited speeds/accelerations.
 */
UCLASS(ClassGroup = (WP), meta = (BlueprintSpawnableComponent))
class WPFRAMEWORK_API UWPCharacterMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	UWPCharacterMovementComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Fired whenever the smooth crouch progress changes, in range [0 = standing, 1 = crouched]. */
	UPROPERTY(BlueprintAssignable, Category = "WP|Movement")
	FWPCrouchProgressSignature OnCrouchProgress;

	/**
	 * Swaps the ground speed between WalkSpeed and RunSpeed. Exposed so input or
	 * gameplay code can toggle sprinting without touching the inherited CMC fields.
	 */
	UFUNCTION(BlueprintCallable, Category = "WP|Movement")
	void SetSprinting(bool bNewSprinting);

	/** Returns true while the component is sprinting (ground speed clamped to RunSpeed). */
	UFUNCTION(BlueprintPure, Category = "WP|Movement")
	bool IsSprinting() const { return bWantsToSprint; }

	/** Current smooth crouch progress, in range [0 = standing, 1 = crouched]. */
	UFUNCTION(BlueprintPure, Category = "WP|Movement")
	float GetCrouchProgress() const { return CrouchProgress; }

	// --- Studio tuning surface (WP|Movement) -----------------------------

	/** Default ground speed while walking. Applied to MaxWalkSpeed. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Movement", meta = (ClampMin = "0.0", Units = "cm/s"))
	float WalkSpeed = 400.0f;

	/** Ground speed while sprinting (see SetSprinting). Applied to MaxWalkSpeed when sprinting. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Movement", meta = (ClampMin = "0.0", Units = "cm/s"))
	float RunSpeed = 650.0f;

	/** Ground speed while crouched. Applied to MaxWalkSpeedCrouched. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Movement", meta = (ClampMin = "0.0", Units = "cm/s"))
	float CrouchSpeed = 200.0f;

	/** Maximum ground acceleration. Applied to MaxAcceleration. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Movement", meta = (ClampMin = "0.0", Units = "cm/s^2"))
	float GroundAcceleration = 2048.0f;

	/** Braking deceleration applied when no input is given on the ground. Applied to BrakingDecelerationWalking. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Movement", meta = (ClampMin = "0.0", Units = "cm/s^2"))
	float GroundBraking = 2048.0f;

	/** Vertical launch speed of a jump. Applied to JumpZVelocity. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Movement", meta = (ClampMin = "0.0", Units = "cm/s"))
	float JumpVelocity = 450.0f;

	/** How long the jump can be held to extend its height (variable jump). Applied to JumpMaxHoldTime. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Movement", meta = (ClampMin = "0.0", Units = "s"))
	float JumpHoldTime = 0.2f;

	/** Directional control available while airborne, in range [0, 1]. Applied to AirControl. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Movement", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float AirControlAmount = 0.35f;

	/** Time the crouch progress (and the camera height driven by it) takes to go from standing to crouched. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Movement", meta = (ClampMin = "0.0", Units = "s"))
	float CrouchTransitionTime = 0.2f;

protected:
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

private:
	/** Pushes the WP|Movement tuning values onto the inherited CMC fields. */
	void ApplyStudioMovementTuning();

	/** Advances the crouch progress towards the native crouch state and broadcasts it. */
	void UpdateCrouchInterpolation(float DeltaTime);

	// True while sprinting; selects RunSpeed over WalkSpeed for MaxWalkSpeed.
	UPROPERTY()
	bool bWantsToSprint = false;

	// Normalized crouch state, driven toward the native crouch state each tick.
	float CrouchProgress = 0.0f;

	// Last progress broadcast; avoids redundant updates at rest.
	float LastAppliedCrouchProgress = -1.0f;
};
