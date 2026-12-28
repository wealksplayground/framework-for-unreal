// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Pooling/WPPoolingOverview.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Pooling/WPObjectPoolSubsystem.h"

namespace
{
	constexpr int32 ActorsPerRow = 4;

	FString GetDisplayName(const UClass* ActorClass)
	{
		FString Name = ActorClass->GetName();
		Name.RemoveFromEnd(TEXT("_C"));
		return Name;
	}
}

void AWPPoolingOverview::BeginPlay()
{
	Super::BeginPlay();
	Pool = GetWorld()->GetSubsystem<UWPObjectPoolSubsystem>();
	Pool->MaxFreePerClass = MaxFreePerClass;
}

void AWPPoolingOverview::BuildControls(UWPSampleOverviewWidget& Controls)
{
	const auto AddClass = [this, &Controls](const FText& ClassTitle, TSubclassOf<AActor> ActorClass)
	{
		Controls.AddGroup(ClassTitle);
		Controls.AddButton(INVTEXT("Acquire"), FSimpleDelegate::CreateUObject(this, &AWPPoolingOverview::Acquire, ActorClass));
		Controls.AddButton(INVTEXT("Release"), FSimpleDelegate::CreateUObject(this, &AWPPoolingOverview::Release, ActorClass));
		Controls.AddRow();
		Controls.AddButton(INVTEXT("Release all of them"), FSimpleDelegate::CreateUObject(this, &AWPPoolingOverview::ReleaseAll, ActorClass));
		Controls.AddRow();
		Controls.AddButton(INVTEXT("Prewarm"), FSimpleDelegate::CreateUObject(this, &AWPPoolingOverview::Prewarm, ActorClass));
		Controls.AddButton(INVTEXT("ClearClass"), FSimpleDelegate::CreateUObject(this, &AWPPoolingOverview::ClearClass, ActorClass));
	};

	AddClass(INVTEXT("Balls"), BallClass);
	AddClass(INVTEXT("Crates"), CrateClass);

	Controls.AddGroup(INVTEXT("Destroyed actors"));
	Controls.AddButton(INVTEXT("Destroy one in the pool"), FSimpleDelegate::CreateUObject(this, &AWPPoolingOverview::DestroyPooledActor));

	Controls.AddGroup(INVTEXT("Everything"));
	Controls.AddButton(INVTEXT("Clear"), FSimpleDelegate::CreateUObject(this, &AWPPoolingOverview::ClearAll), EWPSampleButtonStyle::Primary);
}

FString AWPPoolingOverview::GetState() const
{
	return FString::Printf(TEXT("In use: %d\nIn the pool: %d\nCreated by Acquire: %d\nReused: %d\nMaxFreePerClass: %d"), UsedActors.Num(), PooledActors.Num(), NumCreated, NumReused, MaxFreePerClass);
}

void AWPPoolingOverview::Acquire(TSubclassOf<AActor> ActorClass)
{
	AActor* Actor = Pool->Acquire(ActorClass);
	const bool bReused = PooledActors.Contains(Actor);
	(bReused ? NumReused : NumCreated)++;
	UsedActors.Add(Actor);
	AddMessage(FString::Printf(TEXT("Acquire(%s)  →  %s"), *GetDisplayName(ActorClass), bReused ? TEXT("reused") : TEXT("created")));
	Refresh();
}

void AWPPoolingOverview::Release(TSubclassOf<AActor> ActorClass)
{
	const int32 Index = UsedActors.IndexOfByPredicate([ActorClass](const AActor* Actor) { return Actor->IsA(ActorClass); });
	if (Index == INDEX_NONE)
	{
		return;
	}

	AActor* Actor = UsedActors[Index];
	UsedActors.RemoveAt(Index);
	Pool->Release(Actor);

	// A full pool destroys the actor instead of keeping it.
	AddMessage(FString::Printf(TEXT("Release(%s)  →  %s"), *GetDisplayName(ActorClass), IsValid(Actor) ? TEXT("in the pool") : TEXT("destroyed")));
	Refresh();
}

void AWPPoolingOverview::ReleaseAll(TSubclassOf<AActor> ActorClass)
{
	while (UsedActors.ContainsByPredicate([ActorClass](const AActor* Actor) { return Actor->IsA(ActorClass); }))
	{
		Release(ActorClass);
	}
}

void AWPPoolingOverview::Prewarm(TSubclassOf<AActor> ActorClass)
{
	AddMessage(FString::Printf(TEXT("Prewarm(%s, %d)"), *GetDisplayName(ActorClass), PrewarmCount));
	Pool->Prewarm(ActorClass, PrewarmCount);
	Refresh();
}

void AWPPoolingOverview::ClearClass(TSubclassOf<AActor> ActorClass)
{
	AddMessage(FString::Printf(TEXT("ClearClass(%s)"), *GetDisplayName(ActorClass)));
	Pool->ClearClass(ActorClass);
	Refresh();
}

void AWPPoolingOverview::ClearAll()
{
	AddMessage(TEXT("Clear()"));
	Pool->Clear();
	Refresh();
}

void AWPPoolingOverview::DestroyPooledActor()
{
	if (PooledActors.IsEmpty())
	{
		return;
	}

	// The pool discards the destroyed actors and looks for the next valid one.
	AActor* Actor = PooledActors.Last();
	AddMessage(FString::Printf(TEXT("Destroy a pooled %s"), *GetDisplayName(Actor->GetClass())));
	Actor->Destroy();
	Refresh();
}

void AWPPoolingOverview::Refresh()
{
	PooledActors.RemoveAll([this](const AActor* Actor) { return !IsValid(Actor) || UsedActors.Contains(Actor); });
	for (const TSubclassOf<AActor>& ActorClass : { BallClass, CrateClass })
	{
		for (TActorIterator<AActor> It(GetWorld(), ActorClass); It; ++It)
		{
			if (!UsedActors.Contains(*It))
			{
				PooledActors.AddUnique(*It);

				// The pool hides its actors. They are visible here only to show what it does.
				It->SetActorHiddenInGame(false);
			}
		}
	}

	Arrange(UsedActors, *UsedArea);
	Arrange(PooledActors, *PooledArea);
}

void AWPPoolingOverview::Arrange(const TArray<TObjectPtr<AActor>>& Actors, const AActor& Area) const
{
	for (int32 Index = 0; Index < Actors.Num(); ++Index)
	{
		Actors[Index]->SetActorLocation(Area.GetActorLocation() + Spacing * FVector(-(Index / ActorsPerRow), Index % ActorsPerRow, 0.0));
	}
}
