// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Tests/WPTestWorld.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Detection/WPObjectDetectorComponent.h"
#include "Tests/WPTestTypes.h"

namespace
{
	// Detector that reports Actors. It only updates when the test asks for it.
	UWPObjectDetectorComponent* CreateDetector(FWPTestWorld& TestWorld, const TArray<AActor*>& Actors)
	{
		UWPObjectDetectorComponent* Detector = NewObject<UWPObjectDetectorComponent>(TestWorld.Spawn<AActor>());
		UWPTestDetectionStrategy* Strategy = NewObject<UWPTestDetectionStrategy>(Detector);
		Strategy->Actors.Append(Actors);
		Detector->Strategy = Strategy;
		Detector->bUpdateOnTick = false;
		Detector->RegisterComponent();
		return Detector;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPDetectionNoticesTest, "WP.Detection.Notices", WPTestFlags)
bool FWPDetectionNoticesTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	AWPTestDetectable* Target = TestWorld.Spawn<AWPTestDetectable>();
	UWPObjectDetectorComponent* Detector = CreateDetector(TestWorld, { Target });

	Detector->UpdateDetection();
	Detector->UpdateDetection();
	TestEqual(TEXT("Detected once while it stays in range"), Target->DetectedCount, 1);
	TestEqual(TEXT("Not lost while it stays in range"), Target->LostCount, 0);

	CastChecked<UWPTestDetectionStrategy>(Detector->Strategy)->Actors.Reset();
	Detector->UpdateDetection();
	Detector->UpdateDetection();
	TestEqual(TEXT("Lost once when it leaves"), Target->LostCount, 1);
	TestEqual(TEXT("Nothing left in the detected set"), Detector->GetDetectedActors().Num(), 0);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPDetectionDestroyedTest, "WP.Detection.DetectorDestroyed", WPTestFlags)
bool FWPDetectionDestroyedTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	AWPTestDetectable* Target = TestWorld.Spawn<AWPTestDetectable>();
	UWPObjectDetectorComponent* Detector = CreateDetector(TestWorld, { Target });

	Detector->UpdateDetection();
	Detector->GetOwner()->Destroy();
	TestEqual(TEXT("Lost once when the detector disappears"), Target->LostCount, 1);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPDetectionPlainActorTest, "WP.Detection.PlainActor", WPTestFlags)
bool FWPDetectionPlainActorTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	AWPTestDetectable* Target = TestWorld.Spawn<AWPTestDetectable>();
	UWPObjectDetectorComponent* Detector = CreateDetector(TestWorld, { TestWorld.Spawn<AActor>(), nullptr, Target });

	Detector->UpdateDetection();
	TestEqual(TEXT("Actors without the interface are ignored"), Detector->GetDetectedActors().Num(), 1);
	TestEqual(TEXT("The detectable one is notified"), Target->DetectedCount, 1);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPDetectionReentrantClearTest, "WP.Detection.ChangedWhileClearing", WPTestFlags)
bool FWPDetectionReentrantClearTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	AWPTestDetectable* First = TestWorld.Spawn<AWPTestDetectable>();
	AWPTestDetectable* Second = TestWorld.Spawn<AWPTestDetectable>();
	UWPObjectDetectorComponent* Detector = CreateDetector(TestWorld, { First, Second });
	Detector->UpdateDetection();

	bool bReentered = false;
	First->WhenLost = [&bReentered, Detector]()
	{
		if (!bReentered)
		{
			bReentered = true;
			Detector->ClearDetection();
			Detector->UpdateDetection();
		}
	};
	Detector->ClearDetection();

	const TArray<AActor*> Detected = Detector->GetDetectedActors();
	for (AWPTestDetectable* Target : { First, Second })
	{
		const FString Case = Target == First ? TEXT("First actor: ") : TEXT("Second actor: ");
		TestEqual(Case + TEXT("repeated notices"), Target->RepeatedNotices, 0);
		TestEqual(Case + TEXT("the detected set matches its last notice"), Detected.Contains(Target), Target->bIsDetected);
	}

	return true;
}

#endif
