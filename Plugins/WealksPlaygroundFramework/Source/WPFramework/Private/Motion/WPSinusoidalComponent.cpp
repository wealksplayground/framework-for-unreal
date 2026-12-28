// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Motion/WPSinusoidalComponent.h"

#include "GameFramework/Actor.h"
#include "WPFramework.h"

UWPSinusoidalComponent::UWPSinusoidalComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UWPSinusoidalComponent::BeginPlay()
{
	Super::BeginPlay();

	TargetRoot = GetOwner() != nullptr ? GetOwner()->GetRootComponent() : nullptr;
	if (TargetRoot == nullptr)
	{
		UE_LOG(LogWP, Warning, TEXT("UWPSinusoidalComponent on %s has no root component to drive."), *GetNameSafe(GetOwner()));
		return;
	}

	NormalizedDirection = Direction.GetSafeNormal();

	// Capture the resting local pose so the oscillation is always relative to it.
	BasePosition = TargetRoot->GetRelativeLocation();
	BaseRotation = TargetRoot->GetRelativeRotation();
	BaseScale = TargetRoot->GetRelativeScale3D();
}

void UWPSinusoidalComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (TargetRoot == nullptr)
	{
		return;
	}

	const float Displacement = CalculateDisplacement(DeltaTime);

	switch (Channel)
	{
	case EWPSinusoidalChannel::Position:
		TargetRoot->SetRelativeLocation(BasePosition + Displacement * NormalizedDirection);
		break;

	case EWPSinusoidalChannel::Rotation:
	{
		// X, Y and Z are degrees of roll, pitch and yaw, applied in the space of the base rotation.
		const FQuat DeltaRotation = FRotator::MakeFromEuler(NormalizedDirection * Displacement).Quaternion();
		TargetRoot->SetRelativeRotation(BaseRotation.Quaternion() * DeltaRotation);
		break;
	}

	case EWPSinusoidalChannel::Scale:
		TargetRoot->SetRelativeScale3D(BaseScale + Displacement * NormalizedDirection);
		break;
	}
}

float UWPSinusoidalComponent::CalculateDisplacement(float DeltaTime)
{
	// Phase advances in degrees and wraps at 360.
	Phase += Speed * DeltaTime;
	if (Phase >= 360.0f)
	{
		Phase -= 360.0f;
	}

	const float SinValue = FMath::Sin(FMath::DegreesToRadians(Phase));
	return (bOneSided ? (1.0f + SinValue) * 0.5f : SinValue) * Amplitude;
}
