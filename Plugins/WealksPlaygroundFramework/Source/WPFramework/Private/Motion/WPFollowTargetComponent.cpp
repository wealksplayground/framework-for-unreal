// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Motion/WPFollowTargetComponent.h"

#include "GameFramework/Actor.h"

UWPFollowTargetComponent::UWPFollowTargetComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	// Follow after the target has moved this frame.
	PrimaryComponentTick.TickGroup = TG_PostPhysics;
}

void UWPFollowTargetComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	AActor* Owner = GetOwner();
	if (Owner == nullptr || Target == nullptr)
	{
		return;
	}

	const FVector DesiredLocation = Target->GetActorLocation() + Offset;
	const FVector NewLocation = FMath::VInterpTo(Owner->GetActorLocation(), DesiredLocation, DeltaTime, InterpSpeed);
	Owner->SetActorLocation(NewLocation);
}
