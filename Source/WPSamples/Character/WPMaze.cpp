// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Character/WPMaze.h"
#include "Character/WPCharacterBase.h"
#include "Character/WPCharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

void AWPMazeDemo::BeginPlay()
{
	Super::BeginPlay();
	GetWorld()->GetFirstPlayerController()->SetControlRotation(InitialRotation);
}

void AWPMazeDemo::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (const AWPCharacterBase* Player = Cast<AWPCharacterBase>(GetWorld()->GetFirstPlayerController()->GetPawn()))
	{
		const float Distance = FVector::Dist2D(Player->GetActorLocation(), Treasure->GetActorLocation());
		SetBanner(Distance < FindDistance ? FString(TEXT("TREASURE FOUND")) : FString::Printf(TEXT("TREASURE  %.0f M"), Distance / 100.0f));

		// There are no animations here, so the body only gets shorter.
		const UWPCharacterMovementComponent* Movement = Player->GetWPCharacterMovement();
		const float CrouchedScale = Movement->GetCrouchedHalfHeight() / Player->GetDefaultHalfHeight();
		Player->GetMesh()->SetRelativeScale3D(FVector(1.0f, 1.0f, FMath::Lerp(1.0f, CrouchedScale, Movement->GetCrouchProgress())));
	}
}
