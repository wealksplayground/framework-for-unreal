// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Signals/WPSignalSubsystem.h"

#include "WPFramework.h"

void UWPSignalSubsystem::Deinitialize()
{
	Clear();

	Super::Deinitialize();
}

FWPSignalHandle UWPSignalSubsystem::Subscribe(FGameplayTag Signal, const FWPSignalDelegate& Callback, bool bReplaySticky)
{
	FWPSignalHandle Handle;
	if (!Signal.IsValid() || !Callback.IsBound())
	{
		UE_LOG(LogWP, Warning, TEXT("UWPSignalSubsystem: Subscribe ignored (invalid signal or unbound callback)."));
		return Handle;
	}

	Handle.Id = NextHandleId++;
	Handle.Signal = Signal;

	FSignalSubscription& Subscription = Subscriptions.FindOrAdd(Signal).AddDefaulted_GetRef();
	Subscription.Id = Handle.Id;
	Subscription.Delegate = Callback;

	// Sticky replay: a signal already broadcast as sticky fires the new callback
	// once immediately. Done last so the subscription is fully registered first.
	if (bReplaySticky && StickySignals.Contains(Signal))
	{
		Callback.ExecuteIfBound();
	}

	return Handle;
}

void UWPSignalSubsystem::Unsubscribe(FWPSignalHandle Handle)
{
	if (!Handle.IsValid())
	{
		return;
	}

	if (TArray<FSignalSubscription>* Found = Subscriptions.Find(Handle.Signal))
	{
		Found->RemoveAll([Handle](const FSignalSubscription& Subscription)
		{
			return Subscription.Id == Handle.Id;
		});

		if (Found->Num() == 0)
		{
			Subscriptions.Remove(Handle.Signal);
		}
	}
}

void UWPSignalSubsystem::Broadcast(FGameplayTag Signal, bool bSticky)
{
	if (!Signal.IsValid())
	{
		UE_LOG(LogWP, Warning, TEXT("UWPSignalSubsystem: Broadcast ignored (invalid signal)."));
		return;
	}

	// Remembered even without subscribers, so that the later ones are replayed.
	if (bSticky)
	{
		StickySignals.Add(Signal);
	}

	if (const TArray<FSignalSubscription>* Found = Subscriptions.Find(Signal))
	{
		// Iterate over a copy so subscribers can Subscribe/Unsubscribe reentrantly.
		TArray<FSignalSubscription> Snapshot = *Found;
		for (const FSignalSubscription& Subscription : Snapshot)
		{
			// Dynamic delegates hold a weak object ref; skip any whose target died.
			Subscription.Delegate.ExecuteIfBound();
		}

		PruneInvalid(Signal);
	}
}

void UWPSignalSubsystem::ClearSticky(FGameplayTag Signal)
{
	StickySignals.Remove(Signal);
}

void UWPSignalSubsystem::Clear()
{
	Subscriptions.Empty();
	StickySignals.Empty();
}

void UWPSignalSubsystem::PruneInvalid(const FGameplayTag& Signal)
{
	// Re-find after broadcasting: reentrant (un)subscribes may have moved the array.
	if (TArray<FSignalSubscription>* Found = Subscriptions.Find(Signal))
	{
		Found->RemoveAll([](const FSignalSubscription& Subscription)
		{
			return !Subscription.Delegate.IsBound();
		});

		if (Found->Num() == 0)
		{
			Subscriptions.Remove(Signal);
		}
	}
}
