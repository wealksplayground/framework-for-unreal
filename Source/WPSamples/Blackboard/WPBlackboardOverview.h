// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Shared/WPSampleOverview.h"
#include "WPBlackboardOverview.generated.h"

class AWPSampleLabel;
class UWPBlackboardSubsystem;

/** Calls the operations of the blackboard with three keys of different types. Each object only reads its own key. */
UCLASS()
class AWPBlackboardOverview : public AWPSampleOverview
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void BuildControls(UWPSampleOverviewWidget& Controls) override;
	virtual FString GetState() const override;

	/** Coins of the pallet. As many of them are visible as the value of their key says. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TArray<TObjectPtr<AActor>> Coins;

	/** Label that shows the note. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AWPSampleLabel> NoteLabel;

	/** Drone that flies to the destination. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AActor> Drone;

	/** Speed of the drone. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", Units = "cm/s"))
	float DroneSpeed = 400.0f;

	/** Destinations that the sample uses in turn. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples", meta = (MakeEditWidget))
	TArray<FVector> Destinations;

private:
	void SetCoins();
	void GetCoins();
	void SetNote();
	void GetNote();
	void SetDestination();
	void GetDestination();
	void ContainsKey(FGameplayTag Key);
	void RemoveKey(FGameplayTag Key);
	void ClearAll();

	// Updates the object that reads the key.
	void ShowValue(FGameplayTag Key);

	UFUNCTION()
	void HandleValueChanged(FGameplayTag Key);

	UPROPERTY(Transient)
	TObjectPtr<UWPBlackboardSubsystem> Blackboard;

	FVector DroneBase = FVector::ZeroVector;
	FVector DroneTarget = FVector::ZeroVector;
	int32 NextDestination = 0;
};
