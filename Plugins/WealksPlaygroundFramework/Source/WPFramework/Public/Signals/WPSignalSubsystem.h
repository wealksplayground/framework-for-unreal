// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "WPSignalSubsystem.generated.h"

/**
 * Callback bound to a signal. Single-cast dynamic delegate without parameters so
 * it is compatible with Blueprint "Create Event". Signals carry no payload: when
 * data is needed, read it from UWPBlackboardSubsystem or the owning subsystem.
 */
DECLARE_DYNAMIC_DELEGATE(FWPSignalDelegate);

/**
 * Opaque handle returned by Subscribe and required by Unsubscribe. Carries the
 * channel tag so a single handle fully identifies a subscription.
 */
USTRUCT(BlueprintType)
struct FWPSignalHandle
{
	GENERATED_BODY()

	/** Returns true if this handle refers to a real subscription. */
	bool IsValid() const
	{
		return Id != 0;
	}

private:
	friend class UWPSignalSubsystem;

	// 0 is reserved for an invalid handle; ids are assigned monotonically.
	UPROPERTY()
	int64 Id = 0;

	UPROPERTY()
	FGameplayTag Signal;
};

/**
 * Lightweight, decoupled event bus keyed by FGameplayTag.
 *
 * Signals are payload-less and need no registration before Broadcast. A signal
 * broadcast as sticky is remembered, and immediately fires the callbacks
 * subscribed afterwards.
 */
UCLASS()
class WPFRAMEWORK_API UWPSignalSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Clears every subscription and sticky signal when the game instance shuts down. */
	virtual void Deinitialize() override;

	/**
	 * Registers Callback for the given Signal and returns a handle to unsubscribe.
	 * If the signal was already broadcast as sticky and bReplaySticky is true, the
	 * callback is invoked once immediately. Returns an invalid handle on bad input.
	 */
	UFUNCTION(BlueprintCallable, Category = "WP|Signals")
	FWPSignalHandle Subscribe(FGameplayTag Signal, const FWPSignalDelegate& Callback, bool bReplaySticky = true);

	/** Removes the subscription referenced by Handle. Safe to call with an invalid handle. */
	UFUNCTION(BlueprintCallable, Category = "WP|Signals")
	void Unsubscribe(FWPSignalHandle Handle);

	/**
	 * Notifies every subscriber of Signal. When bSticky is true the signal is
	 * remembered so future subscribers are replayed on Subscribe.
	 */
	UFUNCTION(BlueprintCallable, Category = "WP|Signals")
	void Broadcast(FGameplayTag Signal, bool bSticky = false);

	/** Forgets the sticky state of Signal so new subscribers are no longer replayed. */
	UFUNCTION(BlueprintCallable, Category = "WP|Signals")
	void ClearSticky(FGameplayTag Signal);

	/** Removes every subscription and sticky signal. */
	UFUNCTION(BlueprintCallable, Category = "WP|Signals")
	void Clear();

private:
	// One subscription record: its handle id plus the bound (weak) delegate.
	struct FSignalSubscription
	{
		int64 Id = 0;
		FWPSignalDelegate Delegate;
	};

	TMap<FGameplayTag, TArray<FSignalSubscription>> Subscriptions;
	TSet<FGameplayTag> StickySignals;
	int64 NextHandleId = 1;

	void PruneInvalid(const FGameplayTag& Signal);
};
