// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Shared/WPSampleDemo.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

void AWPSampleDemo::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* Player = GetWorld()->GetFirstPlayerController();
	if (Player && WidgetClass)
	{
		Widget = CreateWidget<UWPSampleDemoWidget>(Player, WidgetClass);
		Widget->Setup(Title, Description);
		BuildControls(*Widget);
		Widget->AddToViewport();
	}
}

void AWPSampleDemo::SetBanner(const FString& Text)
{
	if (Widget)
	{
		Widget->SetBanner(FText::FromString(Text));
	}
}
