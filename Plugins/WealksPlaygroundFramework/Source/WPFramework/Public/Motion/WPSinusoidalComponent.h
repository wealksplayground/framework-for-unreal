// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WPSinusoidalComponent.generated.h"

/** Transform channel a UWPSinusoidalComponent oscillates. */
UENUM(BlueprintType)
enum class EWPSinusoidalChannel : uint8
{
	Position,
	Rotation,
	Scale
};

/**
 * Procedurally oscillates one channel (position, rotation or scale) of the owner
 * around its base value in local space, following a sine wave.
 *
 * The base value is captured at BeginPlay, so the component must start from the
 * resting pose. The phase advances in degrees and wraps at 360, and the amplitude is
 * applied along the normalized Direction.
 */
UCLASS(ClassGroup = (WP), meta = (BlueprintSpawnableComponent))
class WPFRAMEWORK_API UWPSinusoidalComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWPSinusoidalComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Transform channel driven by the oscillation. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Motion")
	EWPSinusoidalChannel Channel = EWPSinusoidalChannel::Position;

	/** Oscillation direction; normalized at BeginPlay and scaled by the amplitude. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Motion")
	FVector Direction = FVector::UpVector;

	/** Phase advance in degrees per second. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Motion", meta = (Units = "deg/s"))
	float Speed = 180.0f;

	/** Peak amplitude applied along Direction: centimeters for Position, degrees for Rotation and scale units for Scale (try 0.1). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Motion")
	float Amplitude = 50.0f;

	/** When true, remaps the sine from [-1, 1] to [0, 1] so the channel only oscillates on one side of the base. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Motion")
	bool bOneSided = false;

private:
	/** Advances the phase and returns the sine value scaled by Amplitude. */
	float CalculateDisplacement(float DeltaTime);

	// Resolved owner root used to read/write the local transform.
	UPROPERTY()
	TObjectPtr<USceneComponent> TargetRoot;

	// Normalized Direction cached at BeginPlay.
	FVector NormalizedDirection = FVector::UpVector;

	// Resting local-space value of the selected channel, captured at BeginPlay.
	FVector BasePosition = FVector::ZeroVector;
	FRotator BaseRotation = FRotator::ZeroRotator;
	FVector BaseScale = FVector::OneVector;

	// Running phase in degrees, wrapped to [0, 360).
	float Phase = 0.0f;
};
