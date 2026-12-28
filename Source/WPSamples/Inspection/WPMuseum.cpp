// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Inspection/WPMuseum.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Inspection/WPObjectInspectorPawn.h"

AWPExhibitItem::AWPExhibitItem()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
}

void AWPMuseumDemo::BeginPlay()
{
	Super::BeginPlay();

	Inspector->OnInspectionFinished.AddDynamic(this, &AWPMuseumDemo::HandleInspectionFinished);
	for (TActorIterator<AWPExhibitItem> It(GetWorld()); It; ++It)
	{
		It->OnClicked.AddDynamic(this, &AWPMuseumDemo::HandleItemClicked);
	}
}

void AWPMuseumDemo::BuildControls(UWPSampleDemoWidget& Controls)
{
	Controls.AddButton(INVTEXT("Put back"), FSimpleDelegate::CreateUObject(this, &AWPMuseumDemo::PutBack), EWPSampleButtonStyle::Primary);
	Controls.SetBarVisible(false);
}

void AWPMuseumDemo::HandleItemClicked(AActor* TouchedActor, FKey ButtonPressed)
{
	if (Inspector->GetState() != EWPInspectorState::None)
	{
		return;
	}

	const AWPExhibitItem* Item = CastChecked<AWPExhibitItem>(TouchedActor);
	Widget->SetBarTitle(Item->Title);
	Widget->SetBarVisible(true);

	// The inspector is a pawn, so it receives the input of the player when it is possessed.
	APlayerController* Player = GetWorld()->GetFirstPlayerController();
	PreviousViewTarget = Player->GetViewTarget();
	Player->Possess(Inspector);
	Inspector->StartInspection(TouchedActor, InspectionPoint->GetActorLocation(), InspectionPoint->GetActorRotation(), FVector(Item->InspectionScale));
}

void AWPMuseumDemo::PutBack()
{
	Widget->SetBarVisible(false);
	Inspector->EndInspection();
}

void AWPMuseumDemo::HandleInspectionFinished()
{
	APlayerController* Player = GetWorld()->GetFirstPlayerController();
	Player->UnPossess();
	Player->SetViewTarget(PreviousViewTarget);
}
