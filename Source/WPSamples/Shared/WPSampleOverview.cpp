// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Shared/WPSampleOverview.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

void AWPSampleOverview::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* Player = GetWorld()->GetFirstPlayerController();
	if (Player && WidgetClass)
	{
		Widget = CreateWidget<UWPSampleOverviewWidget>(Player, WidgetClass);
		Widget->Setup(Title, Description, StateTitle.IsEmpty() ? INVTEXT("STATE") : StateTitle, StateHeight, bShowMessages);
		BuildControls(*Widget);
		Widget->AddToViewport();
	}
}

void AWPSampleOverview::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (Widget)
	{
		Widget->SetState(GetState());
	}
}

void AWPSampleOverview::AddMessage(const FString& Message)
{
	if (Widget)
	{
		Widget->AddMessage(Message);
	}
}

void AWPSampleOverview::AddMessage(const FString& Call, bool bResult)
{
	AddMessage(FString::Printf(TEXT("%s  →  %s"), *Call, *LexToString(bResult)));
}
