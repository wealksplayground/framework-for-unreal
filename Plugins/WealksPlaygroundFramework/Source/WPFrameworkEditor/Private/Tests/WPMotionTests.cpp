// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Tests/WPTestWorld.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "GameFramework/Actor.h"
#include "Motion/WPSinusoidalComponent.h"
#include "Motion/WPWanderComponent.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPMotionDefaultsTest, "WP.Motion.VisibleByDefault", WPTestFlags)
bool FWPMotionDefaultsTest::RunTest(const FString& Parameters)
{
	// Just added to an actor, a motion has to be noticeable and stay within its 50 cm.
	for (UClass* ComponentClass : { UWPSinusoidalComponent::StaticClass(), UWPWanderComponent::StaticClass() })
	{
		FWPTestWorld TestWorld;
		AActor* Actor = TestWorld.Spawn<AActor>();
		NewObject<UActorComponent>(Actor, ComponentClass)->RegisterComponent();

		float FarthestDistance = 0.0f;
		for (int32 Frame = 0; Frame < 200; ++Frame)
		{
			TestWorld.Tick();
			FarthestDistance = FMath::Max(FarthestDistance, static_cast<float>(Actor->GetActorLocation().Size()));
		}

		TestTrue(FString::Printf(TEXT("%s moves %.1f cm"), *ComponentClass->GetName(), FarthestDistance), FarthestDistance > 10.0f && FarthestDistance < 51.0f);
	}

	return true;
}

#endif
