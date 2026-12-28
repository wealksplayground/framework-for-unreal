// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Character/WPCharacterOverview.h"
#include "Camera/PlayerCameraManager.h"
#include "Character/WPCameraRecenterComponent.h"
#include "Character/WPCharacterBase.h"
#include "Character/WPCharacterMovementComponent.h"
#include "Character/WPShoulderSwapComponent.h"
#include "Character/WPTopDownArmComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"

void AWPCharacterOverview::BeginPlay()
{
	Super::BeginPlay();
	UseVariant(0);
	GetWorld()->GetFirstPlayerController()->SetControlRotation(InitialRotation);
}

void AWPCharacterOverview::BuildControls(UWPSampleOverviewWidget& Controls)
{
	Controls.AddGroup(INVTEXT("Blueprint"));
	for (int32 Index = 0; Index < Variants.Num(); ++Index)
	{
		if (Index > 0 && Index % 2 == 0)
		{
			Controls.AddRow();
		}
		VariantButtons.Add(Controls.AddButton(Variants[Index].Title, FSimpleDelegate::CreateUObject(this, &AWPCharacterOverview::UseVariant, Index)));
	}

	Controls.AddGroup(INVTEXT("Movement"));
	SprintButton = Controls.AddButton(INVTEXT("SetSprinting"), FSimpleDelegate::CreateUObject(this, &AWPCharacterOverview::ToggleSprint));
	Controls.AddRow();
	CrouchButton = Controls.AddButton(INVTEXT("Crouch"), FSimpleDelegate::CreateUObject(this, &AWPCharacterOverview::ToggleCrouch));
	Controls.AddButton(INVTEXT("Jump"), FSimpleDelegate::CreateUObject(this, &AWPCharacterOverview::Jump));

	Controls.AddGroup(INVTEXT("Camera"));
	Controls.AddButton(INVTEXT("Possess"), FSimpleDelegate::CreateUObject(this, &AWPCharacterOverview::ChangeTarget));
	NorthButton = Controls.AddButton(INVTEXT("Look north"), FSimpleDelegate::CreateUObject(this, &AWPCharacterOverview::LookNorth));
	Controls.AddRow();
	FocusButton = Controls.AddButton(INVTEXT("TargetOffset"), FSimpleDelegate::CreateUObject(this, &AWPCharacterOverview::ToggleFocusOffset));
	ShoulderButton = Controls.AddButton(INVTEXT("SwapShoulder"), FSimpleDelegate::CreateUObject(this, &AWPCharacterOverview::SwapShoulder));
	Controls.AddRow();
	RecenterButton = Controls.AddButton(INVTEXT("bRecenter"), FSimpleDelegate::CreateUObject(this, &AWPCharacterOverview::ToggleRecenter));

	Controls.AddGroup(INVTEXT("Top-down arm"));
	TopDownButtons.Add(Controls.AddButton(INVTEXT("SetArmLength"), FSimpleDelegate::CreateUObject(this, &AWPCharacterOverview::ChangeArmLength)));
	Controls.AddRow();
	TopDownButtons.Add(Controls.AddButton(INVTEXT("SetHorizontalAngle"), FSimpleDelegate::CreateUObject(this, &AWPCharacterOverview::TurnArm)));
	TopDownButtons.Add(Controls.AddButton(INVTEXT("SetVerticalAngle"), FSimpleDelegate::CreateUObject(this, &AWPCharacterOverview::ChangeVerticalAngle)));
}

FString AWPCharacterOverview::GetState() const
{
	const UWPCharacterMovementComponent* Movement = Character->GetWPCharacterMovement();
	const FRotator View = GetWorld()->GetFirstPlayerController()->PlayerCameraManager->GetCameraRotation();
	return FString::Printf(TEXT("GetNormalizedSpeed: %.2f\nIsGrounded: %s\nIsSprinting: %s\nGetCrouchProgress: %.2f\nMaximum speed: %.0f cm/s\nCamera: yaw %.0f°, pitch %.0f°"),
		Character->GetNormalizedSpeed(), *LexToString(Character->IsGrounded()), *LexToString(Movement->IsSprinting()), Movement->GetCrouchProgress(), Movement->GetMaxSpeed(), View.Yaw, View.Pitch);
}

void AWPCharacterOverview::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// The keys of the character change them too.
	SprintButton->SetHighlighted(Character->GetWPCharacterMovement()->IsSprinting());
	CrouchButton->SetHighlighted(Character->IsCrouched());

	// There are no animations here, so the body only gets shorter.
	for (const AWPCharacterBase* Each : Characters)
	{
		const UWPCharacterMovementComponent* Movement = Each->GetWPCharacterMovement();
		const float CrouchedScale = Movement->GetCrouchedHalfHeight() / Each->GetDefaultHalfHeight();
		Each->GetMesh()->SetRelativeScale3D(FVector(1.0f, 1.0f, FMath::Lerp(1.0f, CrouchedScale, Movement->GetCrouchProgress())));
	}
}

void AWPCharacterOverview::UseVariant(int32 Index)
{
	APlayerController* Player = GetWorld()->GetFirstPlayerController();
	const FRotator Rotation = Player->GetControlRotation();
	const int32 ActiveIndex = FMath::Max(Characters.IndexOfByKey(Character), 0);

	FActorSpawnParameters Parameters;
	Parameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	Characters.SetNum(Starts.Num());
	for (int32 Each = 0; Each < Starts.Num(); ++Each)
	{
		const FTransform Place = Characters[Each] ? Characters[Each]->GetActorTransform() : Starts[Each]->GetActorTransform();
		if (Characters[Each])
		{
			Characters[Each]->Destroy();
		}

		Characters[Each] = GetWorld()->SpawnActor<AWPCharacterBase>(Variants[Index].CharacterClass, Place, Parameters);
		Characters[Each]->OnJumpedEvent.AddDynamic(this, &AWPCharacterOverview::HandleJumped);
		Characters[Each]->OnCrouchProgress.AddDynamic(this, &AWPCharacterOverview::HandleCrouchProgress);
	}

	Player->SetControlRotation(Rotation);
	PossessCharacter(ActiveIndex);

	for (int32 Variant = 0; Variant < VariantButtons.Num(); ++Variant)
	{
		VariantButtons[Variant]->SetActive(Variant == Index);
	}
}

void AWPCharacterOverview::PossessCharacter(int32 Index)
{
	APlayerController* Player = GetWorld()->GetFirstPlayerController();
	const FRotator Rotation = Player->GetControlRotation();
	Character = Characters[Index];

	// The possession turns the camera to where the character looks.
	Player->Possess(Character);
	Player->SetControlRotation(Rotation);
	ShowAvailableButtons();
}

void AWPCharacterOverview::ShowAvailableButtons()
{
	const UWPTopDownArmComponent* TopDownArm = Character->FindComponentByClass<UWPTopDownArmComponent>();
	const UWPCameraRecenterComponent* Recenter = Character->FindComponentByClass<UWPCameraRecenterComponent>();
	const USpringArmComponent* SpringArm = GetSpringArm();

	NorthButton->SetAvailable(TopDownArm == nullptr);
	FocusButton->SetAvailable(SpringArm != nullptr);
	FocusButton->SetHighlighted(SpringArm && !SpringArm->TargetOffset.IsZero());
	ShoulderButton->SetAvailable(Character->FindComponentByClass<UWPShoulderSwapComponent>() != nullptr);
	RecenterButton->SetAvailable(Recenter != nullptr);
	RecenterButton->SetHighlighted(Recenter && Recenter->bRecenter);
	for (const TWeakObjectPtr<UWPSampleButton>& Button : TopDownButtons)
	{
		Button->SetAvailable(TopDownArm != nullptr);
	}
}

USpringArmComponent* AWPCharacterOverview::GetSpringArm() const
{
	return Character->FindComponentByClass<USpringArmComponent>();
}

void AWPCharacterOverview::ToggleSprint()
{
	UWPCharacterMovementComponent* Movement = Character->GetWPCharacterMovement();
	Movement->SetSprinting(!Movement->IsSprinting());
}

void AWPCharacterOverview::ToggleCrouch()
{
	if (Character->IsCrouched())
	{
		Character->UnCrouch();
	}
	else
	{
		Character->Crouch();
	}
}

void AWPCharacterOverview::Jump()
{
	Character->Jump();
}

void AWPCharacterOverview::LookNorth()
{
	GetWorld()->GetFirstPlayerController()->SetControlRotation(InitialRotation);
}

void AWPCharacterOverview::ChangeTarget()
{
	PossessCharacter((Characters.IndexOfByKey(Character) + 1) % Characters.Num());
}

void AWPCharacterOverview::ToggleFocusOffset()
{
	// The lag of the arm smooths the change.
	USpringArmComponent* SpringArm = GetSpringArm();
	SpringArm->TargetOffset = SpringArm->TargetOffset.IsZero() ? FVector(0.0, 0.0, 100.0) : FVector::ZeroVector;
	AddMessage(FString::Printf(TEXT("TargetOffset.Z = %.0f"), SpringArm->TargetOffset.Z));
	ShowAvailableButtons();
}

void AWPCharacterOverview::SwapShoulder()
{
	UWPShoulderSwapComponent* Shoulder = Character->FindComponentByClass<UWPShoulderSwapComponent>();
	Shoulder->SwapShoulder();
	AddMessage(TEXT("IsRightShoulder"), Shoulder->IsRightShoulder());
}

void AWPCharacterOverview::ToggleRecenter()
{
	UWPCameraRecenterComponent* Recenter = Character->FindComponentByClass<UWPCameraRecenterComponent>();
	Recenter->bRecenter = !Recenter->bRecenter;
	AddMessage(FString::Printf(TEXT("bRecenter = %s, after %.0f s"), *LexToString(Recenter->bRecenter), Recenter->RecenterDelay));
	ShowAvailableButtons();
}

void AWPCharacterOverview::ChangeArmLength()
{
	UWPTopDownArmComponent* Arm = Character->FindComponentByClass<UWPTopDownArmComponent>();
	Arm->SetArmLength(Arm->GetArmLength() < 900.0f ? 900.0f : 600.0f);
	AddMessage(FString::Printf(TEXT("SetArmLength(%.0f)"), Arm->GetArmLength()));
}

void AWPCharacterOverview::TurnArm()
{
	UWPTopDownArmComponent* Arm = Character->FindComponentByClass<UWPTopDownArmComponent>();
	Arm->SetHorizontalAngle(Arm->GetHorizontalAngle() + 45.0f);
	AddMessage(FString::Printf(TEXT("SetHorizontalAngle(%.0f)"), Arm->GetHorizontalAngle()));
}

void AWPCharacterOverview::ChangeVerticalAngle()
{
	UWPTopDownArmComponent* Arm = Character->FindComponentByClass<UWPTopDownArmComponent>();
	Arm->SetVerticalAngle(Arm->GetVerticalAngle() < 60.0f ? 85.0f : 50.0f);
	AddMessage(FString::Printf(TEXT("SetVerticalAngle(%.0f)"), Arm->GetVerticalAngle()));
}

void AWPCharacterOverview::HandleJumped()
{
	AddMessage(TEXT("OnJumpedEvent"));
}

void AWPCharacterOverview::HandleCrouchProgress(float Progress)
{
	if (Progress == 0.0f || Progress == 1.0f)
	{
		AddMessage(FString::Printf(TEXT("OnCrouchProgress(%.0f)"), Progress));
	}
}
