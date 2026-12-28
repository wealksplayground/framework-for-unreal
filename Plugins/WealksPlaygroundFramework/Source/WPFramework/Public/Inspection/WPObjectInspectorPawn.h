// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Inspection/WPInspectNavigation.h"
#include "Inspection/WPInspectorConfiguration.h"
#include "Inspection/WPInspectorState.h"
#include "WPObjectInspectorPawn.generated.h"

class UCameraComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

/** Broadcast when an inspection begins, at the start of StartInspection. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FWPInspectionStartedSignature);

/** Broadcast when an inspection ends after the object has returned to its original pose (or was aborted). */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FWPInspectionFinishedSignature);

/**
 * Controllable pawn that drives an object inspection: it eases a target actor
 * from its original pose to a fixed inspection anchor and, while inspecting, lets
 * the player rotate, zoom, and pan the object according to the enabled
 * EWPInspectNavigation flags. When the inspection ends the object eases back to
 * its original pose.
 *
 * It is a pawn so that possession decides who receives the input:
 * - To begin, possess this pawn with the player controller and call
 *   StartInspection. The previous character stops receiving input.
 * - On OnInspectionFinished, possess the original pawn again.
 * Both steps belong to the game, for example to its game mode or player controller.
 *
 * Transitions interpolate linearly over TransitionDuration (Lerp position/scale,
 * Slerp rotation). While inspecting, each channel eases toward its target with
 * frame-rate-independent exponential smoothing. If the inspected actor is
 * destroyed mid-inspection the pawn aborts, broadcasting OnInspectionFinished so
 * the consumer can unpossess it.
 */
UCLASS(ClassGroup = (WP))
class WPFRAMEWORK_API AWPObjectInspectorPawn : public APawn
{
	GENERATED_BODY()

public:
	AWPObjectInspectorPawn();

	virtual void Tick(float DeltaTime) override;

	/** Broadcast when an inspection begins. */
	UPROPERTY(BlueprintAssignable, Category = "WP|Inspection")
	FWPInspectionStartedSignature OnInspectionStarted;

	/** Broadcast when an inspection ends or is aborted. */
	UPROPERTY(BlueprintAssignable, Category = "WP|Inspection")
	FWPInspectionFinishedSignature OnInspectionFinished;

	/** Inspection settings: allowed interactions, transition duration, smoothing, and value ranges. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Inspection")
	FWPInspectorConfiguration Configuration;

	/**
	 * Begins inspecting the given actor, easing it from its current world pose
	 * toward the inspection anchor. Only valid from the None state; the original
	 * pose is captured so the actor can be restored when the inspection ends.
	 */
	UFUNCTION(BlueprintCallable, Category = "WP|Inspection")
	void StartInspection(AActor* Object, FVector AnchorLocation, FRotator AnchorRotation, FVector AnchorScale);

	/** Ends the current inspection, easing the object back to its original pose. */
	UFUNCTION(BlueprintCallable, Category = "WP|Inspection")
	void EndInspection();

	/** Accumulates a rotation input for the object. Ignored unless rotation is enabled in the configuration. */
	UFUNCTION(BlueprintCallable, Category = "WP|Inspection")
	void SetRotationInput(FVector2D Input);

	/** Accumulates a zoom input for the object. Ignored unless zoom is enabled in the configuration. */
	UFUNCTION(BlueprintCallable, Category = "WP|Inspection")
	void SetZoomInput(float Input);

	/** Accumulates a pan input for the object. Ignored unless pan is enabled in the configuration. */
	UFUNCTION(BlueprintCallable, Category = "WP|Inspection")
	void SetPanInput(FVector2D Input);

	/** Current lifecycle phase of the inspection. */
	UFUNCTION(BlueprintPure, Category = "WP|Inspection")
	EWPInspectorState GetState() const { return State; }

protected:
	virtual void PawnClientRestart() override;
	virtual void NotifyControllerChanged() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	/** Camera the possessing controller views the inspected object through. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Inspection")
	TObjectPtr<UCameraComponent> InspectionCamera;

	// --- Enhanced Input (assets assigned in the editor / Blueprint) ------

	/** Mapping context added for the local player while this pawn is possessed. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Input")
	TObjectPtr<UInputMappingContext> InspectMappingContext;

	/** 2D rotate axis driving SetRotationInput. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Input")
	TObjectPtr<UInputAction> RotateAction;

	/** 1D zoom axis driving SetZoomInput. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Input")
	TObjectPtr<UInputAction> ZoomAction;

	/** 2D pan axis driving SetPanInput. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Input")
	TObjectPtr<UInputAction> PanAction;

private:
	// Adds InspectMappingContext to the local player's Enhanced Input subsystem.
	void AddInspectMappingContext();

	// Removes InspectMappingContext from the local player that is losing this pawn.
	void RemoveInspectMappingContext(AController* OldController);

	// Input handlers bound in SetupPlayerInputComponent.
	void OnRotate(const FInputActionValue& Value);
	void OnZoom(const FInputActionValue& Value);
	void OnPan(const FInputActionValue& Value);

	// Per-state tick steps.
	void UpdateStarting(float DeltaTime);
	void UpdateInspecting(float DeltaTime);
	void UpdateFinishing(float DeltaTime);

	// Closes the inspection when the inspected actor was destroyed mid-inspection.
	void AbortInspection();

	// Recomputes the target pose channels from the accumulated input and the anchor pose.
	void UpdateTargetRotation();
	void UpdateTargetZoom();
	void UpdateTargetPan();

	// Writes a world pose onto the inspected actor.
	void ApplyPose(const FVector& Location, const FQuat& NewRotation, const FVector& Scale) const;

	// Actor currently being inspected; null while idle.
	UPROPERTY()
	TObjectPtr<AActor> InspectedObject;

	// Current lifecycle phase.
	EWPInspectorState State = EWPInspectorState::None;

	// Transition timer: counts up while Starting, down while Finishing.
	float Transition = 0.0f;

	// Pose the object rests at and returns to (captured when the inspection starts).
	FVector OriginalLocation = FVector::ZeroVector;
	FQuat OriginalRotation = FQuat::Identity;
	FVector OriginalScale = FVector::OneVector;

	// Inspection anchor pose; on EndInspection it is reused as the pose to ease back from.
	FVector InspectLocation = FVector::ZeroVector;
	FQuat InspectRotation = FQuat::Identity;
	FVector InspectScale = FVector::OneVector;

	// Smoothed targets the inspected object eases toward while inspecting.
	FVector TargetLocation = FVector::ZeroVector;
	FQuat TargetRotation = FQuat::Identity;
	FVector TargetScale = FVector::OneVector;

	// Accumulated input: rotation (pitch, yaw) in degrees, pan offset, uniform zoom offset.
	FVector2D Rotation = FVector2D::ZeroVector;
	FVector2D Pan = FVector2D::ZeroVector;
	float Zoom = 0.0f;
};
