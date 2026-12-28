// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WPCameraRecenterComponent.generated.h"

/**
 * Takes the camera back behind the pawn when the player has not looked around for a while.
 *
 * It turns the yaw of the control rotation, so it suits the pawns whose spring arm uses it
 * and that turn towards their movement. Any other change of that rotation restarts the wait.
 */
UCLASS(ClassGroup = (WP), meta = (BlueprintSpawnableComponent))
class WPFRAMEWORK_API UWPCameraRecenterComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWPCameraRecenterComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Recenters the camera. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Character")
	bool bRecenter = false;

	/** Time without looking around before the camera recenters. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Character", meta = (ClampMin = "0.0", Units = "s"))
	float RecenterDelay = 3.0f;

	/** Smoothing time of the turn; 0 turns the camera at once. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Character", meta = (ClampMin = "0.0", Units = "s"))
	float RecenterSmoothTime = 0.5f;

private:
	// Control rotation that this component left, to tell the changes of the player.
	FRotator LastRotation = FRotator::ZeroRotator;
	float IdleTime = 0.0f;
	double YawVelocity = 0.0;
};
