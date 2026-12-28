// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Character/WPShoulderSwapComponent.h"

#include "EnhancedInputComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "WPFramework.h"

UWPShoulderSwapComponent::UWPShoulderSwapComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UWPShoulderSwapComponent::BeginPlay()
{
	Super::BeginPlay();

	bRightShoulder = bStartRightShoulder;
	SpringArm = GetOwner()->FindComponentByClass<USpringArmComponent>();
	if (!SpringArm.IsValid())
	{
		UE_LOG(LogWP, Warning, TEXT("UWPShoulderSwapComponent on %s needs a spring arm."), *GetNameSafe(GetOwner()));
		return;
	}

	SideOffset = FMath::Abs(SpringArm->SocketOffset.Y);
	SpringArm->SocketOffset.Y = bRightShoulder ? SideOffset : -SideOffset;

	if (APawn* Pawn = GetOwner<APawn>())
	{
		Pawn->ReceiveRestartedDelegate.AddDynamic(this, &UWPShoulderSwapComponent::HandleRestarted);
		BindInput();
	}
}

void UWPShoulderSwapComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!SpringArm.IsValid())
	{
		SetComponentTickEnabled(false);
		return;
	}

	const double Target = bRightShoulder ? SideOffset : -SideOffset;
	double Offset = SpringArm->SocketOffset.Y;
	FMath::CriticallyDampedSmoothing(Offset, OffsetVelocity, Target, 0.0, DeltaTime, SwapSmoothTime);
	if (FMath::IsNearlyEqual(Offset, Target, 0.1))
	{
		Offset = Target;
		OffsetVelocity = 0.0;
		SetComponentTickEnabled(false);
	}
	SpringArm->SocketOffset.Y = Offset;
}

void UWPShoulderSwapComponent::SwapShoulder()
{
	SetRightShoulder(!bRightShoulder);
}

void UWPShoulderSwapComponent::SetRightShoulder(bool bNewRightShoulder)
{
	bRightShoulder = bNewRightShoulder;
	SetComponentTickEnabled(true);
}

void UWPShoulderSwapComponent::HandleRestarted(APawn* Pawn)
{
	BindInput();
}

void UWPShoulderSwapComponent::BindInput()
{
	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(GetOwner<APawn>()->InputComponent);
	if (SwapAction == nullptr || EnhancedInput == nullptr)
	{
		return;
	}

	// The pawn can restart without losing its input, and two bindings would cancel each other.
	EnhancedInput->ClearBindingsForObject(this);
	EnhancedInput->BindAction(SwapAction, ETriggerEvent::Started, this, &UWPShoulderSwapComponent::SwapShoulder);
}
