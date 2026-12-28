// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Character/WPCharacterMovementComponent.h"
#include "WPCharacterBase.generated.h"

class UInputAction;
class UInputMappingContext;
class USceneComponent;
class UWPCharacterMovementComponent;
struct FInputActionValue;

/** Fired when the character jumps. Parameter-less hook for head-bob / animation triggers. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FWPJumpedSignature);

/**
 * Camera-agnostic character base for the Wealk's Playground framework.
 *
 * Deliberately owns NO camera: it adds neither UCameraComponent nor
 * USpringArmComponent. The four studio variants (FirstPerson, ThirdPerson,
 * Shoulder, TopDown) are authored as Blueprints that mount their own camera rig
 * on the exposed CameraAnchor, so the camera layer stays interchangeable without
 * touching this class.
 *
 * Provides the shared core: the derived UWPCharacterMovementComponent, a camera
 * mount point, movement/anim state (GetNormalizedSpeed, IsGrounded), gameplay
 * events (OnJumpedEvent, OnCrouchProgress) and Enhanced Input binding. Input
 * assets are referenced here but assigned in the editor / Blueprint defaults.
 */
UCLASS(Abstract)
class WPFRAMEWORK_API AWPCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	AWPCharacterBase(const FObjectInitializer& ObjectInitializer);

	// --- Camera / anim state (consumed by the Blueprint camera rigs) -----

	/** Horizontal speed normalized by the current max speed, in range [0, 1]. Feeds head-bob and locomotion blends. */
	UFUNCTION(BlueprintPure, Category = "WP|Character")
	float GetNormalizedSpeed() const;

	/** Returns true while the character is moving on the ground. */
	UFUNCTION(BlueprintPure, Category = "WP|Character")
	bool IsGrounded() const;

	/** Convenience accessor for the strongly-typed studio movement component. */
	UFUNCTION(BlueprintPure, Category = "WP|Character")
	UWPCharacterMovementComponent* GetWPCharacterMovement() const;

	// --- Events (feed head-bob / animation triggers) ---------------------

	/** Broadcast when the character jumps. */
	UPROPERTY(BlueprintAssignable, Category = "WP|Character")
	FWPJumpedSignature OnJumpedEvent;

	/** Re-exposes the movement component's crouch progress [0 = standing, 1 = crouched] on the character for convenience. */
	UPROPERTY(BlueprintAssignable, Category = "WP|Character")
	FWPCrouchProgressSignature OnCrouchProgress;

protected:
	virtual void BeginPlay() override;
	virtual void PawnClientRestart() override;
	virtual void NotifyControllerChanged() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void OnJumped_Implementation() override;
	virtual void OnStartCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust) override;
	virtual void OnEndCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust) override;

	// --- Camera mount ----------------------------------------------------

	/** Mount point the Blueprint camera rigs attach their SpringArm / Camera to. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Character")
	TObjectPtr<USceneComponent> CameraAnchor;

	/** The camera never turns with the look input, as in a top-down view. Forward is where the camera looks, whatever the control rotation is. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "WP|Character")
	bool bFixedCamera = false;

	// --- Look (ignored with a fixed camera) ------------------------------

public:
	/** Multiplies the look input of the mouse and the stick. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Look", meta = (ClampMin = "0.0"))
	float LookSensitivity = 1.0f;

	/** Inverts the vertical look input. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Look")
	bool bInvertLookY = false;

protected:
	/** Lowest angle of the view; negative values look down. It is applied on possession. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "WP|Look", meta = (ClampMin = "-89.9", ClampMax = "89.9", Units = "deg"))
	float MinLookPitch = -80.0f;

	/** Highest angle of the view; positive values look up. It is applied on possession. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "WP|Look", meta = (ClampMin = "-89.9", ClampMax = "89.9", Units = "deg"))
	float MaxLookPitch = 80.0f;

	/** Keeps the view between MinLookYaw and MaxLookYaw. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "WP|Look")
	bool bLimitLookYaw = false;

	/** Leftmost angle of the view, in world space. It is applied on possession. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "WP|Look", meta = (EditCondition = "bLimitLookYaw", ClampMin = "-180.0", ClampMax = "180.0", Units = "deg"))
	float MinLookYaw = -90.0f;

	/** Rightmost angle of the view, in world space. It is applied on possession. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "WP|Look", meta = (EditCondition = "bLimitLookYaw", ClampMin = "-180.0", ClampMax = "180.0", Units = "deg"))
	float MaxLookYaw = 90.0f;

	// --- Enhanced Input (assets assigned in the editor / Blueprint) ------

	/** Mapping context added for the locally controlled player on possession. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	/** 2D move axis (camera-relative on the ground plane). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Input")
	TObjectPtr<UInputAction> MoveAction;

	/** 2D look axis (yaw / pitch). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Input")
	TObjectPtr<UInputAction> LookAction;

	/** Jump action (hold to extend the jump via JumpMaxHoldTime). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Input")
	TObjectPtr<UInputAction> JumpAction;

	/** Crouch action (hold to crouch). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Input")
	TObjectPtr<UInputAction> CrouchAction;

	/** Sprint action (hold to sprint). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Input")
	TObjectPtr<UInputAction> SprintAction;

private:
	// Adds DefaultMappingContext to the local player's Enhanced Input subsystem.
	void AddDefaultMappingContext();

	// Removes DefaultMappingContext from the local player that is losing this pawn.
	void RemoveDefaultMappingContext(AController* OldController);

	// Gives the look limits to the camera manager of the local player, which applies them.
	void ApplyLookLimits();

	// Gives the camera manager its own limits back, for the next pawn.
	void ResetLookLimits(AController* OldController);

	// Input handlers bound in SetupPlayerInputComponent.
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void JumpStarted();
	void JumpCompleted();
	void CrouchStarted();
	void CrouchCompleted();
	void SprintStarted();
	void SprintCompleted();

	// Smooths the CameraAnchor height and re-broadcasts the progress through OnCrouchProgress.
	UFUNCTION()
	void HandleCrouchProgress(float Progress);

	// Standing CameraAnchor relative Z, cached at BeginPlay. CrouchedEyeHeight is its crouched counterpart.
	float StandingCameraZ = 0.0f;

	// How far the last crouch change moved the capsule center away from the camera (positive = down).
	// Zero while airborne, where the capsule resizes in place.
	float CrouchCapsuleShift = 0.0f;
};
