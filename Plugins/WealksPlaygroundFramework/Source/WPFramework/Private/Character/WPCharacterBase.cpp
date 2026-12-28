// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Character/WPCharacterBase.h"

#include "Camera/PlayerCameraManager.h"
#include "Components/CapsuleComponent.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "WPFramework.h"

AWPCharacterBase::AWPCharacterBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UWPCharacterMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	// Camera mount only: no camera is created here so the camera layer stays
	// interchangeable. Placed near eye height; adjustable per Blueprint variant.
	CameraAnchor = CreateDefaultSubobject<USceneComponent>(TEXT("CameraAnchor"));
	CameraAnchor->SetupAttachment(GetCapsuleComponent());
	CameraAnchor->SetRelativeLocation(FVector(0.0f, 0.0f, 60.0f));

	// Sane CDO default for the variable-height jump; the movement component's
	// JumpHoldTime re-applies the authoritative value at BeginPlay.
	JumpMaxHoldTime = 0.2f;
}

void AWPCharacterBase::BeginPlay()
{
	Super::BeginPlay();

	StandingCameraZ = CameraAnchor->GetRelativeLocation().Z;

	// Re-expose the component's crouch progress on the character.
	if (UWPCharacterMovementComponent* WPMovement = GetWPCharacterMovement())
	{
		WPMovement->OnCrouchProgress.AddDynamic(this, &AWPCharacterBase::HandleCrouchProgress);
	}
}

void AWPCharacterBase::PawnClientRestart()
{
	Super::PawnClientRestart();

	AddDefaultMappingContext();
	ApplyLookLimits();
}

void AWPCharacterBase::NotifyControllerChanged()
{
	// PreviousController still holds the outgoing controller until Super updates it.
	if (PreviousController != GetController())
	{
		RemoveDefaultMappingContext(PreviousController);
		ResetLookLimits(PreviousController);

		// The release of the held inputs will not reach this pawn anymore.
		UWPCharacterMovementComponent* WPMovement = GetWPCharacterMovement();
		if (PreviousController != nullptr && WPMovement != nullptr)
		{
			WPMovement->SetSprinting(false);

			// UnCrouch only asks for it, and the movement does not attend the request without a controller.
			UnCrouch();
			if (IsCrouched())
			{
				WPMovement->UnCrouch(false);
			}
		}
	}

	Super::NotifyControllerChanged();
}

void AWPCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInput == nullptr)
	{
		UE_LOG(LogWP, Warning, TEXT("AWPCharacterBase: SetupPlayerInputComponent expected a UEnhancedInputComponent."));
		return;
	}

	if (MoveAction != nullptr)
	{
		EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AWPCharacterBase::Move);
	}
	else
	{
		UE_LOG(LogWP, Warning, TEXT("AWPCharacterBase: MoveAction is not assigned."));
	}

	if (LookAction != nullptr)
	{
		EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AWPCharacterBase::Look);
	}
	else
	{
		UE_LOG(LogWP, Warning, TEXT("AWPCharacterBase: LookAction is not assigned."));
	}

	if (JumpAction != nullptr)
	{
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &AWPCharacterBase::JumpStarted);
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &AWPCharacterBase::JumpCompleted);
	}
	else
	{
		UE_LOG(LogWP, Warning, TEXT("AWPCharacterBase: JumpAction is not assigned."));
	}

	if (CrouchAction != nullptr)
	{
		EnhancedInput->BindAction(CrouchAction, ETriggerEvent::Started, this, &AWPCharacterBase::CrouchStarted);
		EnhancedInput->BindAction(CrouchAction, ETriggerEvent::Completed, this, &AWPCharacterBase::CrouchCompleted);
	}
	else
	{
		UE_LOG(LogWP, Warning, TEXT("AWPCharacterBase: CrouchAction is not assigned."));
	}

	if (SprintAction != nullptr)
	{
		EnhancedInput->BindAction(SprintAction, ETriggerEvent::Started, this, &AWPCharacterBase::SprintStarted);
		EnhancedInput->BindAction(SprintAction, ETriggerEvent::Completed, this, &AWPCharacterBase::SprintCompleted);
	}
	else
	{
		UE_LOG(LogWP, Warning, TEXT("AWPCharacterBase: SprintAction is not assigned."));
	}
}

void AWPCharacterBase::OnJumped_Implementation()
{
	Super::OnJumped_Implementation();

	OnJumpedEvent.Broadcast();
}

void AWPCharacterBase::OnStartCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust)
{
	Super::OnStartCrouch(HalfHeightAdjust, ScaledHalfHeightAdjust);

	CrouchCapsuleShift = GetCharacterMovement()->bCrouchMaintainsBaseLocation ? HalfHeightAdjust : 0.0f;
}

void AWPCharacterBase::OnEndCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust)
{
	Super::OnEndCrouch(HalfHeightAdjust, ScaledHalfHeightAdjust);

	CrouchCapsuleShift = GetCharacterMovement()->bCrouchMaintainsBaseLocation ? -HalfHeightAdjust : 0.0f;
}

float AWPCharacterBase::GetNormalizedSpeed() const
{
	const float MaxSpeed = GetCharacterMovement()->GetMaxSpeed();
	if (MaxSpeed <= KINDA_SMALL_NUMBER)
	{
		return 0.0f;
	}

	const FVector HorizontalVelocity = GetVelocity() * FVector(1.0f, 1.0f, 0.0f);
	return FMath::Clamp(HorizontalVelocity.Size() / MaxSpeed, 0.0f, 1.0f);
}

bool AWPCharacterBase::IsGrounded() const
{
	return GetCharacterMovement()->IsMovingOnGround();
}

UWPCharacterMovementComponent* AWPCharacterBase::GetWPCharacterMovement() const
{
	return Cast<UWPCharacterMovementComponent>(GetCharacterMovement());
}

void AWPCharacterBase::AddDefaultMappingContext()
{
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (PlayerController == nullptr || !PlayerController->IsLocalController())
	{
		return;
	}

	if (DefaultMappingContext == nullptr)
	{
		UE_LOG(LogWP, Warning, TEXT("AWPCharacterBase: DefaultMappingContext is not assigned."));
		return;
	}

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(DefaultMappingContext, 0);
	}
}

void AWPCharacterBase::RemoveDefaultMappingContext(AController* OldController)
{
	const APlayerController* PlayerController = Cast<APlayerController>(OldController);
	if (PlayerController == nullptr || !PlayerController->IsLocalController() || DefaultMappingContext == nullptr)
	{
		return;
	}

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
	{
		Subsystem->RemoveMappingContext(DefaultMappingContext);
	}
}

void AWPCharacterBase::ApplyLookLimits()
{
	const APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (bFixedCamera || PlayerController == nullptr || !PlayerController->IsLocalController() || PlayerController->PlayerCameraManager == nullptr)
	{
		return;
	}

	APlayerCameraManager* CameraManager = PlayerController->PlayerCameraManager;
	CameraManager->ViewPitchMin = MinLookPitch;
	CameraManager->ViewPitchMax = MaxLookPitch;
	if (bLimitLookYaw)
	{
		CameraManager->ViewYawMin = MinLookYaw;
		CameraManager->ViewYawMax = MaxLookYaw;
	}
}

void AWPCharacterBase::ResetLookLimits(AController* OldController)
{
	const APlayerController* PlayerController = Cast<APlayerController>(OldController);
	if (bFixedCamera || PlayerController == nullptr || !PlayerController->IsLocalController() || PlayerController->PlayerCameraManager == nullptr)
	{
		return;
	}

	APlayerCameraManager* CameraManager = PlayerController->PlayerCameraManager;
	const APlayerCameraManager* Defaults = CameraManager->GetClass()->GetDefaultObject<APlayerCameraManager>();
	CameraManager->ViewPitchMin = Defaults->ViewPitchMin;
	CameraManager->ViewPitchMax = Defaults->ViewPitchMax;
	CameraManager->ViewYawMin = Defaults->ViewYawMin;
	CameraManager->ViewYawMax = Defaults->ViewYawMax;
}

void AWPCharacterBase::Move(const FInputActionValue& Value)
{
	// Dead-zone and normalization are handled by the Input Modifiers on the asset.
	const FVector2D MoveInput = Value.Get<FVector2D>();

	// Move relative to the control rotation's yaw so forward follows the camera.
	double ForwardYaw = GetControlRotation().Yaw;

	// A fixed camera ignores the control rotation, so its own yaw is used.
	const APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (bFixedCamera && PlayerController != nullptr && PlayerController->PlayerCameraManager != nullptr)
	{
		ForwardYaw = PlayerController->PlayerCameraManager->GetCameraRotation().Yaw;
	}

	const FRotator YawRotation(0.0, ForwardYaw, 0.0);
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDirection, MoveInput.Y);
	AddMovementInput(RightDirection, MoveInput.X);
}

void AWPCharacterBase::Look(const FInputActionValue& Value)
{
	if (bFixedCamera)
	{
		return;
	}

	const FVector2D LookInput = Value.Get<FVector2D>();

	AddControllerYawInput(LookInput.X * LookSensitivity);
	AddControllerPitchInput(LookInput.Y * LookSensitivity * (bInvertLookY ? -1.0f : 1.0f));
}

void AWPCharacterBase::JumpStarted()
{
	Jump();
}

void AWPCharacterBase::JumpCompleted()
{
	StopJumping();
}

void AWPCharacterBase::CrouchStarted()
{
	Crouch();
}

void AWPCharacterBase::CrouchCompleted()
{
	UnCrouch();
}

void AWPCharacterBase::SprintStarted()
{
	if (UWPCharacterMovementComponent* WPMovement = GetWPCharacterMovement())
	{
		WPMovement->SetSprinting(true);
	}
}

void AWPCharacterBase::SprintCompleted()
{
	if (UWPCharacterMovementComponent* WPMovement = GetWPCharacterMovement())
	{
		WPMovement->SetSprinting(false);
	}
}

void AWPCharacterBase::HandleCrouchProgress(float Progress)
{
	// The capsule resizes instantly and drags the anchor with it, so cancel that jump
	// and fade it out as the transition completes. Never raise a low anchor on crouch.
	const float CrouchedCameraZ = FMath::Min(CrouchedEyeHeight, StandingCameraZ);
	const float RemainingShift = CrouchCapsuleShift * (IsCrouched() ? 1.0f - Progress : Progress);

	FVector AnchorLocation = CameraAnchor->GetRelativeLocation();
	AnchorLocation.Z = FMath::Lerp(StandingCameraZ, CrouchedCameraZ, Progress) + RemainingShift;
	CameraAnchor->SetRelativeLocation(AnchorLocation);

	OnCrouchProgress.Broadcast(Progress);
}
