// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Tests/WPTestWorld.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "GameFramework/Actor.h"
#include "Inspection/WPObjectInspectorPawn.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPInspectionViewTest, "WP.Inspection.FollowsTheView", WPTestFlags)
bool FWPInspectionViewTest::RunTest(const FString& Parameters)
{
	const FVector OriginalLocation(500.0f, 0.0f, 0.0f);

	for (const FRotator& View : { FRotator::ZeroRotator, FRotator(0.0f, 90.0f, 0.0f), FRotator(-30.0f, 200.0f, 0.0f) })
	{
		const FString Case = FString::Printf(TEXT("View %s: "), *View.ToString());
		const FVector Anchor = View.Vector() * 100.0f;
		const FRotationMatrix ViewAxes(View);

		FWPTestWorld TestWorld;
		AWPObjectInspectorPawn* Inspector = TestWorld.Spawn<AWPObjectInspectorPawn>(FTransform(View));
		AActor* Object = TestWorld.Spawn<AActor>(FTransform(OriginalLocation));

		Inspector->Configuration.TransitionDuration = 0.0f;
		Inspector->StartInspection(Object, Anchor, FRotator::ZeroRotator, FVector::OneVector);
		TestWorld.Tick();

		Inspector->SetPanInput(FVector2D(10.0f, 5.0f));
		Inspector->SetRotationInput(FVector2D(0.0f, 30.0f));
		Inspector->SetZoomInput(0.25f);
		TestWorld.Tick(1.0f / 60.0f, 200);

		const FVector PannedLocation = Anchor + ViewAxes.GetUnitAxis(EAxis::Y) * 10.0f + ViewAxes.GetUnitAxis(EAxis::Z) * 5.0f;
		const FQuat TurnedRotation(ViewAxes.GetUnitAxis(EAxis::Y), FMath::DegreesToRadians(30.0f));
		TestTrue(Case + TEXT("pans on the axes of the view"), Object->GetActorLocation().Equals(PannedLocation, 0.1f));
		TestTrue(Case + TEXT("rotates on the axes of the view"), Object->GetActorQuat().AngularDistance(TurnedRotation) < 0.01f);
		TestTrue(Case + TEXT("zooms"), Object->GetActorScale3D().Equals(FVector(1.25f), 0.01f));

		Inspector->EndInspection();
		TestWorld.Tick();
		TestTrue(Case + TEXT("the object returns to its place"), Object->GetActorLocation().Equals(OriginalLocation, 0.1f));
		TestTrue(Case + TEXT("the inspection ends"), Inspector->GetState() == EWPInspectorState::None);
	}

	return true;
}

#endif
