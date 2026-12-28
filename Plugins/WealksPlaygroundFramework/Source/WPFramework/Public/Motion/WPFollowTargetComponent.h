// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WPFollowTargetComponent.generated.h"

/**
 * Continuously follows a target actor's position with smoothing, keeping a
 * configurable world-space offset. For the camera of a character, prefer the lag of
 * USpringArmComponent.
 *
 * Runs in the post-physics tick group so the owner follows the target after it
 * has moved for the frame. Does nothing while no target is assigned.
 */
UCLASS(ClassGroup = (WP), meta = (BlueprintSpawnableComponent))
class WPFRAMEWORK_API UWPFollowTargetComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWPFollowTargetComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Actor the owner follows. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Motion")
	TObjectPtr<AActor> Target;

	/** World-space offset kept from the target's location, in centimeters. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Motion")
	FVector Offset = FVector::ZeroVector;

	/** Interpolation speed towards the target; higher values follow more tightly and 0 disables the smoothing. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Motion", meta = (ClampMin = "0.0"))
	float InterpSpeed = 5.0f;
};
