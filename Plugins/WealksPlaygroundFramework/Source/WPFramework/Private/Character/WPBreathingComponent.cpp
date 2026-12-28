// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Character/WPBreathingComponent.h"

#include "Camera/CameraShakeBase.h"
#include "Camera/PlayerCameraManager.h"
#include "Character/WPCharacterBase.h"
#include "GameFramework/PlayerController.h"

namespace
{
	// Speed of the change of strength when the character starts or stops moving.
	constexpr float ScaleInterpSpeed = 5.0f;
}

UWPBreathingComponent::UWPBreathingComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UWPBreathingComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	StopBreathing();

	Super::EndPlay(EndPlayReason);
}

void UWPBreathingComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// The shake belongs to the camera of the player, so it stops when the player leaves the character.
	const AWPCharacterBase* Character = GetOwner<AWPCharacterBase>();
	const APlayerController* Controller = Character != nullptr ? Character->GetController<APlayerController>() : nullptr;
	if (Controller == nullptr || !Controller->IsLocalController() || Controller->PlayerCameraManager == nullptr || BreathingShake == nullptr)
	{
		StopBreathing();
		return;
	}

	if (!Shake.IsValid())
	{
		CameraManager = Controller->PlayerCameraManager;
		Shake = CameraManager->StartCameraShake(BreathingShake, 0.0f);
	}

	if (Shake.IsValid())
	{
		const float TargetScale = Character->IsGrounded() ? BreathingScale * (1.0f - Character->GetNormalizedSpeed()) : 0.0f;
		Shake->ShakeScale = FMath::FInterpTo(Shake->ShakeScale, TargetScale, DeltaTime, ScaleInterpSpeed);
	}
}

void UWPBreathingComponent::StopBreathing()
{
	if (CameraManager.IsValid() && Shake.IsValid())
	{
		CameraManager->StopCameraShake(Shake.Get());
	}
	CameraManager.Reset();
	Shake.Reset();
}
