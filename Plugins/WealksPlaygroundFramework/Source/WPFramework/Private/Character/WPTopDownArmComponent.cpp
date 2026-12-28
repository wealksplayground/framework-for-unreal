// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Character/WPTopDownArmComponent.h"

#include "GameFramework/Actor.h"
#include "GameFramework/SpringArmComponent.h"
#include "WPFramework.h"

UWPTopDownArmComponent::UWPTopDownArmComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UWPTopDownArmComponent::BeginPlay()
{
	Super::BeginPlay();

	SpringArm = GetOwner()->FindComponentByClass<USpringArmComponent>();
	if (!SpringArm.IsValid())
	{
		UE_LOG(LogWP, Warning, TEXT("UWPTopDownArmComponent on %s needs a spring arm."), *GetNameSafe(GetOwner()));
		return;
	}

	const FRotator Rotation = SpringArm->GetRelativeRotation();
	ArmLength = SpringArm->TargetArmLength;
	HorizontalAngle = Rotation.Yaw;
	VerticalAngle = -Rotation.Pitch;
}

void UWPTopDownArmComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!SpringArm.IsValid())
	{
		SetComponentTickEnabled(false);
		return;
	}

	// The horizontal angle goes to its target as a difference, so that it takes the shortest way.
	const FRotator Rotation = SpringArm->GetRelativeRotation();
	float Length = SpringArm->TargetArmLength;
	float Vertical = -Rotation.Pitch;
	float Difference = FRotator::NormalizeAxis(Rotation.Yaw - HorizontalAngle);
	FMath::CriticallyDampedSmoothing(Length, ArmLengthVelocity, ArmLength, 0.0f, DeltaTime, SmoothTime);
	FMath::CriticallyDampedSmoothing(Vertical, VerticalVelocity, VerticalAngle, 0.0f, DeltaTime, SmoothTime);
	FMath::CriticallyDampedSmoothing(Difference, HorizontalVelocity, 0.0f, 0.0f, DeltaTime, SmoothTime);

	if (FMath::IsNearlyEqual(Length, ArmLength, 0.1f) && FMath::IsNearlyEqual(Vertical, VerticalAngle, 0.01f) && FMath::IsNearlyZero(Difference, 0.01f))
	{
		Length = ArmLength;
		Vertical = VerticalAngle;
		Difference = 0.0f;
		ArmLengthVelocity = VerticalVelocity = HorizontalVelocity = 0.0f;
		SetComponentTickEnabled(false);
	}

	SpringArm->TargetArmLength = Length;
	SpringArm->SetRelativeRotation(FRotator(-Vertical, HorizontalAngle + Difference, Rotation.Roll));
}

void UWPTopDownArmComponent::SetArmLength(float NewArmLength)
{
	ArmLength = FMath::Max(NewArmLength, 0.0f);
	SetComponentTickEnabled(true);
}

void UWPTopDownArmComponent::SetHorizontalAngle(float NewHorizontalAngle)
{
	HorizontalAngle = FRotator::NormalizeAxis(NewHorizontalAngle);
	SetComponentTickEnabled(true);
}

void UWPTopDownArmComponent::SetVerticalAngle(float NewVerticalAngle)
{
	// Straight down, the arm would lose the direction where it looks.
	VerticalAngle = FMath::Clamp(NewVerticalAngle, 1.0f, 89.0f);
	SetComponentTickEnabled(true);
}
