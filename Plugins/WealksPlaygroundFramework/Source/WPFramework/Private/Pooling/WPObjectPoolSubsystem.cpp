// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Pooling/WPObjectPoolSubsystem.h"

#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/MovementComponent.h"
#include "Pooling/WPPoolable.h"
#include "WPFramework.h"

void UWPObjectPoolSubsystem::Deinitialize()
{
	Clear();

	Super::Deinitialize();
}

AActor* UWPObjectPoolSubsystem::Acquire(TSubclassOf<AActor> ActorClass)
{
	return AcquireInternal(ActorClass, FTransform::Identity, false);
}

AActor* UWPObjectPoolSubsystem::AcquireAtTransform(TSubclassOf<AActor> ActorClass, const FTransform& SpawnTransform)
{
	return AcquireInternal(ActorClass, SpawnTransform, true);
}

void UWPObjectPoolSubsystem::Release(AActor* Actor)
{
	if (!IsValid(Actor))
	{
		UE_LOG(LogWP, Warning, TEXT("WPObjectPoolSubsystem::Release called with a null or destroyed actor."));
		return;
	}

	if (Actor->GetWorld() != GetWorld())
	{
		UE_LOG(LogWP, Warning, TEXT("WPObjectPoolSubsystem::Release ignored actor '%s' that does not belong to this world."), *Actor->GetName());
		return;
	}

	// Pooling the same actor twice would hand it to two different callers.
	const FWPPooledActors* Existing = FreeActors.Find(Actor->GetClass());
	if (Existing != nullptr && Existing->Actors.ContainsByPredicate([Actor](const FWPPooledActor& Entry) { return Entry.Actor == Actor; }))
	{
		UE_LOG(LogWP, Warning, TEXT("WPObjectPoolSubsystem::Release ignored actor '%s' because it is already pooled."), *Actor->GetName());
		return;
	}

	FWPPooledActor Entry = DeactivateActor(Actor);

	// Enforce the optional per-class cap: a full pool destroys the surplus actor
	// instead of retaining it.
	FWPPooledActors& Pooled = FreeActors.FindOrAdd(Actor->GetClass());
	if (MaxFreePerClass >= 0 && Pooled.Actors.Num() >= MaxFreePerClass)
	{
		Actor->Destroy();
		return;
	}

	Pooled.Actors.Add(MoveTemp(Entry));
}

void UWPObjectPoolSubsystem::Prewarm(TSubclassOf<AActor> ActorClass, int32 Count)
{
	if (ActorClass == nullptr)
	{
		UE_LOG(LogWP, Warning, TEXT("WPObjectPoolSubsystem::Prewarm called with a null actor class."));
		return;
	}

	if (Count <= 0)
	{
		return;
	}

	for (int32 Index = 0; Index < Count; ++Index)
	{
		AActor* Actor = SpawnPooledActor(ActorClass, FTransform::Identity);
		if (Actor == nullptr)
		{
			return;
		}

		Release(Actor);
	}
}

void UWPObjectPoolSubsystem::ClearClass(TSubclassOf<AActor> ActorClass)
{
	if (ActorClass == nullptr)
	{
		return;
	}

	FWPPooledActors Pooled;
	if (FreeActors.RemoveAndCopyValue(ActorClass, Pooled))
	{
		DestroyPooledActors(Pooled);
	}
}

void UWPObjectPoolSubsystem::Clear()
{
	for (TPair<TSubclassOf<AActor>, FWPPooledActors>& Entry : FreeActors)
	{
		DestroyPooledActors(Entry.Value);
	}

	FreeActors.Empty();
}

AActor* UWPObjectPoolSubsystem::AcquireInternal(const TSubclassOf<AActor>& ActorClass, const FTransform& SpawnTransform, bool bApplyTransform)
{
	if (ActorClass == nullptr)
	{
		UE_LOG(LogWP, Warning, TEXT("WPObjectPoolSubsystem::Acquire called with a null actor class."));
		return nullptr;
	}

	AActor* Actor = TakeFreeActor(ActorClass);
	if (Actor != nullptr)
	{
		if (bApplyTransform)
		{
			Actor->SetActorTransform(SpawnTransform, false, nullptr, ETeleportType::ResetPhysics);
		}
	}
	else
	{
		Actor = SpawnPooledActor(ActorClass, bApplyTransform ? SpawnTransform : FTransform::Identity);
		if (Actor == nullptr)
		{
			return nullptr;
		}
	}

	ActivateActor(Actor);
	return Actor;
}

AActor* UWPObjectPoolSubsystem::TakeFreeActor(const TSubclassOf<AActor>& ActorClass)
{
	FWPPooledActors* Pooled = FreeActors.Find(ActorClass);
	if (Pooled == nullptr)
	{
		return nullptr;
	}

	// Pop from the tail (LIFO) and skip destroyed actors (IsValid also covers those not
	// yet garbage collected), so they never leak back to the caller.
	while (Pooled->Actors.Num() > 0)
	{
		const FWPPooledActor Entry = Pooled->Actors.Pop(EAllowShrinking::No);
		if (IsValid(Entry.Actor))
		{
			for (UActorComponent* Component : Entry.PausedComponents)
			{
				if (IsValid(Component))
				{
					Component->SetComponentTickEnabled(true);
				}
			}

			return Entry.Actor;
		}
	}

	return nullptr;
}

AActor* UWPObjectPoolSubsystem::SpawnPooledActor(const TSubclassOf<AActor>& ActorClass, const FTransform& SpawnTransform)
{
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		UE_LOG(LogWP, Warning, TEXT("WPObjectPoolSubsystem: cannot spawn '%s' without a valid world."), *ActorClass->GetName());
		return nullptr;
	}

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AActor* Actor = World->SpawnActor<AActor>(ActorClass, SpawnTransform, SpawnParameters);
	if (Actor == nullptr)
	{
		UE_LOG(LogWP, Warning, TEXT("WPObjectPoolSubsystem: failed to spawn an actor of class '%s'."), *ActorClass->GetName());
	}

	return Actor;
}

void UWPObjectPoolSubsystem::ActivateActor(AActor* Actor)
{
	Actor->SetActorHiddenInGame(false);
	Actor->SetActorEnableCollision(true);
	Actor->SetActorTickEnabled(true);

	if (Actor->Implements<UWPPoolable>())
	{
		IWPPoolable::Execute_OnAcquiredFromPool(Actor);
	}
}

FWPPooledActor UWPObjectPoolSubsystem::DeactivateActor(AActor* Actor)
{
	FWPPooledActor Entry;
	Entry.Actor = Actor;

	Actor->SetActorHiddenInGame(true);
	Actor->SetActorEnableCollision(false);
	Actor->SetActorTickEnabled(false);
	StopActorMovement(Actor);

	// Disabling the actor tick does not reach its components (e.g. a projectile movement).
	for (UActorComponent* Component : Actor->GetComponents())
	{
		if (Component != nullptr && Component->IsComponentTickEnabled())
		{
			Component->SetComponentTickEnabled(false);
			Entry.PausedComponents.Add(Component);
		}
	}

	if (Actor->Implements<UWPPoolable>())
	{
		IWPPoolable::Execute_OnReleasedToPool(Actor);
	}

	return Entry;
}

void UWPObjectPoolSubsystem::StopActorMovement(AActor* Actor)
{
	UPrimitiveComponent* RootPrimitive = Cast<UPrimitiveComponent>(Actor->GetRootComponent());
	if (RootPrimitive != nullptr && RootPrimitive->IsSimulatingPhysics())
	{
		RootPrimitive->SetPhysicsLinearVelocity(FVector::ZeroVector);
		RootPrimitive->SetPhysicsAngularVelocityInRadians(FVector::ZeroVector);
	}

	TInlineComponentArray<UMovementComponent*> MovementComponents(Actor);
	for (UMovementComponent* MovementComponent : MovementComponents)
	{
		MovementComponent->StopMovementImmediately();
	}
}

void UWPObjectPoolSubsystem::DestroyPooledActors(FWPPooledActors& Pooled)
{
	for (const FWPPooledActor& Entry : Pooled.Actors)
	{
		if (IsValid(Entry.Actor))
		{
			Entry.Actor->Destroy();
		}
	}

	Pooled.Actors.Reset();
}
