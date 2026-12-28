// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Motion/WPLookAtComponent.h"

#include "GameFramework/Actor.h"
#include "Kismet/KismetMathLibrary.h"
#include "WPFramework.h"

UWPLookAtComponent::UWPLookAtComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UWPLookAtComponent::BeginPlay()
{
	Super::BeginPlay();

	if (GetFrozenAxes() == EWPAxis::All)
	{
		UE_LOG(LogWP, Error, TEXT("UWPLookAtComponent on %s freezes all axes; at least one axis must be free to rotate."), *GetNameSafe(GetOwner()));
	}
}

void UWPLookAtComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	AActor* Owner = GetOwner();
	const EWPAxis Frozen = GetFrozenAxes();
	if (Owner == nullptr || Target == nullptr || Frozen == EWPAxis::All)
	{
		return;
	}

	const FRotator CurrentRotation = Owner->GetActorRotation();
	const FRotator LookAtRotation = UKismetMathLibrary::FindLookAtRotation(Owner->GetActorLocation(), Target->GetActorLocation());

	// Keep the current angle on frozen axes and aim the free ones at the target.
	FRotator TargetRotation;
	TargetRotation.Roll = EnumHasAnyFlags(Frozen, EWPAxis::X) ? CurrentRotation.Roll : LookAtRotation.Roll;
	TargetRotation.Pitch = EnumHasAnyFlags(Frozen, EWPAxis::Y) ? CurrentRotation.Pitch : LookAtRotation.Pitch;
	TargetRotation.Yaw = EnumHasAnyFlags(Frozen, EWPAxis::Z) ? CurrentRotation.Yaw : LookAtRotation.Yaw;

	Owner->SetActorRotation(FMath::RInterpTo(CurrentRotation, TargetRotation, DeltaTime, RotationSpeed));
}
