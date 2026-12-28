// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Shared/WPSampleOverview.h"
#include "Signals/WPSignalSubsystem.h"
#include "WPSignalsOverview.generated.h"

class UPointLightComponent;

/** Lamp that flashes each time that a signal reaches it. */
UCLASS(Abstract)
class AWPSignalLamp : public AActor
{
	GENERATED_BODY()

public:
	AWPSignalLamp();

	virtual void Tick(float DeltaSeconds) override;

	/** Callback of the signals. */
	UFUNCTION()
	void Flash();

	int32 GetFlashes() const { return Flashes; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UPointLightComponent> Light;

	/** Intensity at the start of the flash, which lasts one second. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0", Units = "cd"))
	float FlashIntensity = 60.0f;

private:
	int32 Flashes = 0;
};

/** Calls the operations of the signals with a normal one and with one that is remembered for the later subscribers. */
UCLASS()
class AWPSignalsOverview : public AWPSampleOverview
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void BuildControls(UWPSampleOverviewWidget& Controls) override;
	virtual FString GetState() const override;

	/** The two lamps that subscribe to the signals. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TArray<TObjectPtr<AWPSignalLamp>> Lamps;

private:
	void Subscribe(FGameplayTag Signal, int32 Lamp);
	void Unsubscribe(FGameplayTag Signal, int32 Lamp);
	void Broadcast(FGameplayTag Signal, bool bSticky);
	void ClearSticky(FGameplayTag Signal);
	void ClearAll();

	// Only the operations that apply can be pressed.
	void RefreshButtons();

	struct FSubscription
	{
		FGameplayTag Signal;
		int32 Lamp = 0;
		FWPSignalHandle Handle;
		TWeakObjectPtr<UWPSampleButton> SubscribeButton;
		TWeakObjectPtr<UWPSampleButton> UnsubscribeButton;
	};

	FSubscription& FindSubscription(FGameplayTag Signal, int32 Lamp);

	TArray<FSubscription> Subscriptions;

	UPROPERTY(Transient)
	TObjectPtr<UWPSignalSubsystem> Signals;
};
