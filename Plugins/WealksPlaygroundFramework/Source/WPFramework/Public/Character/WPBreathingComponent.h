// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WPBreathingComponent.generated.h"

class APlayerCameraManager;
class UCameraShakeBase;

/**
 * Plays a camera shake that fades out as the character moves, such as the breathing of a
 * first person camera at rest. In the air it stops too.
 */
UCLASS(ClassGroup = (WP), meta = (BlueprintSpawnableComponent))
class WPFRAMEWORK_API UWPBreathingComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWPBreathingComponent();

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Camera shake of the breathing. It has to last forever, which is a duration of zero. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "WP|Character")
	TSubclassOf<UCameraShakeBase> BreathingShake;

	/** Strength of the shake at rest. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Character", meta = (ClampMin = "0.0"))
	float BreathingScale = 1.0f;

private:
	void StopBreathing();

	TWeakObjectPtr<APlayerCameraManager> CameraManager;
	TWeakObjectPtr<UCameraShakeBase> Shake;
};
