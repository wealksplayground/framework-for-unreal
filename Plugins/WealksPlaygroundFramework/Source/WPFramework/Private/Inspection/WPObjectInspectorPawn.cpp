// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Inspection/WPObjectInspectorPawn.h"

#include "Camera/CameraComponent.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Actor.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "WPFramework.h"

AWPObjectInspectorPawn::AWPObjectInspectorPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	InspectionCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("InspectionCamera"));
	SetRootComponent(InspectionCamera);
}

void AWPObjectInspectorPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// The inspected actor was destroyed mid-inspection: close cleanly so the consumer can unpossess the pawn.
	// IsValid also catches actors destroyed but not yet garbage collected.
	if (State != EWPInspectorState::None && !IsValid(InspectedObject))
	{
		AbortInspection();
		return;
	}

	switch (State)
	{
		case EWPInspectorState::Starting:
			UpdateStarting(DeltaTime);
			break;
		case EWPInspectorState::Inspecting:
			UpdateInspecting(DeltaTime);
			break;
		case EWPInspectorState::Finishing:
			UpdateFinishing(DeltaTime);
			break;
		default:
			break;
	}
}

void AWPObjectInspectorPawn::StartInspection(AActor* Object, FVector AnchorLocation, FRotator AnchorRotation, FVector AnchorScale)
{
	if (IsValid(Object) && State == EWPInspectorState::None)
	{
		OnInspectionStarted.Broadcast();
		State = EWPInspectorState::Starting;
		Transition = 0.0f;

		InspectedObject = Object;
		InspectLocation = AnchorLocation;
		InspectRotation = AnchorRotation.Quaternion();
		InspectScale = AnchorScale;

		// Capture the original pose so the object can be restored when the inspection ends.
		OriginalLocation = Object->GetActorLocation();
		OriginalRotation = Object->GetActorQuat();
		OriginalScale = Object->GetActorScale3D();

		TargetLocation = InspectLocation;
		TargetRotation = InspectRotation;
		TargetScale = InspectScale;

		Rotation = FVector2D::ZeroVector;
		Pan = FVector2D::ZeroVector;
		Zoom = 0.0f;
	}
}

void AWPObjectInspectorPawn::EndInspection()
{
	if (State == EWPInspectorState::Starting || State == EWPInspectorState::Inspecting)
	{
		// Ease back from the object's current (possibly manipulated) pose toward the original one.
		if (IsValid(InspectedObject))
		{
			InspectLocation = InspectedObject->GetActorLocation();
			InspectRotation = InspectedObject->GetActorQuat();
			InspectScale = InspectedObject->GetActorScale3D();
		}

		Transition = Configuration.TransitionDuration;
		State = EWPInspectorState::Finishing;

		Rotation = FVector2D::ZeroVector;
		Pan = FVector2D::ZeroVector;
		Zoom = 0.0f;
	}
}

void AWPObjectInspectorPawn::SetRotationInput(FVector2D Input)
{
	if (!Input.IsNearlyZero() && EnumHasAnyFlags(static_cast<EWPInspectNavigation>(Configuration.Navigation), EWPInspectNavigation::Rotate))
	{
		Rotation.X += Configuration.bInvertPitch ? -Input.Y : Input.Y;
		if (Configuration.bClampPitch)
		{
			Rotation.X = FMath::Clamp(Rotation.X, Configuration.PitchRange.X, Configuration.PitchRange.Y);
		}

		Rotation.Y += Configuration.bInvertYaw ? -Input.X : Input.X;
		if (Configuration.bClampYaw)
		{
			Rotation.Y = FMath::Clamp(Rotation.Y, Configuration.YawRange.X, Configuration.YawRange.Y);
		}

		UpdateTargetRotation();
	}
}

void AWPObjectInspectorPawn::SetZoomInput(float Input)
{
	if (!FMath::IsNearlyZero(Input) && EnumHasAnyFlags(static_cast<EWPInspectNavigation>(Configuration.Navigation), EWPInspectNavigation::Zoom))
	{
		Zoom = FMath::Clamp(Zoom + Input, Configuration.ScaleRange.X, Configuration.ScaleRange.Y);
		UpdateTargetZoom();
	}
}

void AWPObjectInspectorPawn::SetPanInput(FVector2D Input)
{
	if (!Input.IsNearlyZero() && EnumHasAnyFlags(static_cast<EWPInspectNavigation>(Configuration.Navigation), EWPInspectNavigation::Pan))
	{
		Pan.X = FMath::Clamp(Pan.X + Input.X, Configuration.PanXRange.X, Configuration.PanXRange.Y);
		Pan.Y = FMath::Clamp(Pan.Y + Input.Y, Configuration.PanYRange.X, Configuration.PanYRange.Y);
		UpdateTargetPan();
	}
}

void AWPObjectInspectorPawn::PawnClientRestart()
{
	Super::PawnClientRestart();

	AddInspectMappingContext();
}

void AWPObjectInspectorPawn::NotifyControllerChanged()
{
	// PreviousController still holds the outgoing controller until Super updates it.
	if (PreviousController != GetController())
	{
		RemoveInspectMappingContext(PreviousController);
	}

	Super::NotifyControllerChanged();
}

void AWPObjectInspectorPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInput == nullptr)
	{
		UE_LOG(LogWP, Warning, TEXT("AWPObjectInspectorPawn: SetupPlayerInputComponent expected a UEnhancedInputComponent."));
		return;
	}

	if (RotateAction != nullptr)
	{
		EnhancedInput->BindAction(RotateAction, ETriggerEvent::Triggered, this, &AWPObjectInspectorPawn::OnRotate);
	}
	else
	{
		UE_LOG(LogWP, Warning, TEXT("AWPObjectInspectorPawn: RotateAction is not assigned."));
	}

	if (ZoomAction != nullptr)
	{
		EnhancedInput->BindAction(ZoomAction, ETriggerEvent::Triggered, this, &AWPObjectInspectorPawn::OnZoom);
	}
	else
	{
		UE_LOG(LogWP, Warning, TEXT("AWPObjectInspectorPawn: ZoomAction is not assigned."));
	}

	if (PanAction != nullptr)
	{
		EnhancedInput->BindAction(PanAction, ETriggerEvent::Triggered, this, &AWPObjectInspectorPawn::OnPan);
	}
	else
	{
		UE_LOG(LogWP, Warning, TEXT("AWPObjectInspectorPawn: PanAction is not assigned."));
	}
}

void AWPObjectInspectorPawn::AddInspectMappingContext()
{
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (PlayerController == nullptr || !PlayerController->IsLocalController())
	{
		return;
	}

	if (InspectMappingContext == nullptr)
	{
		UE_LOG(LogWP, Warning, TEXT("AWPObjectInspectorPawn: InspectMappingContext is not assigned."));
		return;
	}

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(InspectMappingContext, 0);
	}
}

void AWPObjectInspectorPawn::RemoveInspectMappingContext(AController* OldController)
{
	const APlayerController* PlayerController = Cast<APlayerController>(OldController);
	if (PlayerController == nullptr || !PlayerController->IsLocalController() || InspectMappingContext == nullptr)
	{
		return;
	}

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
	{
		Subsystem->RemoveMappingContext(InspectMappingContext);
	}
}

void AWPObjectInspectorPawn::OnRotate(const FInputActionValue& Value)
{
	SetRotationInput(Value.Get<FVector2D>());
}

void AWPObjectInspectorPawn::OnZoom(const FInputActionValue& Value)
{
	SetZoomInput(Value.Get<float>());
}

void AWPObjectInspectorPawn::OnPan(const FInputActionValue& Value)
{
	SetPanInput(Value.Get<FVector2D>());
}

void AWPObjectInspectorPawn::UpdateStarting(float DeltaTime)
{
	Transition += DeltaTime;

	const float Alpha = Configuration.TransitionDuration > 0.0f ? FMath::Clamp(Transition / Configuration.TransitionDuration, 0.0f, 1.0f) : 1.0f;
	ApplyPose(
		FMath::Lerp(OriginalLocation, InspectLocation, Alpha),
		FQuat::Slerp(OriginalRotation, InspectRotation, Alpha),
		FMath::Lerp(OriginalScale, InspectScale, Alpha));

	if (Transition >= Configuration.TransitionDuration)
	{
		Transition = Configuration.TransitionDuration;
		State = EWPInspectorState::Inspecting;
	}
}

void AWPObjectInspectorPawn::UpdateInspecting(float DeltaTime)
{
	// Frame-rate-independent exponential smoothing per channel: t = 1 - exp(-smooth * dt).
	const float RotationAlpha = 1.0f - FMath::Exp(-Configuration.RotationSmooth * DeltaTime);
	const float ZoomAlpha = 1.0f - FMath::Exp(-Configuration.ZoomSmooth * DeltaTime);
	const float PanAlpha = 1.0f - FMath::Exp(-Configuration.PanSmooth * DeltaTime);

	ApplyPose(
		FMath::Lerp(InspectedObject->GetActorLocation(), TargetLocation, PanAlpha),
		FQuat::Slerp(InspectedObject->GetActorQuat(), TargetRotation, RotationAlpha),
		FMath::Lerp(InspectedObject->GetActorScale3D(), TargetScale, ZoomAlpha));
}

void AWPObjectInspectorPawn::UpdateFinishing(float DeltaTime)
{
	Transition -= DeltaTime;

	const float Alpha = Configuration.TransitionDuration > 0.0f ? FMath::Clamp(Transition / Configuration.TransitionDuration, 0.0f, 1.0f) : 0.0f;
	ApplyPose(
		FMath::Lerp(OriginalLocation, InspectLocation, Alpha),
		FQuat::Slerp(OriginalRotation, InspectRotation, Alpha),
		FMath::Lerp(OriginalScale, InspectScale, Alpha));

	if (Transition <= 0.0f)
	{
		Transition = 0.0f;
		State = EWPInspectorState::None;
		InspectedObject = nullptr;
		OnInspectionFinished.Broadcast();
	}
}

void AWPObjectInspectorPawn::AbortInspection()
{
	Transition = 0.0f;
	Rotation = FVector2D::ZeroVector;
	Pan = FVector2D::ZeroVector;
	Zoom = 0.0f;
	State = EWPInspectorState::None;
	InspectedObject = nullptr;
	OnInspectionFinished.Broadcast();
}

void AWPObjectInspectorPawn::UpdateTargetRotation()
{
	// Pitch and yaw turn around the axes of the camera, so the object follows the input from any point of view.
	const FQuat Pitch(InspectionCamera->GetRightVector(), FMath::DegreesToRadians(Rotation.X));
	const FQuat Yaw(InspectionCamera->GetUpVector(), FMath::DegreesToRadians(Rotation.Y));
	TargetRotation = Pitch * Yaw * InspectRotation;
}

void AWPObjectInspectorPawn::UpdateTargetZoom()
{
	TargetScale = InspectScale + FVector(Zoom);
}

void AWPObjectInspectorPawn::UpdateTargetPan()
{
	// The object moves on the plane of the camera: Pan.X is horizontal and Pan.Y is vertical.
	TargetLocation = InspectLocation + InspectionCamera->GetRightVector() * Pan.X + InspectionCamera->GetUpVector() * Pan.Y;
}

void AWPObjectInspectorPawn::ApplyPose(const FVector& Location, const FQuat& NewRotation, const FVector& Scale) const
{
	if (IsValid(InspectedObject))
	{
		InspectedObject->SetActorLocationAndRotation(Location, NewRotation);
		InspectedObject->SetActorScale3D(Scale);
	}
}
