// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Shared/WPSampleOverview.h"
#include "WPCharacterOverview.generated.h"

class AWPCharacterBase;
class USpringArmComponent;

/** Character of the framework that the sample can use. */
USTRUCT()
struct FWPCharacterVariant
{
	GENERATED_BODY()

	/** Text of its button. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	FText Title;

	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TSubclassOf<AWPCharacterBase> CharacterClass;
};

/** Plays with the four characters of the framework, which share the movement and only change the camera. */
UCLASS()
class AWPCharacterOverview : public AWPSampleOverview
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;
	virtual void BuildControls(UWPSampleOverviewWidget& Controls) override;
	virtual FString GetState() const override;

	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TArray<FWPCharacterVariant> Variants;

	/** Places where the characters appear. The player starts with the first one. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TArray<TObjectPtr<AActor>> Starts;

	/** Rotation of the camera at the start. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	FRotator InitialRotation = FRotator(-20.0f, 0.0f, 0.0f);

private:
	void UseVariant(int32 Index);
	void ToggleSprint();
	void ToggleCrouch();
	void Jump();
	void LookNorth();
	void ChangeTarget();
	void ToggleFocusOffset();
	void SwapShoulder();
	void ToggleRecenter();
	void ChangeArmLength();
	void TurnArm();
	void ChangeVerticalAngle();

	void PossessCharacter(int32 Index);

	/** The options of a camera are only available with it. */
	void ShowAvailableButtons();

	USpringArmComponent* GetSpringArm() const;

	UFUNCTION()
	void HandleJumped();

	UFUNCTION()
	void HandleCrouchProgress(float Progress);

	/** Character of the player. */
	UPROPERTY(Transient)
	TObjectPtr<AWPCharacterBase> Character;

	UPROPERTY(Transient)
	TArray<TObjectPtr<AWPCharacterBase>> Characters;

	TArray<TWeakObjectPtr<UWPSampleButton>> VariantButtons;
	TWeakObjectPtr<UWPSampleButton> SprintButton;
	TWeakObjectPtr<UWPSampleButton> CrouchButton;
	TWeakObjectPtr<UWPSampleButton> NorthButton;
	TWeakObjectPtr<UWPSampleButton> FocusButton;
	TWeakObjectPtr<UWPSampleButton> ShoulderButton;
	TWeakObjectPtr<UWPSampleButton> RecenterButton;
	TArray<TWeakObjectPtr<UWPSampleButton>> TopDownButtons;
};
