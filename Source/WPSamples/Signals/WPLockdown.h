// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NativeGameplayTags.h"
#include "Shared/WPSampleDemo.h"
#include "Signals/WPSignalSubsystem.h"
#include "WPLockdown.generated.h"

class UBoxComponent;
class UPointLightComponent;
class UStaticMeshComponent;

/** Signals of the alarm. The lever and the devices only share these tags. */
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Samples_AlarmRaised);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Samples_AlarmCleared);

/** Lever that raises or clears the alarm when it is clicked, without knowing who reacts to it. */
UCLASS(Abstract)
class AWPAlarmLever : public AActor
{
	GENERATED_BODY()

public:
	AWPAlarmLever();

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

	/** Area that can be clicked. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UBoxComponent> ClickArea;

	/** Part of the lever that moves. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UStaticMeshComponent> Handle;

	/** Angle of the handle at each side. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", ClampMax = "90.0", Units = "deg"))
	float PulledAngle = 32.0f;

private:
	UFUNCTION()
	void HandleClicked(AActor* TouchedActor, FKey ButtonPressed);

	bool bRaised = false;
};

/** Base of the devices that react to the alarm. */
UCLASS(Abstract)
class AWPAlarmDevice : public AActor
{
	GENERATED_BODY()

public:
	AWPAlarmDevice();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	bool IsAlarmRaised() const { return bAlarmRaised; }

private:
	UFUNCTION()
	void HandleAlarmRaised();

	UFUNCTION()
	void HandleAlarmCleared();

	FWPSignalHandle RaisedHandle;
	FWPSignalHandle ClearedHandle;
	bool bAlarmRaised = false;
};

/** Gate that closes while the alarm is raised. */
UCLASS(Abstract)
class AWPAlarmGate : public AWPAlarmDevice
{
	GENERATED_BODY()

public:
	AWPAlarmGate();

	virtual void Tick(float DeltaSeconds) override;

protected:
	/** Part of the gate that comes down. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UStaticMeshComponent> Curtain;

	/** Vertical scale of the curtain when the gate is open. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float OpenScale = 0.12f;

	/** Change of the scale in one second. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0"))
	float Speed = 1.6f;
};

/** Beacon that blinks while the alarm is raised. */
UCLASS(Abstract)
class AWPAlarmBeacon : public AWPAlarmDevice
{
	GENERATED_BODY()

public:
	AWPAlarmBeacon();

	virtual void Tick(float DeltaSeconds) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UPointLightComponent> Light;
};

/** Turret that sweeps the room while the alarm is raised. */
UCLASS(Abstract)
class AWPAlarmTurret : public AWPAlarmDevice
{
	GENERATED_BODY()

public:
	AWPAlarmTurret();

	virtual void Tick(float DeltaSeconds) override;

protected:
	/** Part of the turret that turns. The eye of the turret is attached to it. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UStaticMeshComponent> Yoke;

	/** Angle that the turret turns at each side. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", ClampMax = "180.0", Units = "deg"))
	float SweepAngle = 55.0f;

	/** Speed of the sweep, in radians per second of its sine. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0"))
	float SweepSpeed = 2.0f;
};

/** Shows the state of the alarm on the screen. It listens to the same signals as the devices. */
UCLASS()
class AWPLockdownDemo : public AWPSampleDemo
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UFUNCTION()
	void HandleAlarmRaised();

	UFUNCTION()
	void HandleAlarmCleared();

	FWPSignalHandle RaisedHandle;
	FWPSignalHandle ClearedHandle;
};
