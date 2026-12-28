// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Tests/WPTestTypes.h"

#include "Components/SceneComponent.h"
#include "GameFramework/RotatingMovementComponent.h"

bool AWPTestDetectable::CanBeDetected_Implementation() const
{
	return true;
}

void AWPTestDetectable::OnDetected_Implementation()
{
	++DetectedCount;
	RepeatedNotices += bIsDetected ? 1 : 0;
	bIsDetected = true;
}

void AWPTestDetectable::OnLostDetection_Implementation()
{
	++LostCount;
	RepeatedNotices += bIsDetected ? 0 : 1;
	bIsDetected = false;

	if (WhenLost)
	{
		WhenLost();
	}
}

void UWPTestDetectionStrategy::DetectObjects_Implementation(const UWPObjectDetectorComponent* Detector, TArray<AActor*>& OutActors) const
{
	for (const TObjectPtr<AActor>& Actor : Actors)
	{
		OutActors.Add(Actor);
	}
}

AWPTestPoolable::AWPTestPoolable()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	TickingComponent = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("TickingComponent"));
	StoppedComponent = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("StoppedComponent"));
}

void AWPTestPoolable::BeginPlay()
{
	Super::BeginPlay();

	// Movement components enable their own tick when they are initialized, so it is stopped afterwards.
	StoppedComponent->SetComponentTickEnabled(false);
}

void AWPTestPoolable::OnAcquiredFromPool_Implementation()
{
	++AcquiredCount;
}

void AWPTestPoolable::OnReleasedToPool_Implementation()
{
	++ReleasedCount;
}

void UWPTestListener::HandleSignal()
{
	++SignalCount;

	if (WhenSignaled)
	{
		WhenSignaled();
	}
}

void UWPTestListener::HandleValueChanged(FGameplayTag Key)
{
	ChangedKeys.Add(Key);
}
