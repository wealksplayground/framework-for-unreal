// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Tests/WPTestWorld.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "EngineUtils.h"
#include "GameFramework/RotatingMovementComponent.h"
#include "Pooling/WPObjectPoolSubsystem.h"
#include "Tests/WPTestTypes.h"

namespace
{
	int32 CountPoolables(const FWPTestWorld& TestWorld)
	{
		int32 Count = 0;
		for (TActorIterator<AWPTestPoolable> It(TestWorld.GetWorld()); It; ++It)
		{
			++Count;
		}

		return Count;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPPoolingReuseTest, "WP.Pooling.Reuse", WPTestFlags)
bool FWPPoolingReuseTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	UWPObjectPoolSubsystem* Pool = TestWorld.GetWorld()->GetSubsystem<UWPObjectPoolSubsystem>();

	AWPTestPoolable* Actor = Cast<AWPTestPoolable>(Pool->Acquire(AWPTestPoolable::StaticClass()));
	if (!TestNotNull(TEXT("An empty pool spawns the actor"), Actor))
	{
		return false;
	}
	TestTrue(TEXT("It is visible, collides and ticks"), !Actor->IsHidden() && Actor->GetActorEnableCollision() && Actor->IsActorTickEnabled());
	TestEqual(TEXT("It is told that it was acquired"), Actor->AcquiredCount, 1);

	Pool->Release(Actor);
	TestTrue(TEXT("Once released it is hidden and stopped"), Actor->IsHidden() && !Actor->GetActorEnableCollision() && !Actor->IsActorTickEnabled());
	TestEqual(TEXT("It is told that it was released"), Actor->ReleasedCount, 1);

	const FVector Location(100.0f, 200.0f, 300.0f);
	TestTrue(TEXT("The same actor is reused"), Pool->AcquireAtTransform(AWPTestPoolable::StaticClass(), FTransform(Location)) == Actor);
	TestTrue(TEXT("In the requested place"), Actor->GetActorLocation().Equals(Location));
	TestTrue(TEXT("Visible, colliding and ticking again"), !Actor->IsHidden() && Actor->GetActorEnableCollision() && Actor->IsActorTickEnabled());
	TestEqual(TEXT("And told again"), Actor->AcquiredCount, 2);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPPoolingPrewarmTest, "WP.Pooling.Prewarm", WPTestFlags)
bool FWPPoolingPrewarmTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	UWPObjectPoolSubsystem* Pool = TestWorld.GetWorld()->GetSubsystem<UWPObjectPoolSubsystem>();

	Pool->Prewarm(AWPTestPoolable::StaticClass(), 3);
	TestEqual(TEXT("Spawns the requested actors"), CountPoolables(TestWorld), 3);

	for (int32 Index = 0; Index < 3; ++Index)
	{
		Pool->Acquire(AWPTestPoolable::StaticClass());
	}
	TestEqual(TEXT("Which are used before spawning more"), CountPoolables(TestWorld), 3);

	Pool->Acquire(AWPTestPoolable::StaticClass());
	TestEqual(TEXT("And then it spawns another one"), CountPoolables(TestWorld), 4);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPPoolingLimitTest, "WP.Pooling.LimitPerClass", WPTestFlags)
bool FWPPoolingLimitTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	UWPObjectPoolSubsystem* Pool = TestWorld.GetWorld()->GetSubsystem<UWPObjectPoolSubsystem>();
	Pool->MaxFreePerClass = 1;

	AActor* First = Pool->Acquire(AWPTestPoolable::StaticClass());
	AActor* Second = Pool->Acquire(AWPTestPoolable::StaticClass());
	Pool->Release(First);
	Pool->Release(Second);
	TestTrue(TEXT("The pool keeps actors up to the limit"), IsValid(First));
	TestFalse(TEXT("And destroys the rest"), IsValid(Second));

	Pool->Clear();
	TestFalse(TEXT("Clear destroys the free ones"), IsValid(First));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPPoolingDoubleReleaseTest, "WP.Pooling.DoubleRelease", WPTestFlags)
bool FWPPoolingDoubleReleaseTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	UWPObjectPoolSubsystem* Pool = TestWorld.GetWorld()->GetSubsystem<UWPObjectPoolSubsystem>();
	AWPTestPoolable* Actor = Cast<AWPTestPoolable>(Pool->Acquire(AWPTestPoolable::StaticClass()));

	AddExpectedMessagePlain(TEXT("because it is already pooled"), ELogVerbosity::Warning);
	Pool->Release(Actor);
	Pool->Release(Actor);
	TestEqual(TEXT("The second release is ignored"), Actor->ReleasedCount, 1);

	const AActor* First = Pool->Acquire(AWPTestPoolable::StaticClass());
	const AActor* Second = Pool->Acquire(AWPTestPoolable::StaticClass());
	TestTrue(TEXT("The actor is not handed out twice"), First != Second);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPPoolingTickTest, "WP.Pooling.ComponentTick", WPTestFlags)
bool FWPPoolingTickTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	UWPObjectPoolSubsystem* Pool = TestWorld.GetWorld()->GetSubsystem<UWPObjectPoolSubsystem>();
	AWPTestPoolable* Actor = Cast<AWPTestPoolable>(Pool->Acquire(AWPTestPoolable::StaticClass()));
	TestTrue(TEXT("One component starts ticking and the other does not"), Actor->TickingComponent->IsComponentTickEnabled() && !Actor->StoppedComponent->IsComponentTickEnabled());

	Pool->Release(Actor);
	TestFalse(TEXT("The pool pauses the components"), Actor->TickingComponent->IsComponentTickEnabled());

	Pool->Acquire(AWPTestPoolable::StaticClass());
	TestTrue(TEXT("The paused one ticks again"), Actor->TickingComponent->IsComponentTickEnabled());
	TestFalse(TEXT("The stopped one stays stopped"), Actor->StoppedComponent->IsComponentTickEnabled());

	return true;
}

#endif
