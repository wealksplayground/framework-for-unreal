// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Inspection/WPInspectionOverview.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Inspection/WPObjectInspectorPawn.h"

void AWPInspectionOverview::BeginPlay()
{
	Inspector->OnInspectionStarted.AddDynamic(this, &AWPInspectionOverview::HandleInspectionStarted);
	Inspector->OnInspectionFinished.AddDynamic(this, &AWPInspectionOverview::HandleInspectionFinished);

	Super::BeginPlay();
	RefreshButtons();
}

void AWPInspectionOverview::BuildControls(UWPSampleOverviewWidget& Controls)
{
	Controls.AddGroup(INVTEXT("Inspection"));
	StartButton = Controls.AddButton(INVTEXT("StartInspection"), FSimpleDelegate::CreateUObject(this, &AWPInspectionOverview::StartInspection));
	EndButton = Controls.AddButton(INVTEXT("EndInspection"), FSimpleDelegate::CreateUObject(this, &AWPInspectionOverview::EndInspection));

	Controls.AddGroup(INVTEXT("Navigation on / off"));
	const auto AddNavigation = [this, &Controls](const FText& Label, EWPInspectNavigation Navigation)
	{
		NavigationButtons.Add(Navigation, Controls.AddButton(Label, FSimpleDelegate::CreateUObject(this, &AWPInspectionOverview::ToggleNavigation, Navigation)));
	};
	AddNavigation(INVTEXT("Rotate"), EWPInspectNavigation::Rotate);
	AddNavigation(INVTEXT("Zoom"), EWPInspectNavigation::Zoom);
	AddNavigation(INVTEXT("Pan"), EWPInspectNavigation::Pan);

	Controls.AddGroup(INVTEXT("Rotation on / off"));
	LimitsButton = Controls.AddButton(INVTEXT("Limits"), FSimpleDelegate::CreateUObject(this, &AWPInspectionOverview::ToggleLimits));
	Controls.AddRow();
	InvertPitchButton = Controls.AddButton(INVTEXT("Invert pitch"), FSimpleDelegate::CreateUObject(this, &AWPInspectionOverview::ToggleInvertPitch));
	InvertYawButton = Controls.AddButton(INVTEXT("Invert yaw"), FSimpleDelegate::CreateUObject(this, &AWPInspectionOverview::ToggleInvertYaw));

	Controls.AddGroup(INVTEXT("Smoothing"));
	const auto AddSmoothing = [this, &Controls](const FText& Label, float Smoothing)
	{
		SmoothingButtons.Add(Smoothing, Controls.AddButton(Label, FSimpleDelegate::CreateUObject(this, &AWPInspectionOverview::SetSmoothing, Smoothing)));
	};
	AddSmoothing(INVTEXT("Slow"), 3.0f);
	AddSmoothing(INVTEXT("Normal"), 10.0f);
	AddSmoothing(INVTEXT("Fast"), 40.0f);
}

FString AWPInspectionOverview::GetState() const
{
	const FWPInspectorConfiguration& Configuration = Inspector->Configuration;
	return FString::Printf(TEXT("State: %s\nPitch: %s\nYaw: %s\nSmoothing: %.0f"), *StaticEnum<EWPInspectorState>()->GetNameStringByValue(static_cast<int64>(Inspector->GetState())),
		Configuration.bClampPitch ? *FString::Printf(TEXT("%.0f to %.0f"), Configuration.PitchRange.X, Configuration.PitchRange.Y) : TEXT("free"),
		Configuration.bClampYaw ? *FString::Printf(TEXT("%.0f to %.0f"), Configuration.YawRange.X, Configuration.YawRange.Y) : TEXT("free"),
		Configuration.RotationSmooth);
}

void AWPInspectionOverview::StartInspection()
{
	// The inspector is a pawn, so it receives the input of the player when it is possessed.
	APlayerController* Player = GetWorld()->GetFirstPlayerController();
	PreviousViewTarget = Player->GetViewTarget();
	Player->Possess(Inspector);
	Inspector->StartInspection(InspectedActor, InspectionPoint->GetActorLocation(), InspectionPoint->GetActorRotation(), InspectionPoint->GetActorScale3D());
	RefreshButtons();
}

void AWPInspectionOverview::EndInspection()
{
	Inspector->EndInspection();
	RefreshButtons();
}

void AWPInspectionOverview::ToggleNavigation(EWPInspectNavigation Navigation)
{
	Inspector->Configuration.Navigation ^= static_cast<int32>(Navigation);
	RefreshButtons();
}

void AWPInspectionOverview::ToggleLimits()
{
	FWPInspectorConfiguration& Configuration = Inspector->Configuration;
	Configuration.bClampPitch = !Configuration.bClampPitch;
	Configuration.bClampYaw = Configuration.bClampPitch;
	RefreshButtons();
}

void AWPInspectionOverview::ToggleInvertPitch()
{
	Inspector->Configuration.bInvertPitch = !Inspector->Configuration.bInvertPitch;
	RefreshButtons();
}

void AWPInspectionOverview::ToggleInvertYaw()
{
	Inspector->Configuration.bInvertYaw = !Inspector->Configuration.bInvertYaw;
	RefreshButtons();
}

void AWPInspectionOverview::SetSmoothing(float Smoothing)
{
	Inspector->Configuration.RotationSmooth = Smoothing;
	Inspector->Configuration.ZoomSmooth = Smoothing;
	Inspector->Configuration.PanSmooth = Smoothing;
	RefreshButtons();
}

bool AWPInspectionOverview::IsNavigationEnabled(EWPInspectNavigation Navigation) const
{
	return EnumHasAnyFlags(static_cast<EWPInspectNavigation>(Inspector->Configuration.Navigation), Navigation);
}

void AWPInspectionOverview::RefreshButtons()
{
	const EWPInspectorState State = Inspector->GetState();
	StartButton->SetAvailable(State == EWPInspectorState::None);
	EndButton->SetAvailable(State == EWPInspectorState::Starting || State == EWPInspectorState::Inspecting);

	for (const auto& [Navigation, Button] : NavigationButtons)
	{
		Button->SetHighlighted(IsNavigationEnabled(Navigation));
	}
	LimitsButton->SetHighlighted(Inspector->Configuration.bClampPitch);
	InvertPitchButton->SetHighlighted(Inspector->Configuration.bInvertPitch);
	InvertYawButton->SetHighlighted(Inspector->Configuration.bInvertYaw);
	for (const auto& [Smoothing, Button] : SmoothingButtons)
	{
		Button->SetActive(Smoothing == Inspector->Configuration.RotationSmooth);
	}
}

void AWPInspectionOverview::HandleInspectionStarted()
{
	AddMessage(TEXT("OnInspectionStarted"));
}

void AWPInspectionOverview::HandleInspectionFinished()
{
	AddMessage(TEXT("OnInspectionFinished"));

	APlayerController* Player = GetWorld()->GetFirstPlayerController();
	Player->UnPossess();
	Player->SetViewTarget(PreviousViewTarget);
	RefreshButtons();
}
