// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Logger/WPLoggerOverview.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Logger/WPLoggerSubsystem.h"
#include "Logger/WPGeneratorRoom.h"
#include "Settings/WPProjectSettings.h"

// The category lets every level through, because by default the engine discards the two lowest ones.
DEFINE_LOG_CATEGORY_STATIC(LogWPDoor, All, All);

namespace
{
	// The name is also written as text, because a game packaged in Shipping does not have the category.
	constexpr const TCHAR* DoorCategory = TEXT("LogWPDoor");
}

void AWPLoggerOverview::BeginPlay()
{
	Logger = GetGameInstance()->GetSubsystem<UWPLoggerSubsystem>();
	Super::BeginPlay();
	ShowStacks();
	CheckLogger();
}

void AWPLoggerOverview::BuildControls(UWPSampleOverviewWidget& Controls)
{
	const auto AddWrite = [this, &Controls](const FText& Label, EWPLogLevel Level)
	{
		Controls.AddButton(Label, FSimpleDelegate::CreateUObject(this, &AWPLoggerOverview::Write, Level));
	};

	Controls.AddGroup(INVTEXT("UE_LOG"));
	AddWrite(INVTEXT("VeryVerbose"), EWPLogLevel::Verbose);
	AddWrite(INVTEXT("Verbose"), EWPLogLevel::Debug);
	AddWrite(INVTEXT("Log"), EWPLogLevel::Log);
	Controls.AddRow();
	AddWrite(INVTEXT("Warning"), EWPLogLevel::Warning);
	AddWrite(INVTEXT("Error"), EWPLogLevel::Error);

	Controls.AddGroup(INVTEXT("Session files"));
	Controls.AddButton(INVTEXT("Flush"), FSimpleDelegate::CreateUObject(this, &AWPLoggerOverview::Flush), EWPSampleButtonStyle::Primary);
	Controls.AddRow();
	Controls.AddButton(INVTEXT("GetSessions"), FSimpleDelegate::CreateUObject(this, &AWPLoggerOverview::ListSessions));
	Controls.AddButton(INVTEXT("GetSession"), FSimpleDelegate::CreateUObject(this, &AWPLoggerOverview::ReadLastSession));
}

FString AWPLoggerOverview::GetState() const
{
	if (!Logger.IsValid())
	{
		return TEXT("The logger is off. Switch it on in Project Settings > Wealk's Playground > WP Project and play again.");
	}

	int32 NumRegistered = 0;
	for (const TPair<EWPLogLevel, int32>& Count : Counts)
	{
		NumRegistered += Count.Value;
	}

	const UWPProjectSettings* Settings = GetDefault<UWPProjectSettings>();
	return FString::Printf(TEXT("Minimum level: %s\nMaximum sessions: %d\nRegistered messages: %d"),
		*StaticEnum<EWPLogLevel>()->GetNameStringByValue(static_cast<int64>(Settings->MinimumLogLevel)), Settings->MaxSessions, NumRegistered);
}

void AWPLoggerOverview::Write(EWPLogLevel Level)
{
	// There is no button for Fatal, because it closes the game.
	switch (Level)
	{
	case EWPLogLevel::Verbose:
		UE_LOG(LogWPDoor, VeryVerbose, TEXT("The door is 2 metres away"));
		break;
	case EWPLogLevel::Debug:
		UE_LOG(LogWPDoor, Verbose, TEXT("The key fits in the lock"));
		break;
	case EWPLogLevel::Log:
		UE_LOG(LogWPDoor, Log, TEXT("The door is open"));
		break;
	case EWPLogLevel::Warning:
		UE_LOG(LogWPDoor, Warning, TEXT("The door has no sound"));
		break;
	case EWPLogLevel::Error:
		UE_LOG(LogWPDoor, Error, TEXT("The next room was not found"));
		break;
	default:
		break;
	}

	// The messages below the minimum level reach the output log, but not the file.
	if (CheckLogger() && Level >= GetDefault<UWPProjectSettings>()->MinimumLogLevel)
	{
		++Counts.FindOrAdd(Level);
		ShowStacks();
	}
}

void AWPLoggerOverview::Flush()
{
	if (!CheckLogger())
	{
		return;
	}

	Logger->Flush();
	AddMessage(TEXT("Flush()"));
}

void AWPLoggerOverview::ListSessions()
{
	if (!CheckLogger())
	{
		return;
	}

	// The names start with the date, so the last one is the current session.
	TArray<FString> Sessions = Logger->GetSessions();
	Sessions.Sort();
	LastSession = Sessions.IsEmpty() ? FString() : Sessions.Last();
	AddMessage(FString::Printf(TEXT("GetSessions  →  %d sessions"), Sessions.Num()));
}

void AWPLoggerOverview::ReadLastSession()
{
	if (!CheckLogger())
	{
		return;
	}

	if (LastSession.IsEmpty())
	{
		AddMessage(TEXT("Get the sessions first"));
		return;
	}

	// A session has the messages of the whole game, also the ones of the engine.
	TArray<FWPLogMessage> Messages = Logger->GetSession(LastSession);
	const int32 NumMessages = Messages.Num();
	Messages.RemoveAll([](const FWPLogMessage& Message) { return Message.Category != DoorCategory; });
	AddMessage(FString::Printf(TEXT("GetSession  →  %d messages, %d of LogWPDoor"), NumMessages, Messages.Num()));
	for (int32 Index = FMath::Max(Messages.Num() - 6, 0); Index < Messages.Num(); ++Index)
	{
		AddMessage(FString::Printf(TEXT("   %s: %s"), *StaticEnum<EWPLogLevel>()->GetNameStringByValue(static_cast<int64>(Messages[Index].Level)), *Messages[Index].Message));
	}
}

bool AWPLoggerOverview::CheckLogger()
{
	if (Logger.IsValid())
	{
		return true;
	}

	if (!Alert && AlertClass)
	{
		Alert = CreateWidget<UWPLogViewerWidget>(GetWorld()->GetFirstPlayerController(), AlertClass);
		Alert->AddToViewport(1);
	}
	if (Alert)
	{
		Alert->Open();
	}
	return false;
}

void AWPLoggerOverview::ShowStacks()
{
	for (const FWPLoggerStack& Stack : Stacks)
	{
		const int32 Count = Counts.FindRef(Stack.Level);
		for (int32 Index = 0; Index < Stack.Boxes.Num(); ++Index)
		{
			Stack.Boxes[Index]->SetActorHiddenInGame(Index >= Count);
		}
	}
}
