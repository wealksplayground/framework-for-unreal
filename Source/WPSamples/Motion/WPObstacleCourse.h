// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Shared/WPSampleDemo.h"
#include "Shared/WPSamplePawn.h"
#include "WPObstacleCourse.generated.h"

class UCapsuleComponent;
class UInterpToMovementComponent;
class URotatingMovementComponent;
class UStaticMeshComponent;

/** Saw that goes from one side to the other while its disc turns. */
UCLASS(Abstract)
class AWPSawTrap : public AActor
{
	GENERATED_BODY()

public:
	AWPSawTrap();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UStaticMeshComponent> Disc;

	/** Moves the whole actor. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UInterpToMovementComponent> Travel;

	/** Turns only the disc. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<URotatingMovementComponent> Spin;
};

/** Player that crosses the course. The traps and the coins move with components, without a line of code. */
UCLASS(Abstract)
class AWPCourseRunner : public AWPSamplePawn
{
	GENERATED_BODY()

public:
	AWPCourseRunner();

	virtual void Tick(float DeltaSeconds) override;

	bool IsFinished() const { return bFinished; }
	int32 GetNumAttempts() const { return NumAttempts; }
	int32 GetNumCollectedCoins() const { return CollectedCoins.Num(); }

	/** Tag of the actors that send the player back to the start. */
	static const FName TrapTag;

	/** Tag of the actors that the player collects. */
	static const FName CoinTag;

protected:
	virtual void BeginPlay() override;

	/** Size of the player. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UCapsuleComponent> Capsule;

	/** Speed of the player. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", Units = "cm/s"))
	float Speed = 320.0f;

	/** Distance from the start to the finish line. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", Units = "cm"))
	float FinishDistance = 1760.0f;

private:
	void CheckOverlaps();
	void Collect(AActor& Coin);
	void ReturnToStart();

	UPROPERTY(Transient)
	TArray<TObjectPtr<AActor>> CollectedCoins;

	FVector StartLocation = FVector::ZeroVector;
	int32 NumAttempts = 1;
	bool bFinished = false;
};

/** Shows the coins and the attempts of the player. */
UCLASS()
class AWPObstacleCourseDemo : public AWPSampleDemo
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

	/** Player of the sample. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AWPCourseRunner> Runner;

private:
	int32 NumCoins = 0;
};
