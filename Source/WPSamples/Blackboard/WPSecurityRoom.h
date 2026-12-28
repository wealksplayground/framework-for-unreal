// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NativeGameplayTags.h"
#include "Shared/WPSampleDemo.h"
#include "Shared/WPSamplePawn.h"
#include "WPSecurityRoom.generated.h"

class APointLight;
class UCapsuleComponent;
class UFloatingPawnMovement;
class USphereComponent;
class UStaticMeshComponent;

/** What the security systems share. It is the only thing that they know in common. */
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Samples_LastKnownPosition);

/** Intruder that the player moves inside the room. */
UCLASS(Abstract)
class AWPIntruder : public AWPSamplePawn
{
	GENERATED_BODY()

public:
	AWPIntruder();

	virtual void Tick(float DeltaSeconds) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UCapsuleComponent> Capsule;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UFloatingPawnMovement> Movement;

	/** Half of the size of the room, in centimeters. The intruder does not leave it. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	FVector2D Limits = FVector2D(520.0, 740.0);
};

/** Camera that writes the position of the intruder while it is in the zone, and forgets it some time after losing it. */
UCLASS(Abstract)
class AWPSecurityCamera : public AActor
{
	GENERATED_BODY()

public:
	AWPSecurityCamera();

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Part of the camera that looks at the intruder. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UStaticMeshComponent> Head;

	/** Area that the camera watches. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<USphereComponent> Zone;

	/** Time that the position is remembered after losing the intruder. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", Units = "s"))
	float MemoryDuration = 2.0f;

private:
	UFUNCTION()
	void HandleZoneBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void HandleZoneEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex);

	void ForgetIntruder();

	TWeakObjectPtr<AActor> Intruder;
	FTimerHandle MemoryTimer;
};

/** Drone that flies to the last known position of the intruder, or back to its base when there is none. */
UCLASS(Abstract)
class AWPGuardDrone : public AActor
{
	GENERATED_BODY()

public:
	AWPGuardDrone();

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

	/** Speed of the drone. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", Units = "cm/s"))
	float Speed = 600.0f;

	/** Place of the drone around the intruder, in centimeters. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	FVector FormationOffset = FVector(0.0, 0.0, 190.0);

private:
	FVector BaseLocation = FVector::ZeroVector;
};

/** Shows the state of the alert on the screen and with the light of the room. */
UCLASS()
class AWPSecurityRoomDemo : public AWPSampleDemo
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaSeconds) override;

protected:
	/** Light that blinks during the alert. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<APointLight> AlertLight;
};
