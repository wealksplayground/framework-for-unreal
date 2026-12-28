// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Shared/WPSampleOverview.h"
#include "WPPoolingOverview.generated.h"

class UWPObjectPoolSubsystem;

/** Takes and releases actors of two classes. The floor shows which ones are in use and which ones wait in the pool. */
UCLASS()
class AWPPoolingOverview : public AWPSampleOverview
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void BuildControls(UWPSampleOverviewWidget& Controls) override;
	virtual FString GetState() const override;

	/** First class of the pool. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TSubclassOf<AActor> BallClass;

	/** Second class of the pool. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TSubclassOf<AActor> CrateClass;

	/** Free actors that the pool keeps of each class. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	int32 MaxFreePerClass = 4;

	/** Actors that Prewarm creates. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "1"))
	int32 PrewarmCount = 3;

	/** Place of the first actor in use. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AActor> UsedArea;

	/** Place of the first actor of the pool. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AActor> PooledArea;

	/** Distance between the actors. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", Units = "cm"))
	float Spacing = 70.0f;

private:
	void Acquire(TSubclassOf<AActor> ActorClass);
	void Release(TSubclassOf<AActor> ActorClass);
	void ReleaseAll(TSubclassOf<AActor> ActorClass);
	void Prewarm(TSubclassOf<AActor> ActorClass);
	void ClearClass(TSubclassOf<AActor> ActorClass);
	void ClearAll();
	void DestroyPooledActor();

	// Finds what the pool keeps and shows both groups on the floor.
	void Refresh();
	void Arrange(const TArray<TObjectPtr<AActor>>& Actors, const AActor& Area) const;

	UPROPERTY(Transient)
	TObjectPtr<UWPObjectPoolSubsystem> Pool;

	UPROPERTY(Transient)
	TArray<TObjectPtr<AActor>> UsedActors;

	UPROPERTY(Transient)
	TArray<TObjectPtr<AActor>> PooledActors;

	int32 NumCreated = 0;
	int32 NumReused = 0;
};
