// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Tests/WPTestWorld.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Signals/WPSignalSubsystem.h"
#include "Tests/WPTestTypes.h"
#include "UObject/StrongObjectPtr.h"

namespace
{
	FWPSignalDelegate BindTo(const TStrongObjectPtr<UWPTestListener>& Listener)
	{
		FWPSignalDelegate Callback;
		Callback.BindDynamic(Listener.Get(), &UWPTestListener::HandleSignal);
		return Callback;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPSignalSubscribeTest, "WP.Signals.Subscribe", WPTestFlags)
bool FWPSignalSubscribeTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	UWPSignalSubsystem* Signals = TestWorld.GetGameInstanceSubsystem<UWPSignalSubsystem>();
	const FGameplayTag Signal = MakeWPTestTag(TEXT("WP.Test.Signal"));
	const TStrongObjectPtr<UWPTestListener> First(NewObject<UWPTestListener>());
	const TStrongObjectPtr<UWPTestListener> Second(NewObject<UWPTestListener>());

	const FWPSignalHandle FirstHandle = Signals->Subscribe(Signal, BindTo(First));
	TestTrue(TEXT("The handle is valid"), FirstHandle.IsValid());
	Signals->Subscribe(Signal, BindTo(Second));

	Signals->Broadcast(MakeWPTestTag(TEXT("WP.Test.Other")));
	TestEqual(TEXT("Another signal is not received"), First->SignalCount, 0);

	Signals->Broadcast(Signal);
	TestEqual(TEXT("The first one receives the signal"), First->SignalCount, 1);
	TestEqual(TEXT("The second one receives the signal"), Second->SignalCount, 1);

	Signals->Unsubscribe(FirstHandle);
	Signals->Broadcast(Signal);
	TestEqual(TEXT("The unsubscribed one receives nothing"), First->SignalCount, 1);
	TestEqual(TEXT("The other one stays subscribed"), Second->SignalCount, 2);

	Signals->Clear();
	Signals->Broadcast(Signal);
	TestEqual(TEXT("Clear removes every subscription"), Second->SignalCount, 2);

	AddExpectedMessagePlain(TEXT("Subscribe ignored"), ELogVerbosity::Warning, EAutomationExpectedMessageFlags::Contains, 2);
	TestFalse(TEXT("The empty signal is rejected"), Signals->Subscribe(FGameplayTag(), BindTo(First)).IsValid());
	TestFalse(TEXT("An unbound callback is rejected"), Signals->Subscribe(Signal, FWPSignalDelegate()).IsValid());

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPSignalStickyTest, "WP.Signals.Sticky", WPTestFlags)
bool FWPSignalStickyTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	UWPSignalSubsystem* Signals = TestWorld.GetGameInstanceSubsystem<UWPSignalSubsystem>();
	const FGameplayTag Signal = MakeWPTestTag(TEXT("WP.Test.Signal"));
	const TStrongObjectPtr<UWPTestListener> Replayed(NewObject<UWPTestListener>());
	const TStrongObjectPtr<UWPTestListener> NotReplayed(NewObject<UWPTestListener>());
	const TStrongObjectPtr<UWPTestListener> Late(NewObject<UWPTestListener>());

	Signals->Broadcast(Signal, true);
	Signals->Subscribe(Signal, BindTo(Replayed));
	TestEqual(TEXT("A later subscriber receives it at once"), Replayed->SignalCount, 1);

	Signals->Subscribe(Signal, BindTo(NotReplayed), false);
	TestEqual(TEXT("Unless it asks not to"), NotReplayed->SignalCount, 0);

	Signals->ClearSticky(Signal);
	Signals->Subscribe(Signal, BindTo(Late));
	TestEqual(TEXT("Nor once it is forgotten"), Late->SignalCount, 0);

	Signals->Broadcast(Signal);
	TestTrue(TEXT("The next one reaches all of them"), Replayed->SignalCount == 2 && NotReplayed->SignalCount == 1 && Late->SignalCount == 1);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPSignalReentrantTest, "WP.Signals.ChangedWhileBroadcasting", WPTestFlags)
bool FWPSignalReentrantTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	UWPSignalSubsystem* Signals = TestWorld.GetGameInstanceSubsystem<UWPSignalSubsystem>();
	const FGameplayTag Signal = MakeWPTestTag(TEXT("WP.Test.Signal"));
	const TStrongObjectPtr<UWPTestListener> Once(NewObject<UWPTestListener>());
	const TStrongObjectPtr<UWPTestListener> Always(NewObject<UWPTestListener>());
	const TStrongObjectPtr<UWPTestListener> Added(NewObject<UWPTestListener>());

	// The first subscriber leaves on its first notice and brings another one in.
	const FWPSignalHandle OnceHandle = Signals->Subscribe(Signal, BindTo(Once));
	Signals->Subscribe(Signal, BindTo(Always));
	Once->WhenSignaled = [Signals, OnceHandle, Signal, &Added]()
	{
		Signals->Unsubscribe(OnceHandle);
		Signals->Subscribe(Signal, BindTo(Added));
	};

	Signals->Broadcast(Signal);
	TestEqual(TEXT("The one that leaves receives this signal"), Once->SignalCount, 1);
	TestEqual(TEXT("The rest are not skipped"), Always->SignalCount, 1);
	TestEqual(TEXT("The new one waits for the next signal"), Added->SignalCount, 0);

	Signals->Broadcast(Signal);
	TestEqual(TEXT("The one that left receives nothing more"), Once->SignalCount, 1);
	TestEqual(TEXT("The rest receive the next signal"), Always->SignalCount, 2);
	TestEqual(TEXT("The new one receives the next signal"), Added->SignalCount, 1);

	return true;
}

#endif
