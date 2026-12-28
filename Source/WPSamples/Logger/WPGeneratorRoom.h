// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/Actor.h"
#include "Shared/WPSampleDemo.h"
#include "WPGeneratorRoom.generated.h"

class UHorizontalBox;
class UPointLightComponent;
class UTextBlock;
class UVerticalBox;
class UWPLoggerSubsystem;
class UWPSampleButton;

/** Generator that gets hotter and hotter and writes down what happens to it. */
UCLASS(Abstract)
class AWPOverheatingGenerator : public AActor
{
	GENERATED_BODY()

public:
	AWPOverheatingGenerator();

	virtual void Tick(float DeltaSeconds) override;

	void StartGenerator();
	void CoolDown();

	bool IsRunning() const { return bRunning; }
	float GetTemperature() const { return Temperature; }

protected:
	virtual void BeginPlay() override;

	/** Part that shakes. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<USceneComponent> Body;

	/** Light that warns of the temperature. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WP|Samples")
	TObjectPtr<UPointLightComponent> AlarmLight;

	/** Degrees that the temperature changes each second. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (ClampMin = "0.0"))
	float HeatingSpeed = 10.0f;

	/** Temperature when it is off. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (Units = "Celsius"))
	float RoomTemperature = 20.0f;

	/** Temperature that switches the alarm on. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (Units = "Celsius"))
	float WarningTemperature = 80.0f;

	/** Temperature that stops the generator. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples", meta = (Units = "Celsius"))
	float MaxTemperature = 110.0f;

private:
	void CheckTemperature();
	void SetWarned(bool bNewWarned);

	float Temperature = 0.0f;
	bool bRunning = false;
	bool bWarned = false;
};

/** Terminal that reads the log of the generator in any session, also the ones of other days. */
UCLASS(Abstract)
class UWPLogViewerWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void Open();
	void Close();

protected:
	virtual void NativeOnInitialized() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SessionText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> LinesBox;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHorizontalBox> ButtonsBox;

	/** Class of the buttons. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples")
	TSubclassOf<UWPSampleButton> ButtonClass;

	/** Font of the lines. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples")
	FSlateFontInfo LineFont;

	/** Color of the lines. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples")
	FLinearColor LineColor = FLinearColor::White;

	/** Color of the warnings and the errors. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples")
	FLinearColor WarningColor = FLinearColor::Red;

	/** Lines that fit in the panel. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples", meta = (ClampMin = "1"))
	int32 MaxLines = 13;

private:
	void ShowPrevious();
	void ShowNext();
	void ShowSession(int32 Index);
	void AddLine(const FString& Line, const FLinearColor& Color);

	UWPLoggerSubsystem* GetLogger() const;

	TArray<FString> Sessions;
	int32 SessionIndex = 0;
};

/** Lets the player look after the generator and read its log. */
UCLASS()
class AWPGeneratorRoomDemo : public AWPSampleDemo
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BuildControls(UWPSampleDemoWidget& Controls) override;

	/** Generator of the room. */
	UPROPERTY(EditInstanceOnly, Category = "WP|Samples")
	TObjectPtr<AWPOverheatingGenerator> Generator;

	/** Panel that shows the log. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TSubclassOf<UWPLogViewerWidget> ViewerClass;

private:
	UPROPERTY(Transient)
	TObjectPtr<UWPLogViewerWidget> Viewer;
};
