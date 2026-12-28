// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Detection/WPOrientationDetectionStrategy.h"

#include "GameFramework/Actor.h"

bool UWPOrientationDetectionStrategy::AcceptCandidate(const AActor* Owner, const AActor* Candidate) const
{
	if (!Super::AcceptCandidate(Owner, Candidate))
	{
		return false;
	}

	// Flatten the owner's forward onto the horizontal plane; a degenerate forward (looking straight up/down) accepts everything in range.
	FVector Forward = Owner->GetActorForwardVector();
	Forward.Z = 0.0f;
	if (!Forward.Normalize())
	{
		return true;
	}

	// Candidate direction on the horizontal plane; sitting on the owner's vertical axis counts as inside the cone.
	FVector Direction = Candidate->GetActorLocation() - Owner->GetActorLocation();
	Direction.Z = 0.0f;
	if (!Direction.Normalize())
	{
		return true;
	}

	const float DotFOV = FMath::Cos(FMath::DegreesToRadians(FOV * 0.5f));
	return FVector::DotProduct(Forward, Direction) >= DotFOV;
}
