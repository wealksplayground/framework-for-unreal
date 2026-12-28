// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Detection/WPDetectable.h"
#include "Detection/WPDetectionStrategy.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "Pooling/WPPoolable.h"
#include "WPTestTypes.generated.h"

class URotatingMovementComponent;

/** Detectable actor that records its notices. */
UCLASS(NotBlueprintable, NotPlaceable, HideDropdown, Transient)
class AWPTestDetectable : public AActor, public IWPDetectable
{
	GENERATED_BODY()

public:
	int32 DetectedCount = 0;
	int32 LostCount = 0;

	// State according to the last notice, and notices that repeated the previous one.
	bool bIsDetected = false;
	int32 RepeatedNotices = 0;

	// Runs inside OnLostDetection.
	TFunction<void()> WhenLost;

	virtual bool CanBeDetected_Implementation() const override;
	virtual void OnDetected_Implementation() override;
	virtual void OnLostDetection_Implementation() override;
};

/** Strategy that reports the actors it is given. */
UCLASS(NotBlueprintable, HideDropdown, Transient)
class UWPTestDetectionStrategy : public UWPDetectionStrategy
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<AActor>> Actors;

	virtual void DetectObjects_Implementation(const UWPObjectDetectorComponent* Detector, TArray<AActor*>& OutActors) const override;
};

/** Poolable actor with a component that ticks and another one that does not. */
UCLASS(NotBlueprintable, NotPlaceable, HideDropdown, Transient)
class AWPTestPoolable : public AActor, public IWPPoolable
{
	GENERATED_BODY()

public:
	AWPTestPoolable();

	UPROPERTY()
	TObjectPtr<URotatingMovementComponent> TickingComponent;

	UPROPERTY()
	TObjectPtr<URotatingMovementComponent> StoppedComponent;

	int32 AcquiredCount = 0;
	int32 ReleasedCount = 0;

	virtual void BeginPlay() override;
	virtual void OnAcquiredFromPool_Implementation() override;
	virtual void OnReleasedToPool_Implementation() override;
};

/** Receives the dynamic delegates of the subsystems. */
UCLASS(NotBlueprintable, HideDropdown, Transient)
class UWPTestListener : public UObject
{
	GENERATED_BODY()

public:
	int32 SignalCount = 0;
	TArray<FGameplayTag> ChangedKeys;

	// Runs inside HandleSignal.
	TFunction<void()> WhenSignaled;

	UFUNCTION()
	void HandleSignal();

	UFUNCTION()
	void HandleValueChanged(FGameplayTag Key);
};
