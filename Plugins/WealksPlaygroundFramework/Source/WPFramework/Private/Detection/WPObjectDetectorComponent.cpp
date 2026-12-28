// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Detection/WPObjectDetectorComponent.h"

#include "Detection/WPDetectable.h"
#include "Detection/WPDetectionStrategy.h"
#include "GameFramework/Actor.h"

UWPObjectDetectorComponent::UWPObjectDetectorComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UWPObjectDetectorComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// Without its detector, a detected actor would never learn that it was lost.
	ClearDetection();

	Super::EndPlay(EndPlayReason);
}

void UWPObjectDetectorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bUpdateOnTick)
	{
		UpdateDetection();
	}
}

void UWPObjectDetectorComponent::UpdateDetection()
{
	DetectionBuffer.Reset();
	if (Strategy != nullptr)
	{
		Strategy->DetectObjects(this, DetectionBuffer);
	}

	ReconcileDetection(DetectionBuffer);
}

void UWPObjectDetectorComponent::ClearDetection()
{
	// The notices can change the detected set, so go through a copy and skip the actors already removed by them.
	const TArray<TObjectPtr<AActor>> ActorsToClear = DetectedActors;
	for (const TObjectPtr<AActor>& Detected : ActorsToClear)
	{
		AActor* Actor = Detected.Get();
		if (DetectedActors.Remove(Actor) > 0 && IsValid(Actor))
		{
			IWPDetectable::Execute_OnLostDetection(Actor);
			OnActorLost.Broadcast(Actor);
		}
	}
}

TArray<AActor*> UWPObjectDetectorComponent::GetDetectedActors() const
{
	TArray<AActor*> Result;
	Result.Reserve(DetectedActors.Num());
	for (const TObjectPtr<AActor>& Detected : DetectedActors)
	{
		if (IsValid(Detected))
		{
			Result.Add(Detected.Get());
		}
	}

	return Result;
}

bool UWPObjectDetectorComponent::IsDetectable(AActor* Actor)
{
	return IsValid(Actor) && Actor->Implements<UWPDetectable>() && IWPDetectable::Execute_CanBeDetected(Actor);
}

void UWPObjectDetectorComponent::ReconcileDetection(const TArray<AActor*>& IncomingActors)
{
	// Incoming actors that are not yet tracked enter the set and fire OnDetected.
	IncomingSet.Reset();
	for (AActor* Actor : IncomingActors)
	{
		// Blueprint strategies can report any actor, and the interface calls below assert without IWPDetectable.
		if (!IsValid(Actor) || !Actor->Implements<UWPDetectable>())
		{
			continue;
		}

		IncomingSet.Add(Actor);
		if (!DetectedActors.Contains(Actor))
		{
			DetectedActors.Add(Actor);
			IWPDetectable::Execute_OnDetected(Actor);
			OnActorDetected.Broadcast(Actor);
		}
	}

	// Collect the lost actors first: removing them while iterating DetectedActors would corrupt it.
	// Entries nulled by GC (destroyed actors) are collected too so they are pruned from the set.
	LostActors.Reset();
	for (const TObjectPtr<AActor>& Detected : DetectedActors)
	{
		AActor* Actor = Detected.Get();
		if (Actor == nullptr || !IncomingSet.Contains(Actor))
		{
			LostActors.Add(Actor);
		}
	}

	for (AActor* Lost : LostActors)
	{
		DetectedActors.Remove(Lost);
		if (IsValid(Lost))
		{
			IWPDetectable::Execute_OnLostDetection(Lost);
			OnActorLost.Broadcast(Lost);
		}
	}
}
