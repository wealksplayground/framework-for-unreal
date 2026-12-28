// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Tests/WPTestWorld.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Camera/CameraComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Character/WPBreathingComponent.h"
#include "Character/WPCameraRecenterComponent.h"
#include "Character/WPCharacterBase.h"
#include "Character/WPCharacterMovementComponent.h"
#include "Character/WPShoulderSwapComponent.h"
#include "Character/WPTopDownArmComponent.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"

namespace
{
	double GetCameraYaw(const FWPTestWorld& TestWorld)
	{
		return TestWorld.GetController()->PlayerCameraManager->GetCameraRotation().Yaw;
	}

	// Degrees between where the character moves with W held and where the camera looks.
	double GetForwardError(FWPTestWorld& TestWorld)
	{
		TestWorld.SendKey(EKeys::W, IE_Pressed);
		TestWorld.Tick(1.0f / 60.0f, 10);

		const double MovementYaw = TestWorld.GetCharacter()->GetWPCharacterMovement()->GetCurrentAcceleration().Rotation().Yaw;
		return FRotator::NormalizeAxis(MovementYaw - GetCameraYaw(TestWorld));
	}

	// Degrees turned while the right stick is held for one second.
	float TurnWithStick(int32 FramesPerSecond)
	{
		FWPTestWorld TestWorld;
		if (!TestWorld.PossessCharacter(TEXT("ThirdPerson")))
		{
			return 0.0f;
		}

		float Turned = 0.0f;
		for (int32 Frame = 0; Frame < FramesPerSecond; ++Frame)
		{
			const float PreviousYaw = TestWorld.GetController()->GetControlRotation().Yaw;
			TestWorld.SendKey(EKeys::Gamepad_RightX, IE_Axis);
			TestWorld.Tick(1.0f / FramesPerSecond);
			Turned += FRotator::NormalizeAxis(TestWorld.GetController()->GetControlRotation().Yaw - PreviousYaw);
		}

		return Turned;
	}

	// Degrees turned by the same mouse movement, received in a single frame.
	float TurnWithMouse(int32 FramesPerSecond)
	{
		FWPTestWorld TestWorld;
		if (!TestWorld.PossessCharacter(TEXT("ThirdPerson")))
		{
			return 0.0f;
		}

		TestWorld.SendKey(EKeys::MouseX, IE_Axis, 10.0f);
		TestWorld.Tick(1.0f / FramesPerSecond);
		return FRotator::NormalizeAxis(TestWorld.GetController()->GetControlRotation().Yaw);
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPCharacterLookTest, "WP.Character.Look", WPTestFlags)
bool FWPCharacterLookTest::RunTest(const FString& Parameters)
{
	// The stick is a speed and the mouse a distance: neither can depend on the frame rate.
	for (const int32 FramesPerSecond : { 30, 60, 120 })
	{
		TestEqual(FString::Printf(TEXT("Degrees per second with the stick at %d FPS"), FramesPerSecond), TurnWithStick(FramesPerSecond), 150.0f, 1.0f);
	}

	const float MouseTurn = TurnWithMouse(30);
	TestTrue(TEXT("The mouse turns the camera"), MouseTurn > 0.1f);
	TestEqual(TEXT("Degrees with the mouse at 120 FPS"), TurnWithMouse(120), MouseTurn, 0.01f);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPCharacterSprintTest, "WP.Character.Sprint", WPTestFlags)
bool FWPCharacterSprintTest::RunTest(const FString& Parameters)
{
	for (const TCHAR* Variant : WPCharacterVariants)
	{
		for (const FKey& Key : { EKeys::LeftShift, EKeys::Gamepad_LeftThumbstick })
		{
			const FString Case = FString::Printf(TEXT("%s, %s: "), Variant, *Key.ToString());

			FWPTestWorld TestWorld;
			if (!TestTrue(Case + TEXT("possessed"), TestWorld.PossessCharacter(Variant)))
			{
				continue;
			}

			const UWPCharacterMovementComponent* Movement = TestWorld.GetCharacter()->GetWPCharacterMovement();
			TestEqual(Case + TEXT("speed before sprinting"), Movement->MaxWalkSpeed, Movement->WalkSpeed);

			TestWorld.SendKey(Key, IE_Pressed);
			TestWorld.Tick();
			TestEqual(Case + TEXT("speed with the key held"), Movement->MaxWalkSpeed, Movement->RunSpeed);

			TestWorld.SendKey(Key, IE_Released, 0.0f);
			TestWorld.Tick();
			TestEqual(Case + TEXT("speed after releasing the key"), Movement->MaxWalkSpeed, Movement->WalkSpeed);

			TestWorld.SendKey(Key, IE_Pressed);
			TestWorld.Tick();
			TestWorld.GetController()->UnPossess();
			TestEqual(Case + TEXT("speed after losing the controller"), Movement->MaxWalkSpeed, Movement->WalkSpeed);
		}
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPCharacterCrouchTest, "WP.Character.CrouchWithoutController", WPTestFlags)
bool FWPCharacterCrouchTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	if (!TestTrue(TEXT("The character is possessed"), TestWorld.PossessCharacter(TEXT("ThirdPerson"))))
	{
		return false;
	}

	const AWPCharacterBase* Character = TestWorld.GetCharacter();
	const UCapsuleComponent* Capsule = Character->GetCapsuleComponent();
	const float StandingHalfHeight = Capsule->GetUnscaledCapsuleHalfHeight();

	TestWorld.SendKey(EKeys::LeftControl, IE_Pressed);
	TestWorld.Tick(1.0f / 60.0f, 60);
	TestTrue(TEXT("Crouches with the key held"), Character->IsCrouched());
	TestTrue(TEXT("The capsule shrinks"), Capsule->GetUnscaledCapsuleHalfHeight() < StandingHalfHeight);

	// The release of the key never reaches a character without a controller.
	TestWorld.GetController()->UnPossess();
	TestWorld.Tick(1.0f / 60.0f, 60);
	TestFalse(TEXT("Stands up after losing the controller"), Character->IsCrouched());
	TestEqual(TEXT("The capsule recovers its height"), Capsule->GetUnscaledCapsuleHalfHeight(), StandingHalfHeight);
	TestEqual(TEXT("The crouch progress returns to zero"), Character->GetWPCharacterMovement()->GetCrouchProgress(), 0.0f);

	TestWorld.GetController()->Possess(TestWorld.GetCharacter());
	TestWorld.Tick(1.0f / 60.0f, 60);
	TestFalse(TEXT("Still stands when possessed again"), Character->IsCrouched());

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPCharacterFacingTest, "WP.Character.Facing", WPTestFlags)
bool FWPCharacterFacingTest::RunTest(const FString& Parameters)
{
	// With a camera of their own, the characters turn towards the movement.
	for (const TCHAR* Variant : { TEXT("ThirdPerson"), TEXT("TopDown") })
	{
		FWPTestWorld TestWorld;
		if (!TestTrue(FString::Printf(TEXT("%s: possessed"), Variant), TestWorld.PossessCharacter(Variant)))
		{
			continue;
		}

		TestWorld.SendKey(EKeys::D, IE_Pressed);
		TestWorld.Tick(1.0f / 60.0f, 60);
		const double Turned = FRotator::NormalizeAxis(TestWorld.GetCharacter()->GetActorRotation().Yaw - GetCameraYaw(TestWorld));
		TestEqual(FString::Printf(TEXT("%s: degrees from the camera after moving to the right"), Variant), Turned, 90.0, 1.0);
	}

	// The others always look where the camera does.
	for (const TCHAR* Variant : { TEXT("FirstPerson"), TEXT("Shoulder") })
	{
		FWPTestWorld TestWorld;
		if (!TestTrue(FString::Printf(TEXT("%s: possessed"), Variant), TestWorld.PossessCharacter(Variant)))
		{
			continue;
		}

		TestWorld.SendKey(EKeys::D, IE_Pressed);
		TestWorld.Tick(1.0f / 60.0f, 60);
		TestEqual(FString::Printf(TEXT("%s: yaw after moving to the right"), Variant), TestWorld.GetCharacter()->GetActorRotation().Yaw, 0.0, 1.0);
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPCharacterForwardTest, "WP.Character.ForwardFollowsCamera", WPTestFlags)
bool FWPCharacterForwardTest::RunTest(const FString& Parameters)
{
	for (const TCHAR* Variant : WPCharacterVariants)
	{
		FWPTestWorld TestWorld;
		if (!TestTrue(FString::Printf(TEXT("%s: possessed"), Variant), TestWorld.PossessCharacter(Variant)))
		{
			continue;
		}

		TestWorld.Tick();
		const double InitialYaw = GetCameraYaw(TestWorld);
		for (int32 Frame = 0; Frame < 30; ++Frame)
		{
			TestWorld.SendKey(EKeys::Gamepad_RightX, IE_Axis);
			TestWorld.Tick();
		}

		TestWorld.SendKey(EKeys::Gamepad_RightX, IE_Axis, 0.0f);
		TestEqual(FString::Printf(TEXT("%s: degrees between the movement and the camera"), Variant), GetForwardError(TestWorld), 0.0, 1.0);

		// Half a second with the stick, except with the fixed camera.
		const double ExpectedTurn = FCString::Strcmp(Variant, TEXT("TopDown")) == 0 ? 0.0 : 75.0;
		TestEqual(FString::Printf(TEXT("%s: degrees turned by the camera"), Variant), GetCameraYaw(TestWorld) - InitialYaw, ExpectedTurn, 1.0);
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPCharacterTopDownCameraTest, "WP.Character.TopDownCamera", WPTestFlags)
bool FWPCharacterTopDownCameraTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	if (!TestTrue(TEXT("The character is possessed"), TestWorld.PossessCharacter(TEXT("TopDown"))))
	{
		return false;
	}

	TestWorld.Tick();

	const AWPCharacterBase* Character = TestWorld.GetCharacter();
	const UCameraComponent* Camera = Character->FindComponentByClass<UCameraComponent>();
	if (!TestNotNull(TEXT("Camera"), Camera))
	{
		return false;
	}

	const FVector Location = Camera->GetComponentLocation();
	const double InitialYaw = Camera->GetComponentRotation().Yaw;
	const double Distance = FMath::PointDistToLine(Character->GetActorLocation(), Camera->GetForwardVector(), Location);
	TestTrue(TEXT("The camera is above the character"), Location.Z > Character->GetActorLocation().Z);
	TestTrue(TEXT("The camera looks down"), Camera->GetForwardVector().Z < -0.5);
	TestTrue(TEXT("The character is in the center of the view"), Distance < Character->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());

	// A PlayerStart that looks elsewhere turns the control rotation, not the camera.
	TestWorld.GetController()->SetControlRotation(FRotator(0.0, 90.0, 0.0));
	TestEqual(TEXT("Degrees between the movement and the camera, with the control turned"), GetForwardError(TestWorld), 0.0, 1.0);
	TestEqual(TEXT("Yaw of the camera, with the control turned"), Camera->GetComponentRotation().Yaw, InitialYaw, 1.0);

	// The angle of the camera is the one of its arm.
	USpringArmComponent* SpringArm = Character->FindComponentByClass<USpringArmComponent>();
	if (!TestNotNull(TEXT("Spring arm"), SpringArm))
	{
		return false;
	}

	SpringArm->SetRelativeRotation(FRotator(-50.0, -30.0, 0.0));
	TestWorld.Tick(1.0f / 60.0f, 2);
	TestEqual(TEXT("Degrees between the movement and the camera, with the arm turned"), GetForwardError(TestWorld), 0.0, 1.0);
	TestEqual(TEXT("Yaw of the camera, with the arm turned"), Camera->GetComponentRotation().Yaw, -30.0, 1.0);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPCharacterLookSettingsTest, "WP.Character.LookSettings", WPTestFlags)
bool FWPCharacterLookSettingsTest::RunTest(const FString& Parameters)
{
	// Pitch after holding the stick: long enough to reach the limits, or only half a second.
	const auto GetPitch = [](FWPTestWorld& TestWorld, float Stick, int32 Frames)
	{
		TestWorld.GetController()->SetControlRotation(FRotator::ZeroRotator);
		for (int32 Frame = 0; Frame < Frames; ++Frame)
		{
			TestWorld.SendKey(EKeys::Gamepad_RightY, IE_Axis, Stick);
			TestWorld.Tick();
		}
		TestWorld.SendKey(EKeys::Gamepad_RightY, IE_Axis, 0.0f);
		return FRotator::NormalizeAxis(TestWorld.GetController()->GetControlRotation().Pitch);
	};

	const TTuple<const TCHAR*, double, double> Limits[] = { { TEXT("FirstPerson"), -80.0, 80.0 }, { TEXT("ThirdPerson"), -60.0, 20.0 }, { TEXT("Shoulder"), -60.0, 30.0 } };
	for (const auto& [Variant, MinPitch, MaxPitch] : Limits)
	{
		FWPTestWorld TestWorld;
		if (!TestTrue(FString::Printf(TEXT("%s: possessed"), Variant), TestWorld.PossessCharacter(Variant)))
		{
			continue;
		}

		const double FirstPitch = GetPitch(TestWorld, 1.0f, 120);
		const double SecondPitch = GetPitch(TestWorld, -1.0f, 120);
		TestEqual(FString::Printf(TEXT("%s: lowest pitch"), Variant), FMath::Min(FirstPitch, SecondPitch), MinPitch, 0.1);
		TestEqual(FString::Printf(TEXT("%s: highest pitch"), Variant), FMath::Max(FirstPitch, SecondPitch), MaxPitch, 0.1);

		AWPCharacterBase* Character = TestWorld.GetCharacter();
		const double Pitch = GetPitch(TestWorld, 1.0f, 6);
		TestTrue(FString::Printf(TEXT("%s: the stick moves the view"), Variant), FMath::Abs(Pitch) > 1.0);
		Character->bInvertLookY = true;
		TestEqual(FString::Printf(TEXT("%s: inverted pitch"), Variant), GetPitch(TestWorld, 1.0f, 6), -Pitch, 0.1);
		Character->LookSensitivity = 0.5f;
		TestEqual(FString::Printf(TEXT("%s: inverted pitch with half the sensitivity"), Variant), GetPitch(TestWorld, 1.0f, 6), -Pitch * 0.5, 0.1);

		// The limits belong to the character, not to the player.
		const APlayerCameraManager* CameraManager = TestWorld.GetController()->PlayerCameraManager;
		TestWorld.GetController()->UnPossess();
		TestEqual(FString::Printf(TEXT("%s: lowest pitch without the character"), Variant), CameraManager->ViewPitchMin, GetDefault<APlayerCameraManager>()->ViewPitchMin);
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPCharacterShoulderSwapTest, "WP.Character.ShoulderSwap", WPTestFlags)
bool FWPCharacterShoulderSwapTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	if (!TestTrue(TEXT("The character is possessed"), TestWorld.PossessCharacter(TEXT("Shoulder"))))
	{
		return false;
	}

	const USpringArmComponent* SpringArm = TestWorld.GetCharacter()->FindComponentByClass<USpringArmComponent>();
	const UWPShoulderSwapComponent* Shoulder = TestWorld.GetCharacter()->FindComponentByClass<UWPShoulderSwapComponent>();
	if (!TestNotNull(TEXT("Spring arm"), SpringArm) || !TestNotNull(TEXT("Shoulder component"), Shoulder))
	{
		return false;
	}

	const auto PressSwap = [&TestWorld]()
	{
		TestWorld.SendKey(EKeys::Q, IE_Pressed);
		TestWorld.Tick(1.0f / 60.0f, 3);
		TestWorld.SendKey(EKeys::Q, IE_Released, 0.0f);
	};

	const double Offset = SpringArm->SocketOffset.Y;
	TestTrue(TEXT("Starts on the right"), Shoulder->IsRightShoulder() && Offset > 0.0);

	PressSwap();
	TestFalse(TEXT("Goes to the left"), Shoulder->IsRightShoulder());
	TestTrue(TEXT("Moves smoothly"), SpringArm->SocketOffset.Y < Offset && SpringArm->SocketOffset.Y > -Offset);
	TestWorld.Tick(1.0f / 60.0f, 120);
	TestEqual(TEXT("Offset on the left"), SpringArm->SocketOffset.Y, -Offset);

	// Each possession clears the bindings.
	TestWorld.GetController()->UnPossess();
	TestWorld.GetController()->Possess(TestWorld.GetCharacter());
	FModifyContextOptions Options;
	Options.bForceImmediately = true;
	ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(TestWorld.GetController()->GetLocalPlayer())->RequestRebuildControlMappings(Options);
	TestWorld.Tick(1.0f / 60.0f, 10);
	PressSwap();
	TestWorld.Tick(1.0f / 60.0f, 120);
	TestEqual(TEXT("Offset back on the right"), SpringArm->SocketOffset.Y, Offset);

	// A restart keeps the input component, which must not end with two bindings.
	TestWorld.GetCharacter()->DispatchRestart(true);
	PressSwap();
	TestFalse(TEXT("One press swaps once after a restart"), Shoulder->IsRightShoulder());

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPCharacterRecenterTest, "WP.Character.Recenter", WPTestFlags)
bool FWPCharacterRecenterTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	if (!TestTrue(TEXT("The character is possessed"), TestWorld.PossessCharacter(TEXT("ThirdPerson"))))
	{
		return false;
	}

	UWPCameraRecenterComponent* Recenter = TestWorld.GetCharacter()->FindComponentByClass<UWPCameraRecenterComponent>();
	if (!TestNotNull(TEXT("Recenter component"), Recenter))
	{
		return false;
	}

	const auto GetYaw = [&TestWorld]() { return FRotator::NormalizeAxis(TestWorld.GetController()->GetControlRotation().Yaw); };

	TestWorld.GetController()->SetControlRotation(FRotator(0.0, 120.0, 0.0));
	TestWorld.Tick(1.0f / 60.0f, 300);
	TestEqual(TEXT("Yaw after five seconds, off by default"), GetYaw(), 120.0, 0.1);

	Recenter->bRecenter = true;
	TestWorld.Tick(1.0f / 60.0f, 150);
	TestEqual(TEXT("Yaw before the delay"), GetYaw(), 120.0, 0.1);
	TestWorld.SendKey(EKeys::MouseX, IE_Axis, 10.0f);
	TestWorld.Tick(1.0f / 60.0f, 60);
	TestTrue(TEXT("Looking around restarts the wait"), GetYaw() > 120.0);
	TestWorld.Tick(1.0f / 60.0f, 300);
	TestEqual(TEXT("Yaw behind the character"), GetYaw(), 0.0, 1.0);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPCharacterTopDownArmTest, "WP.Character.TopDownArm", WPTestFlags)
bool FWPCharacterTopDownArmTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	if (!TestTrue(TEXT("The character is possessed"), TestWorld.PossessCharacter(TEXT("TopDown"))))
	{
		return false;
	}

	const USpringArmComponent* SpringArm = TestWorld.GetCharacter()->FindComponentByClass<USpringArmComponent>();
	UWPTopDownArmComponent* Arm = TestWorld.GetCharacter()->FindComponentByClass<UWPTopDownArmComponent>();
	if (!TestNotNull(TEXT("Spring arm"), SpringArm) || !TestNotNull(TEXT("Top-down component"), Arm))
	{
		return false;
	}

	TestTrue(TEXT("The arm follows smoothly"), SpringArm->bEnableCameraLag);

	const float Length = SpringArm->TargetArmLength;
	Arm->SetArmLength(Length * 0.5f);
	Arm->SetHorizontalAngle(200.0f);
	Arm->SetVerticalAngle(120.0f);
	TestWorld.Tick(1.0f / 60.0f, 3);
	TestTrue(TEXT("The length changes smoothly"), SpringArm->TargetArmLength < Length && SpringArm->TargetArmLength > Length * 0.5f);

	TestWorld.Tick(1.0f / 60.0f, 180);
	TestEqual(TEXT("Final length"), SpringArm->TargetArmLength, Length * 0.5f);
	TestEqual(TEXT("Final horizontal angle"), FRotator::NormalizeAxis(SpringArm->GetRelativeRotation().Yaw), -160.0, 0.1);
	TestEqual(TEXT("The vertical angle stays below 90 degrees"), SpringArm->GetRelativeRotation().Pitch, -89.0, 0.1);
	TestEqual(TEXT("Degrees between the movement and the camera"), GetForwardError(TestWorld), 0.0, 1.0);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPCharacterBreathingTest, "WP.Character.Breathing", WPTestFlags)
bool FWPCharacterBreathingTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	if (!TestTrue(TEXT("The character is possessed"), TestWorld.PossessCharacter(TEXT("FirstPerson"))))
	{
		return false;
	}

	UWPBreathingComponent* Breathing = TestWorld.GetCharacter()->FindComponentByClass<UWPBreathingComponent>();
	if (!TestNotNull(TEXT("Breathing component"), Breathing))
	{
		return false;
	}

	// Vertical distance that the view covers in five seconds, apart from the movement of the character.
	const auto GetRange = [&TestWorld]()
	{
		const UCameraComponent* Camera = TestWorld.GetCharacter()->FindComponentByClass<UCameraComponent>();
		FDoubleInterval Range;
		for (int32 Frame = 0; Frame < 300; ++Frame)
		{
			TestWorld.Tick();
			Range.Include(TestWorld.GetController()->PlayerCameraManager->GetCameraLocation().Z - Camera->GetComponentLocation().Z);
		}
		return Range.Size();
	};

	// There is no floor in this world, and in the air the character does not breathe.
	TestWorld.Tick(1.0f / 60.0f, 60);
	TestEqual(TEXT("Range in the air"), GetRange(), 0.0, 0.05);

	AActor* Floor = TestWorld.Spawn(AActor::StaticClass(), FTransform(TestWorld.GetCharacter()->GetActorLocation() - FVector(0.0, 0.0, 1000.0)));
	UBoxComponent* Box = NewObject<UBoxComponent>(Floor);
	Box->SetBoxExtent(FVector(1000.0, 1000.0, 500.0));
	Box->SetCollisionProfileName(TEXT("BlockAll"));
	Box->SetupAttachment(Floor->GetRootComponent());
	Box->RegisterComponent();
	TestWorld.GetCharacter()->GetCharacterMovement()->StopMovementImmediately();
	TestWorld.Tick(1.0f / 60.0f, 180);
	TestTrue(TEXT("The character is on the ground"), TestWorld.GetCharacter()->IsGrounded());
	TestTrue(TEXT("Breathes at rest"), GetRange() > 0.5);

	Breathing->BreathingScale = 0.0f;
	TestWorld.Tick(1.0f / 60.0f, 120);
	TestEqual(TEXT("Range without strength"), GetRange(), 0.0, 0.05);

	return true;
}

#endif
