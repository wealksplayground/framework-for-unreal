// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Detection/WPCameraDetectionStrategy.h"

#include "CollisionQueryParams.h"
#include "Detection/WPObjectDetectorComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/PlayerController.h"

void UWPCameraDetectionStrategy::DetectObjects_Implementation(const UWPObjectDetectorComponent* Detector, TArray<AActor*>& OutActors) const
{
	if (Detector == nullptr)
	{
		return;
	}

	UWorld* World = Detector->GetWorld();
	APlayerController* PlayerController = World != nullptr ? World->GetFirstPlayerController() : nullptr;
	if (PlayerController == nullptr)
	{
		return;
	}

	// Build the world-space ray from the center of the viewport.
	int32 ViewportSizeX = 0;
	int32 ViewportSizeY = 0;
	PlayerController->GetViewportSize(ViewportSizeX, ViewportSizeY);

	FVector RayOrigin;
	FVector RayDirection;
	if (!PlayerController->DeprojectScreenPositionToWorld(ViewportSizeX * 0.5f, ViewportSizeY * 0.5f, RayOrigin, RayDirection))
	{
		return;
	}

	const FVector RayEnd = RayOrigin + RayDirection * Distance;
	const ECollisionChannel Channel = Detector->GetDetectionChannel();
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(WPCameraDetection), false, Detector->GetOwner());

	if (bSingleHit)
	{
		FHitResult Hit;
		if (World->LineTraceSingleByChannel(Hit, RayOrigin, RayEnd, Channel, QueryParams))
		{
			AActor* HitActor = Hit.GetActor();
			if (UWPObjectDetectorComponent::IsDetectable(HitActor))
			{
				OutActors.AddUnique(HitActor);
			}
		}

		return;
	}

	// A multi trace stops at the first blocking hit, so downgrade every response to overlap to
	// reach all the actors along the ray. The return value only reports blocking hits: ignore it.
	FCollisionResponseParams ResponseParams;
	ResponseParams.CollisionResponse.SetAllChannels(ECR_Overlap);

	TArray<FHitResult> Hits;
	World->LineTraceMultiByChannel(Hits, RayOrigin, RayEnd, Channel, QueryParams, ResponseParams);
	for (const FHitResult& Hit : Hits)
	{
		AActor* HitActor = Hit.GetActor();
		if (UWPObjectDetectorComponent::IsDetectable(HitActor))
		{
			OutActors.AddUnique(HitActor);
		}
	}
}
