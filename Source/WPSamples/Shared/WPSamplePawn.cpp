// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Shared/WPSamplePawn.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"

AWPSamplePawn::AWPSamplePawn()
{
	PrimaryActorTick.bCanEverTick = true;
	AutoPossessPlayer = EAutoReceiveInput::Player0;
}

void AWPSamplePawn::PawnClientRestart()
{
	Super::PawnClientRestart();

	const APlayerController* Player = GetController<APlayerController>();
	if (UEnhancedInputLocalPlayerSubsystem* Input = Player ? ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(Player->GetLocalPlayer()) : nullptr)
	{
		Input->AddMappingContext(MappingContext, 0);
	}
}

void AWPSamplePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	CastChecked<UEnhancedInputComponent>(PlayerInputComponent)->BindActionValue(MoveAction);
}

FVector2D AWPSamplePawn::GetMoveInput() const
{
	const UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(InputComponent);
	return Input ? Input->GetBoundActionValue(MoveAction).Get<FVector2D>() : FVector2D::ZeroVector;
}
