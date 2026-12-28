// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Character/WPCameraRecenterComponent.h"

#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"

UWPCameraRecenterComponent::UWPCameraRecenterComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UWPCameraRecenterComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	const APawn* Pawn = GetOwner<APawn>();
	AController* Controller = Pawn != nullptr ? Pawn->GetController() : nullptr;
	if (!bRecenter || Controller == nullptr || !Controller->IsLocalPlayerController())
	{
		IdleTime = 0.0f;
		YawVelocity = 0.0;
		return;
	}

	FRotator Rotation = Controller->GetControlRotation();
	if (!Rotation.Equals(LastRotation, 0.01))
	{
		IdleTime = 0.0f;
		YawVelocity = 0.0;
	}
	LastRotation = Rotation;

	IdleTime += DeltaTime;
	if (IdleTime < RecenterDelay)
	{
		return;
	}

	// The difference goes to zero, so that the camera takes the shortest way.
	const double PawnYaw = Pawn->GetActorRotation().Yaw;
	double Difference = FRotator::NormalizeAxis(Rotation.Yaw - PawnYaw);
	FMath::CriticallyDampedSmoothing(Difference, YawVelocity, 0.0, 0.0, DeltaTime, RecenterSmoothTime);
	Rotation.Yaw = PawnYaw + Difference;
	Controller->SetControlRotation(Rotation);
	LastRotation = Controller->GetControlRotation();
}
