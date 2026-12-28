// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Detection/WPCursorDetectionStrategy.h"

#include "Detection/WPObjectDetectorComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

void UWPCursorDetectionStrategy::DetectObjects_Implementation(const UWPObjectDetectorComponent* Detector, TArray<AActor*>& OutActors) const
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

	const ETraceTypeQuery TraceType = UEngineTypes::ConvertToTraceType(Detector->GetDetectionChannel());
	FHitResult Hit;
	if (PlayerController->GetHitResultUnderCursorByChannel(TraceType, bTraceComplex, Hit))
	{
		AActor* HitActor = Hit.GetActor();
		if (UWPObjectDetectorComponent::IsDetectable(HitActor))
		{
			OutActors.AddUnique(HitActor);
		}
	}
}
