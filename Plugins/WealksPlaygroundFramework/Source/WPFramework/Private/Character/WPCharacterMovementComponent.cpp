// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Character/WPCharacterMovementComponent.h"

#include "GameFramework/Character.h"
#include "WPFramework.h"

UWPCharacterMovementComponent::UWPCharacterMovementComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// Studio defaults; adjustable per character in the WP|Movement category or in
	// the derived Blueprint. The WP|Movement properties are the tuning surface and
	// are pushed onto the inherited CMC fields in ApplyStudioMovementTuning().
	ApplyStudioMovementTuning();

	// Crouch: enabled and sized here. The capsule resize stays native (correct
	// collision and ceiling checks); only the broadcast progress is smoothed.
	NavAgentProps.bCanCrouch = true;
	SetCrouchedHalfHeight(50.0f);

	// Floor interaction defaults the studio relies on.
	MaxStepHeight = 45.0f;
	SetWalkableFloorAngle(45.0f);
	GroundFriction = 8.0f;
	BrakingDecelerationFalling = 0.0f;
}

void UWPCharacterMovementComponent::BeginPlay()
{
	Super::BeginPlay();

	// Re-apply so Blueprint-overridden tuning reaches the inherited fields.
	ApplyStudioMovementTuning();
}

void UWPCharacterMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	UpdateCrouchInterpolation(DeltaTime);
}

void UWPCharacterMovementComponent::SetSprinting(bool bNewSprinting)
{
	bWantsToSprint = bNewSprinting;
	MaxWalkSpeed = bWantsToSprint ? RunSpeed : WalkSpeed;
}

#if WITH_EDITOR
void UWPCharacterMovementComponent::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	// Keep the inherited fields in sync while tuning in the editor.
	ApplyStudioMovementTuning();
}
#endif

void UWPCharacterMovementComponent::ApplyStudioMovementTuning()
{
	MaxWalkSpeed = bWantsToSprint ? RunSpeed : WalkSpeed;
	MaxWalkSpeedCrouched = CrouchSpeed;
	MaxAcceleration = GroundAcceleration;
	BrakingDecelerationWalking = GroundBraking;
	JumpZVelocity = JumpVelocity;
	AirControl = AirControlAmount;

	// JumpMaxHoldTime lives on ACharacter (variable-height jump), so it is pushed
	// onto the owner once it is available (null in the component constructor).
	if (ACharacter* OwningCharacter = GetCharacterOwner())
	{
		OwningCharacter->JumpMaxHoldTime = JumpHoldTime;
	}
}

void UWPCharacterMovementComponent::UpdateCrouchInterpolation(float DeltaTime)
{
	ACharacter* OwningCharacter = GetCharacterOwner();
	if (OwningCharacter == nullptr)
	{
		return;
	}

	// Native crouch drives the target: while blocked from standing up (ceiling),
	// IsCrouching() stays true, so the smoothing holds the crouched pose.
	const float TargetProgress = IsCrouching() ? 1.0f : 0.0f;
	if (CrouchTransitionTime > KINDA_SMALL_NUMBER)
	{
		const float InterpSpeed = 1.0f / CrouchTransitionTime;
		CrouchProgress = FMath::FInterpConstantTo(CrouchProgress, TargetProgress, DeltaTime, InterpSpeed);
	}
	else
	{
		CrouchProgress = TargetProgress;
	}

	// Skip redundant work once the pose has settled.
	if (FMath::IsNearlyEqual(CrouchProgress, LastAppliedCrouchProgress))
	{
		return;
	}
	LastAppliedCrouchProgress = CrouchProgress;

	// The mesh offset stays native: ACharacter moves it together with the capsule so
	// the feet never leave the floor. Listeners smooth the camera and animation.
	OnCrouchProgress.Broadcast(CrouchProgress);
}
