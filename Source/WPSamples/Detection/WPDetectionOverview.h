// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Detection/WPDetectable.h"
#include "Shared/WPSampleOverview.h"
#include "Shared/WPSamplePawn.h"
#include "WPDetectionOverview.generated.h"

class ACameraActor;
class UStaticMeshComponent;
class UWPCameraDetectionStrategy;
class UWPCursorDetectionStrategy;
class UWPDetectionStrategy;
class UWPObjectDetectorComponent;
class UWPOrientationDetectionStrategy;
class UWPPositionDetectionStrategy;

/** Object that turns red while it is detected. */
UCLASS()
class AWPDetectableObject : public AActor, public IWPDetectable
{
	GENERATED_BODY()

public:
	AWPDetectableObject();

	virtual bool CanBeDetected_Implementation() const override { return bCanBeDetected; }
	virtual void OnDetected_Implementation() override;
	virtual void OnLostDetection_Implementation() override;

	/** Whether the detectors can see the object. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	bool bCanBeDetected = true;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** Material of the whole object while it is detected. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TObjectPtr<UMaterialInterface> DetectedMaterial;
};

/** Turret that carries the detector. Two of the strategies look from its position. */
UCLASS(Abstract)
class AWPDetectorTurret : public AWPSamplePawn
{
	GENERATED_BODY()

public:
	AWPDetectorTurret();

	UWPObjectDetectorComponent* GetDetector() const { return Detector; }

	/** Direction where the player turns: -1 is left and 1 is right. */
	float GetTurnInput() const { return GetMoveInput().X; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UWPObjectDetectorComponent> Detector;
};

/** Detects the objects of the floor with the four strategies of the module. */
UCLASS()
class AWPDetectionOverview : public AWPSampleOverview
{
	GENERATED_BODY()

public:
	AWPDetectionOverview();

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;
	virtual void BuildControls(UWPSampleOverviewWidget& Controls) override;
	virtual FString GetState() const override;

	UPROPERTY(EditAnywhere, Instanced, Category = "WP|Samples")
	TObjectPtr<UWPCameraDetectionStrategy> CameraStrategy;

	UPROPERTY(EditAnywhere, Instanced, Category = "WP|Samples")
	TObjectPtr<UWPCursorDetectionStrategy> CursorStrategy;

	UPROPERTY(EditAnywhere, Instanced, Category = "WP|Samples")
	TObjectPtr<UWPOrientationDetectionStrategy> OrientationStrategy;

	UPROPERTY(EditAnywhere, Instanced, Category = "WP|Samples")
	TObjectPtr<UWPPositionDetectionStrategy> PositionStrategy;

	/** Actor that carries the detector. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AWPDetectorTurret> Turret;

	/** Shows the radius of the strategies that look from the turret. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AActor> TurretZone;

	/** Camera of the sample, which turns with its own strategy. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<ACameraActor> ViewCamera;

	/** Mark at the center of the screen, where the camera strategy looks. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TSubclassOf<UUserWidget> CrosshairClass;

	/** Speed of the camera when it turns. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (Units = "deg/s"))
	float CameraTurnSpeed = 10.0f;

	/** Speed of the turret when it turns. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (Units = "deg/s"))
	float TurretTurnSpeed = 90.0f;

private:
	void UseStrategy(UWPDetectionStrategy* Strategy);
	void ToggleSingleHit();
	void ToggleHalfOfTheObjects();
	void ToggleUpdateOnTick();
	void UpdateDetection();
	void ClearDetection();

	// The active strategy is red, and the options that do not apply are disabled.
	void RefreshButtons();

	UFUNCTION()
	void HandleActorDetected(AActor* Actor);

	UFUNCTION()
	void HandleActorLost(AActor* Actor);

	UPROPERTY(Transient)
	TObjectPtr<UWPObjectDetectorComponent> Detector;

	UPROPERTY(Transient)
	TObjectPtr<UUserWidget> Crosshair;

	UPROPERTY(Transient)
	TMap<TObjectPtr<UWPDetectionStrategy>, TObjectPtr<UWPSampleButton>> StrategyButtons;

	UPROPERTY(Transient)
	TObjectPtr<UWPSampleButton> SingleHitButton;

	UPROPERTY(Transient)
	TObjectPtr<UWPSampleButton> UpdateButton;

	FRotator CameraRotation = FRotator::ZeroRotator;
};
