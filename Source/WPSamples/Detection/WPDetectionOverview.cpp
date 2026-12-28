// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Detection/WPDetectionOverview.h"
#include "Camera/CameraActor.h"
#include "Components/StaticMeshComponent.h"
#include "Detection/WPCameraDetectionStrategy.h"
#include "Detection/WPCursorDetectionStrategy.h"
#include "Detection/WPObjectDetectorComponent.h"
#include "Detection/WPOrientationDetectionStrategy.h"
#include "Detection/WPPositionDetectionStrategy.h"
#include "Engine/World.h"
#include "EngineUtils.h"

AWPDetectableObject::AWPDetectableObject()
{
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
}

void AWPDetectableObject::OnDetected_Implementation()
{
	for (int32 Index = 0; Index < Mesh->GetNumMaterials(); ++Index)
	{
		Mesh->SetMaterial(Index, DetectedMaterial);
	}
}

void AWPDetectableObject::OnLostDetection_Implementation()
{
	Mesh->EmptyOverrideMaterials();
}

AWPDetectorTurret::AWPDetectorTurret()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
	Detector = CreateDefaultSubobject<UWPObjectDetectorComponent>(TEXT("Detector"));
}

AWPDetectionOverview::AWPDetectionOverview()
{
	CameraStrategy = CreateDefaultSubobject<UWPCameraDetectionStrategy>(TEXT("CameraStrategy"));
	CursorStrategy = CreateDefaultSubobject<UWPCursorDetectionStrategy>(TEXT("CursorStrategy"));
	OrientationStrategy = CreateDefaultSubobject<UWPOrientationDetectionStrategy>(TEXT("OrientationStrategy"));
	PositionStrategy = CreateDefaultSubobject<UWPPositionDetectionStrategy>(TEXT("PositionStrategy"));
}

void AWPDetectionOverview::BeginPlay()
{
	Detector = Turret->GetDetector();
	Detector->OnActorDetected.AddDynamic(this, &AWPDetectionOverview::HandleActorDetected);
	Detector->OnActorLost.AddDynamic(this, &AWPDetectionOverview::HandleActorLost);
	CameraRotation = ViewCamera->GetActorRotation();

	Crosshair = CreateWidget(GetWorld()->GetFirstPlayerController(), CrosshairClass);
	Crosshair->AddToViewport();

	Super::BeginPlay();
	UseStrategy(CameraStrategy);
}

void AWPDetectionOverview::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// The input turns the camera with its strategy, and the turret with the other ones.
	const float Turn = Turret->GetTurnInput() * DeltaSeconds;
	if (Detector->Strategy == CameraStrategy)
	{
		ViewCamera->AddActorWorldRotation(FRotator(0.0, Turn * CameraTurnSpeed, 0.0));
	}
	else
	{
		Turret->AddActorWorldRotation(FRotator(0.0, Turn * TurretTurnSpeed, 0.0));
	}
}

void AWPDetectionOverview::BuildControls(UWPSampleOverviewWidget& Controls)
{
	const auto AddStrategy = [this, &Controls](const FText& Label, UWPDetectionStrategy* Strategy)
	{
		StrategyButtons.Add(Strategy, Controls.AddButton(Label, FSimpleDelegate::CreateUObject(this, &AWPDetectionOverview::UseStrategy, Strategy)));
	};

	Controls.AddGroup(INVTEXT("Strategy"));
	AddStrategy(INVTEXT("Camera"), CameraStrategy);
	AddStrategy(INVTEXT("Cursor"), CursorStrategy);
	Controls.AddRow();
	AddStrategy(INVTEXT("Orientation"), OrientationStrategy);
	AddStrategy(INVTEXT("Position"), PositionStrategy);
	Controls.AddRow();
	SingleHitButton = Controls.AddButton(INVTEXT("bSingleHit on / off"), FSimpleDelegate::CreateUObject(this, &AWPDetectionOverview::ToggleSingleHit));

	Controls.AddGroup(INVTEXT("Detectable objects"));
	Controls.AddButton(INVTEXT("CanBeDetected of half of them"), FSimpleDelegate::CreateUObject(this, &AWPDetectionOverview::ToggleHalfOfTheObjects));

	Controls.AddGroup(INVTEXT("Detector"));
	Controls.AddButton(INVTEXT("bUpdateOnTick on / off"), FSimpleDelegate::CreateUObject(this, &AWPDetectionOverview::ToggleUpdateOnTick));
	Controls.AddRow();
	UpdateButton = Controls.AddButton(INVTEXT("UpdateDetection"), FSimpleDelegate::CreateUObject(this, &AWPDetectionOverview::UpdateDetection));
	Controls.AddButton(INVTEXT("ClearDetection"), FSimpleDelegate::CreateUObject(this, &AWPDetectionOverview::ClearDetection));
}

FString AWPDetectionOverview::GetState() const
{
	return FString::Printf(TEXT("Strategy: %s\nSingle hit: %s\nUpdate on tick: %s\nDetected actors: %d"), *Detector->Strategy->GetName(),
		*LexToString(CameraStrategy->bSingleHit), *LexToString(Detector->bUpdateOnTick), Detector->GetDetectedActors().Num());
}

void AWPDetectionOverview::UseStrategy(UWPDetectionStrategy* Strategy)
{
	Detector->ClearDetection();
	Detector->Strategy = Strategy;
	Detector->bUpdateOnTick = true;

	ViewCamera->SetActorRotation(CameraRotation);
	Crosshair->SetVisibility(Strategy == CameraStrategy ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	TurretZone->SetActorHiddenInGame(Strategy != OrientationStrategy && Strategy != PositionStrategy);
	RefreshButtons();
}

void AWPDetectionOverview::ToggleSingleHit()
{
	CameraStrategy->bSingleHit = !CameraStrategy->bSingleHit;
}

void AWPDetectionOverview::ToggleHalfOfTheObjects()
{
	bool bChange = true;
	bool bCanBeDetected = true;
	for (TActorIterator<AWPDetectableObject> It(GetWorld()); It; ++It, bChange = !bChange)
	{
		if (bChange)
		{
			It->bCanBeDetected = !It->bCanBeDetected;
			bCanBeDetected = It->bCanBeDetected;
		}
	}
	AddMessage(TEXT("CanBeDetected of half of them"), bCanBeDetected);
}

void AWPDetectionOverview::ToggleUpdateOnTick()
{
	Detector->bUpdateOnTick = !Detector->bUpdateOnTick;
	RefreshButtons();
}

void AWPDetectionOverview::UpdateDetection()
{
	AddMessage(TEXT("UpdateDetection()"));
	Detector->UpdateDetection();
}

void AWPDetectionOverview::ClearDetection()
{
	// With the automatic update, the same actors would be detected again in the next frame.
	Detector->bUpdateOnTick = false;
	AddMessage(TEXT("ClearDetection()"));
	Detector->ClearDetection();
	RefreshButtons();
}

void AWPDetectionOverview::RefreshButtons()
{
	for (const auto& [Strategy, Button] : StrategyButtons)
	{
		Button->SetActive(Strategy == Detector->Strategy);
	}
	SingleHitButton->SetAvailable(Detector->Strategy == CameraStrategy);
	UpdateButton->SetAvailable(!Detector->bUpdateOnTick);
}

void AWPDetectionOverview::HandleActorDetected(AActor* Actor)
{
	AddMessage(FString::Printf(TEXT("OnActorDetected(%s)"), *Actor->GetActorNameOrLabel()));
}

void AWPDetectionOverview::HandleActorLost(AActor* Actor)
{
	AddMessage(FString::Printf(TEXT("OnActorLost(%s)"), *Actor->GetActorNameOrLabel()));
}
