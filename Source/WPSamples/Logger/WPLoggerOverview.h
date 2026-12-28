// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Logger/WPLogLevel.h"
#include "Shared/WPSampleOverview.h"
#include "WPLoggerOverview.generated.h"

class UWPLoggerSubsystem;
class UWPLogViewerWidget;

/** Boxes that count the registered messages of a level. */
USTRUCT()
struct FWPLoggerStack
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	EWPLogLevel Level = EWPLogLevel::Log;

	/** Boxes from the floor up. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TArray<TObjectPtr<AActor>> Boxes;
};

/** Writes a message of any level with UE_LOG and reads the saved sessions. Each stack grows with the messages that the logger registers. */
UCLASS()
class AWPLoggerOverview : public AWPSampleOverview
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void BuildControls(UWPSampleOverviewWidget& Controls) override;
	virtual FString GetState() const override;

	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TArray<FWPLoggerStack> Stacks;

	/** Panel that warns that the logger is off. It is the one of the Demo. */
	UPROPERTY(EditAnywhere, Category = "WP|Samples")
	TSubclassOf<UWPLogViewerWidget> AlertClass;

private:
	void Write(EWPLogLevel Level);
	void Flush();
	void ListSessions();
	void ReadLastSession();
	void ShowStacks();

	/** Shows the alert when the logger is off. */
	bool CheckLogger();

	UPROPERTY(Transient)
	TObjectPtr<UWPLogViewerWidget> Alert;

	// It does not exist when the logger is off in the project settings.
	TWeakObjectPtr<UWPLoggerSubsystem> Logger;

	TMap<EWPLogLevel, int32> Counts;
	FString LastSession;
};
