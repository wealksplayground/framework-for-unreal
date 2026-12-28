// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Templates/SubclassOf.h"
#include "WPObjectPoolSubsystem.generated.h"

class AActor;
class UActorComponent;

/** A parked actor plus the components whose tick was paused, so only those resume on reuse. */
USTRUCT()
struct FWPPooledActor
{
	GENERATED_BODY()

	// UPROPERTY so the garbage collector keeps the parked actor alive while it
	// waits to be acquired again.
	UPROPERTY()
	TObjectPtr<AActor> Actor;

	UPROPERTY()
	TArray<TObjectPtr<UActorComponent>> PausedComponents;
};

/**
 * Free instances of a single class, parked hidden and disabled on the pool until
 * reused. Wraps the array because UHT does not support nested containers (a
 * TArray directly inside a TMap value).
 */
USTRUCT()
struct FWPPooledActors
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FWPPooledActor> Actors;
};

/**
 * Per-class actor pool exposed as a world subsystem. Reuses hidden, disabled
 * actors instead of spawning and destroying them, trading memory for spawn cost.
 *
 * This is an opt-in optimisation: SpawnActor and Destroy are the default in
 * Unreal, so reach for this subsystem only when the profiler shows spawn churn
 * hurts (high bursts: bullets, impacts, muzzle flashes). VFX and audio already pool
 * natively (Niagara, the audio engine), so prefer those within their domains.
 *
 * Acquire reactivates (or spawns) an actor of the requested class; Release hides
 * and disables it and parks it on that class's free list. Actors may implement
 * IWPPoolable to reset their own state across reuse.
 */
UCLASS()
class WPFRAMEWORK_API UWPObjectPoolSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	/** Destroys every pooled actor and clears the free lists on world teardown. */
	virtual void Deinitialize() override;

	/**
	 * Returns a ready actor of ActorClass: reuses a free one if available,
	 * otherwise spawns a new instance. The actor is made visible, collidable and
	 * ticking, and IWPPoolable::OnAcquiredFromPool is invoked when implemented. A reused
	 * actor keeps its last transform; use AcquireAtTransform to place it. Returns
	 * null if ActorClass is null or spawning fails.
	 */
	UFUNCTION(BlueprintCallable, Category = "WP|Pooling")
	AActor* Acquire(TSubclassOf<AActor> ActorClass);

	/** Acquire overload that also positions the actor at SpawnTransform. */
	UFUNCTION(BlueprintCallable, Category = "WP|Pooling")
	AActor* AcquireAtTransform(TSubclassOf<AActor> ActorClass, const FTransform& SpawnTransform);

	/**
	 * Returns Actor to its class's free list: hides it, disables collision and
	 * tick (its own and its components'), halts residual movement, and invokes IWPPoolable::OnReleasedToPool when
	 * implemented. If MaxFreePerClass is exceeded the actor is destroyed instead.
	 * Movement components keep no velocity: relaunch them from OnAcquiredFromPool.
	 * Warns when Actor is invalid, already pooled or does not belong to this world.
	 */
	UFUNCTION(BlueprintCallable, Category = "WP|Pooling")
	void Release(AActor* Actor);

	/**
	 * Spawns Count actors of ActorClass already released (hidden) so the first
	 * Acquire calls avoid the spawn hitch. Does nothing when ActorClass is null or
	 * Count is not positive.
	 */
	UFUNCTION(BlueprintCallable, Category = "WP|Pooling")
	void Prewarm(TSubclassOf<AActor> ActorClass, int32 Count);

	/** Destroys every free actor of ActorClass and drops its free list. */
	UFUNCTION(BlueprintCallable, Category = "WP|Pooling")
	void ClearClass(TSubclassOf<AActor> ActorClass);

	/** Destroys every free actor across all classes and empties the pool. */
	UFUNCTION(BlueprintCallable, Category = "WP|Pooling")
	void Clear();

	/**
	 * Maximum free actors retained per class. When non-negative and a Release would
	 * exceed it, the surplus actor is destroyed instead of pooled. A negative value
	 * means unbounded.
	 */
	UPROPERTY(BlueprintReadWrite, Category = "WP|Pooling")
	int32 MaxFreePerClass = -1;

private:
	// Free (hidden, disabled) actors keyed by class.
	UPROPERTY()
	TMap<TSubclassOf<AActor>, FWPPooledActors> FreeActors;

	// Shared Acquire path: reuses a free actor or spawns one, optionally placing it
	// at SpawnTransform, then reactivates it. Returns null on bad class or spawn failure.
	AActor* AcquireInternal(const TSubclassOf<AActor>& ActorClass, const FTransform& SpawnTransform, bool bApplyTransform);

	// Pops a live free actor of ActorClass (LIFO), skipping destroyed ones, and resumes its
	// component ticks. Null when none.
	AActor* TakeFreeActor(const TSubclassOf<AActor>& ActorClass);

	// Spawns a fresh actor of ActorClass at SpawnTransform, or null on failure.
	AActor* SpawnPooledActor(const TSubclassOf<AActor>& ActorClass, const FTransform& SpawnTransform);

	// Restores an actor's active presentation and notifies IWPPoolable::OnAcquiredFromPool.
	static void ActivateActor(AActor* Actor);

	// Parks an actor (hidden, no collision/tick/movement) and notifies IWPPoolable::OnReleasedToPool.
	// Returns its pool entry with the components whose tick was paused.
	static FWPPooledActor DeactivateActor(AActor* Actor);

	// Zeroes any residual physics or movement component velocity so a parked actor stays put.
	static void StopActorMovement(AActor* Actor);

	// Destroys every live actor held by Pooled and empties its list.
	static void DestroyPooledActors(FWPPooledActors& Pooled);
};
