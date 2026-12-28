// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Signals/WPSignalsOverview.h"
#include "Components/PointLightComponent.h"
#include "Engine/GameInstance.h"
#include "NativeGameplayTags.h"

UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_DoorOpened, "Samples.Signals.DoorOpened");
UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_PowerOn, "Samples.Signals.PowerOn");

namespace
{
	const TCHAR* const LampNames[] = { TEXT("A"), TEXT("B") };
}

AWPSignalLamp::AWPSignalLamp()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));

	Light = CreateDefaultSubobject<UPointLightComponent>(TEXT("Light"));
	Light->SetupAttachment(RootComponent);
	Light->SetIntensityUnits(ELightUnits::Candelas);
	Light->SetIntensity(0.0f);
}

void AWPSignalLamp::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Light->SetIntensity(FMath::FInterpConstantTo(Light->Intensity, 0.0f, DeltaSeconds, FlashIntensity));
}

void AWPSignalLamp::Flash()
{
	++Flashes;
	Light->SetIntensity(FlashIntensity);
}

void AWPSignalsOverview::BeginPlay()
{
	Signals = GetGameInstance()->GetSubsystem<UWPSignalSubsystem>();
	Super::BeginPlay();
	RefreshButtons();
}

void AWPSignalsOverview::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// The signals live as long as the game instance, so the sample leaves them as they were.
	for (const FSubscription& Subscription : Subscriptions)
	{
		Signals->Unsubscribe(Subscription.Handle);
	}
	Signals->ClearSticky(TAG_PowerOn);
	Super::EndPlay(EndPlayReason);
}

void AWPSignalsOverview::BuildControls(UWPSampleOverviewWidget& Controls)
{
	const auto AddSignal = [this, &Controls](const FText& SignalTitle, FGameplayTag Signal, bool bSticky)
	{
		Controls.AddGroup(SignalTitle);
		const int32 First = Subscriptions.Num();
		for (int32 Lamp = 0; Lamp < Lamps.Num(); ++Lamp)
		{
			FSubscription& Subscription = Subscriptions.AddDefaulted_GetRef();
			Subscription.Signal = Signal;
			Subscription.Lamp = Lamp;
			Subscription.SubscribeButton = Controls.AddButton(FText::FromString(FString::Printf(TEXT("Subscribe %s"), LampNames[Lamp])),
				FSimpleDelegate::CreateUObject(this, &AWPSignalsOverview::Subscribe, Signal, Lamp));
		}
		Controls.AddRow();
		for (int32 Lamp = 0; Lamp < Lamps.Num(); ++Lamp)
		{
			Subscriptions[First + Lamp].UnsubscribeButton = Controls.AddButton(FText::FromString(FString::Printf(TEXT("Unsubscribe %s"), LampNames[Lamp])),
				FSimpleDelegate::CreateUObject(this, &AWPSignalsOverview::Unsubscribe, Signal, Lamp));
		}
		Controls.AddRow();
		Controls.AddButton(INVTEXT("Broadcast"), FSimpleDelegate::CreateUObject(this, &AWPSignalsOverview::Broadcast, Signal, bSticky), EWPSampleButtonStyle::Dark);
		if (bSticky)
		{
			Controls.AddButton(INVTEXT("ClearSticky"), FSimpleDelegate::CreateUObject(this, &AWPSignalsOverview::ClearSticky, Signal));
		}
	};

	AddSignal(INVTEXT("DoorOpened"), TAG_DoorOpened, false);
	AddSignal(INVTEXT("PowerOn · Sticky"), TAG_PowerOn, true);

	Controls.AddGroup(INVTEXT("Everything"));
	Controls.AddButton(INVTEXT("Clear"), FSimpleDelegate::CreateUObject(this, &AWPSignalsOverview::ClearAll), EWPSampleButtonStyle::Primary);
}

FString AWPSignalsOverview::GetState() const
{
	return FString::Printf(TEXT("Lamp A notified: %d\nLamp B notified: %d"), Lamps[0]->GetFlashes(), Lamps[1]->GetFlashes());
}

void AWPSignalsOverview::Subscribe(FGameplayTag Signal, int32 Lamp)
{
	AddMessage(FString::Printf(TEXT("Subscribe(%s, %s)"), *Signal.GetTagLeafName().ToString(), LampNames[Lamp]));

	// A sticky signal that was already broadcast calls the lamp at once.
	FWPSignalDelegate Callback;
	Callback.BindDynamic(Lamps[Lamp].Get(), &AWPSignalLamp::Flash);
	FindSubscription(Signal, Lamp).Handle = Signals->Subscribe(Signal, Callback);
	RefreshButtons();
}

void AWPSignalsOverview::Unsubscribe(FGameplayTag Signal, int32 Lamp)
{
	AddMessage(FString::Printf(TEXT("Unsubscribe(%s, %s)"), *Signal.GetTagLeafName().ToString(), LampNames[Lamp]));

	FSubscription& Subscription = FindSubscription(Signal, Lamp);
	Signals->Unsubscribe(Subscription.Handle);
	Subscription.Handle = FWPSignalHandle();
	RefreshButtons();
}

void AWPSignalsOverview::Broadcast(FGameplayTag Signal, bool bSticky)
{
	AddMessage(FString::Printf(TEXT("Broadcast(%s, %s)"), *Signal.GetTagLeafName().ToString(), bSticky ? TEXT("sticky") : TEXT("not sticky")));
	Signals->Broadcast(Signal, bSticky);
}

void AWPSignalsOverview::ClearSticky(FGameplayTag Signal)
{
	AddMessage(FString::Printf(TEXT("ClearSticky(%s)"), *Signal.GetTagLeafName().ToString()));
	Signals->ClearSticky(Signal);
}

void AWPSignalsOverview::ClearAll()
{
	AddMessage(TEXT("Clear()"));
	Signals->Clear();
	for (FSubscription& Subscription : Subscriptions)
	{
		Subscription.Handle = FWPSignalHandle();
	}
	RefreshButtons();
}

void AWPSignalsOverview::RefreshButtons()
{
	for (const FSubscription& Subscription : Subscriptions)
	{
		const bool bSubscribed = Subscription.Handle.IsValid();
		Subscription.SubscribeButton->SetAvailable(!bSubscribed);
		Subscription.UnsubscribeButton->SetAvailable(bSubscribed);
	}
}

AWPSignalsOverview::FSubscription& AWPSignalsOverview::FindSubscription(FGameplayTag Signal, int32 Lamp)
{
	return *Subscriptions.FindByPredicate([&](const FSubscription& Subscription)
	{
		return Subscription.Signal == Signal && Subscription.Lamp == Lamp;
	});
}
