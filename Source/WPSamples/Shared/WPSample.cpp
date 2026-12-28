// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Shared/WPSample.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

AWPSample::AWPSample()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
}

void AWPSample::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* Player = GetWorld()->GetFirstPlayerController())
	{
		// The project captures the mouse all the time, which would leave the buttons out of reach.
		FInputModeGameAndUI InputMode;
		InputMode.SetHideCursorDuringCapture(false);
		Player->SetInputMode(InputMode);
		Player->SetShowMouseCursor(true);
	}
}
