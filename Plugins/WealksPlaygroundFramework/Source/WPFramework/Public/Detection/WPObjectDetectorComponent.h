// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/EngineTypes.h"
#include "WPObjectDetectorComponent.generated.h"

class AActor;
class UWPDetectionStrategy;

/** Broadcast once when an actor enters the detected set. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FWPActorDetectedSignature, AActor*, Actor);

/** Broadcast once when an actor leaves the detected set. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FWPActorLostSignature, AActor*, Actor);

/**
 * Tracks the set of detectable actors resolved by a UWPDetectionStrategy. Each
 * update it reconciles the newly detected actors against the current set,
 * invoking IWPDetectable::OnDetected on actors that enter the set and
 * IWPDetectable::OnLostDetection on actors that leave it.
 *
 * Reconciliation reuses internal buffers so a steady detection set allocates
 * nothing per update. Detection can be driven automatically on tick or manually
 * through UpdateDetection.
 */
UCLASS(ClassGroup = (WP), meta = (BlueprintSpawnableComponent))
class WPFRAMEWORK_API UWPObjectDetectorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWPObjectDetectorComponent();

	/** Clears the detected set, so every actor still in it receives OnLostDetection. */
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Broadcast when an actor enters the detected set. */
	UPROPERTY(BlueprintAssignable, Category = "WP|Detection")
	FWPActorDetectedSignature OnActorDetected;

	/** Broadcast when an actor leaves the detected set. */
	UPROPERTY(BlueprintAssignable, Category = "WP|Detection")
	FWPActorLostSignature OnActorLost;

	/** Strategy used to resolve the detected actors on each update. */
	UPROPERTY(EditAnywhere, Instanced, BlueprintReadOnly, Category = "WP|Detection")
	TObjectPtr<UWPDetectionStrategy> Strategy;

	/** Collision channel the strategies trace / overlap against. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Detection")
	TEnumAsByte<ECollisionChannel> DetectionChannel = ECC_Visibility;

	/** When true, UpdateDetection runs automatically every tick. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WP|Detection")
	bool bUpdateOnTick = true;

	/** Queries the strategy and reconciles its result with the current detected set. */
	UFUNCTION(BlueprintCallable, Category = "WP|Detection")
	void UpdateDetection();

	/** Clears every detected actor, invoking OnLostDetection on each one. */
	UFUNCTION(BlueprintCallable, Category = "WP|Detection")
	void ClearDetection();

	/** Snapshot of the currently detected actors. */
	UFUNCTION(BlueprintPure, Category = "WP|Detection")
	TArray<AActor*> GetDetectedActors() const;

	/** Collision channel the strategies should trace / overlap against. */
	ECollisionChannel GetDetectionChannel() const { return DetectionChannel; }

	/** True when the actor implements IWPDetectable and reports itself as detectable. */
	static bool IsDetectable(AActor* Actor);

private:
	// Reconciles the detected set against the incoming actors, firing the enter/leave callbacks and delegates.
	void ReconcileDetection(const TArray<AActor*>& IncomingActors);

	// Retained detected set, kept as the single source of truth and GC-tracked against destroyed actors.
	UPROPERTY()
	TArray<TObjectPtr<AActor>> DetectedActors;

	// Reusable scratch buffers, cleared on every reconciliation to avoid per-update allocation.
	TArray<AActor*> DetectionBuffer;
	TSet<AActor*> IncomingSet;
	TArray<AActor*> LostActors;
};
