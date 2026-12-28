// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Detection/WPPositionDetectionStrategy.h"

#include "CollisionQueryParams.h"
#include "CollisionShape.h"
#include "Detection/WPObjectDetectorComponent.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

void UWPPositionDetectionStrategy::DetectObjects_Implementation(const UWPObjectDetectorComponent* Detector, TArray<AActor*>& OutActors) const
{
	const AActor* Owner = Detector != nullptr ? Detector->GetOwner() : nullptr;
	UWorld* World = Owner != nullptr ? Owner->GetWorld() : nullptr;
	if (World == nullptr)
	{
		return;
	}

	const FVector Center = Owner->GetActorLocation();
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(WPPositionDetection), false, Owner);

	TArray<FOverlapResult> Overlaps;
	World->OverlapMultiByChannel(Overlaps, Center, FQuat::Identity, Detector->GetDetectionChannel(), FCollisionShape::MakeSphere(Radius), QueryParams);

	for (const FOverlapResult& Overlap : Overlaps)
	{
		AActor* Candidate = Overlap.GetActor();
		if (UWPObjectDetectorComponent::IsDetectable(Candidate) && AcceptCandidate(Owner, Candidate))
		{
			OutActors.AddUnique(Candidate);
		}
	}
}

bool UWPPositionDetectionStrategy::AcceptCandidate(const AActor* Owner, const AActor* Candidate) const
{
	const FVector Offset = Candidate->GetActorLocation() - Owner->GetActorLocation();
	const float HorizontalDistanceSquared = Offset.X * Offset.X + Offset.Y * Offset.Y;
	const float VerticalDistance = FMath::Abs(Offset.Z);

	return HorizontalDistanceSquared <= MaxDistanceXY * MaxDistanceXY && VerticalDistance <= MaxDistanceZ;
}
