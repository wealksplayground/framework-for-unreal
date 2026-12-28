// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Motion/WPWanderComponent.h"

#include "GameFramework/Actor.h"
#include "WPFramework.h"

UWPWanderComponent::UWPWanderComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	// Tick follows the activation state: without auto-activation the component would
	// tick while inactive and Deactivate, a no-op on inactive components, could not stop it.
	PrimaryComponentTick.bStartWithTickEnabled = false;
	bAutoActivate = true;
}

void UWPWanderComponent::BeginPlay()
{
	Super::BeginPlay();

	CaptureOriginAndRetarget();
}

void UWPWanderComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (IsActive())
	{
		RestoreOriginalLocation();
	}

	Super::EndPlay(EndPlayReason);
}

void UWPWanderComponent::Activate(bool bReset)
{
	const bool bWasActive = IsActive();
	Super::Activate(bReset);

	// Wander around the pose the owner has when the component is activated again. Skipped
	// while already active (the pose is displaced, so the origin would drift) and before
	// BeginPlay, which captures it.
	if (!bWasActive && HasBegunPlay())
	{
		CaptureOriginAndRetarget();
	}
}

void UWPWanderComponent::Deactivate()
{
	if (IsActive())
	{
		RestoreOriginalLocation();
	}

	Super::Deactivate();
}

void UWPWanderComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (TargetRoot == nullptr)
	{
		return;
	}

	// Constant-speed approach, without easing.
	const FVector NewLocation = FMath::VInterpConstantTo(TargetRoot->GetRelativeLocation(), TargetLocation, DeltaTime, Speed);
	TargetRoot->SetRelativeLocation(NewLocation);

	if ((NewLocation - TargetLocation).IsNearlyZero())
	{
		TargetLocation = PickTargetLocation();
	}
}

void UWPWanderComponent::CaptureOriginAndRetarget()
{
	TargetRoot = GetOwner() != nullptr ? GetOwner()->GetRootComponent() : nullptr;
	if (TargetRoot == nullptr)
	{
		UE_LOG(LogWP, Warning, TEXT("UWPWanderComponent on %s has no root component to drive."), *GetNameSafe(GetOwner()));
		return;
	}

	OriginalLocation = TargetRoot->GetRelativeLocation();
	TargetLocation = PickTargetLocation();
}

void UWPWanderComponent::RestoreOriginalLocation()
{
	if (TargetRoot != nullptr)
	{
		TargetRoot->SetRelativeLocation(OriginalLocation);
	}
}

FVector UWPWanderComponent::PickTargetLocation() const
{
	const EWPAxis Frozen = static_cast<EWPAxis>(FrozenAxes);
	FVector Offset = FMath::VRand() * Radius;

	if (EnumHasAnyFlags(Frozen, EWPAxis::X))
	{
		Offset.X = 0.0f;
	}
	if (EnumHasAnyFlags(Frozen, EWPAxis::Y))
	{
		Offset.Y = 0.0f;
	}
	if (EnumHasAnyFlags(Frozen, EWPAxis::Z))
	{
		Offset.Z = 0.0f;
	}

	return OriginalLocation + Offset;
}
