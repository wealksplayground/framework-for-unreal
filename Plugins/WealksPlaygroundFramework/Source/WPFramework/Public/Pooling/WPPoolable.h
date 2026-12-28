// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "WPPoolable.generated.h"

UINTERFACE(BlueprintType, Blueprintable)
class UWPPoolable : public UInterface
{
	GENERATED_BODY()
};

/**
 * Contract for actors reused by UWPObjectPoolSubsystem. Implementers re-arm
 * their state when taken from the pool and tear it down when returned, so a
 * recycled actor behaves like a freshly spawned one.
 *
 * Both members are BlueprintNativeEvents so poolable actors may be authored in
 * C++ or Blueprint; call them through the generated Execute_ thunks.
 */
class WPFRAMEWORK_API IWPPoolable
{
	GENERATED_BODY()

public:
	/** Invoked right after the actor is taken from the pool and reactivated. */
	UFUNCTION(BlueprintNativeEvent, Category = "WP|Pooling")
	void OnAcquiredFromPool();

	/** Invoked right after the actor is hidden and returned to the pool. */
	UFUNCTION(BlueprintNativeEvent, Category = "WP|Pooling")
	void OnReleasedToPool();
};
