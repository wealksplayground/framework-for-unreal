// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Logger/WPLoggerSubsystem.h"

#include "HAL/FileManager.h"
#include "JsonObjectConverter.h"
#include "Misc/CoreDelegates.h"
#include "Misc/DateTime.h"
#include "Misc/FileHelper.h"
#include "Misc/Guid.h"
#include "Misc/Paths.h"
#include "Misc/ScopeExit.h"
#include "Misc/ScopeLock.h"
#include "Settings/WPProjectSettings.h"
#include "WPFramework.h"

namespace
{
	/**
	 * Maps an engine verbosity onto the studio severity. Display and Log both
	 * collapse to Log (both are informational), so the default minimum level of
	 * Log captures ordinary UE_LOG output while Verbose/VeryVerbose stay below it.
	 */
	EWPLogLevel VerbosityToLogLevel(ELogVerbosity::Type Verbosity)
	{
		switch (Verbosity & ELogVerbosity::VerbosityMask)
		{
		case ELogVerbosity::Fatal:       return EWPLogLevel::Fatal;
		case ELogVerbosity::Error:       return EWPLogLevel::Error;
		case ELogVerbosity::Warning:     return EWPLogLevel::Warning;
		case ELogVerbosity::Display:     return EWPLogLevel::Log;
		case ELogVerbosity::Log:         return EWPLogLevel::Log;
		case ELogVerbosity::Verbose:     return EWPLogLevel::Debug;
		case ELogVerbosity::VeryVerbose: return EWPLogLevel::Verbose;
		default:                         return EWPLogLevel::None;
		}
	}

	// Per-thread guard: file and JSON IO during a flush can themselves log, which
	// GLog routes straight back into our device on the same thread. Dropping those
	// nested messages is what prevents infinite recursion.
	thread_local bool GbInWPLoggerCapture = false;
}

/**
 * Private output device that forwards every routed message to the owning
 * subsystem. Declared thread-safe because GLog dispatches from any thread; the
 * subsystem guards its own buffer, so no extra engine-side lock is needed.
 */
class FWPLogOutputDevice : public FOutputDevice
{
public:
	explicit FWPLogOutputDevice(UWPLoggerSubsystem* InOwner)
		: Owner(InOwner)
	{
	}

	virtual void Serialize(const TCHAR* Message, ELogVerbosity::Type Verbosity, const FName& Category) override
	{
		if (Owner != nullptr)
		{
			Owner->CaptureMessage(Message, Verbosity, Category);
		}
	}

	virtual bool CanBeUsedOnMultipleThreads() const override
	{
		return true;
	}

	virtual bool CanBeUsedOnAnyThread() const override
	{
		return true;
	}

private:
	// Owned by the subsystem, which removes this device from GLog before being
	// destroyed, so the pointer is valid for every Serialize call.
	UWPLoggerSubsystem* Owner;
};

bool UWPLoggerSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	return GetDefault<UWPProjectSettings>()->bEnableLogger && Super::ShouldCreateSubsystem(Outer);
}

void UWPLoggerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	MinimumLogLevel = GetDefault<UWPProjectSettings>()->MinimumLogLevel;
	DeleteOldSessions();

	// Session id = capture date + short guid, so parallel runs never collide.
	const FString Date = FDateTime::Now().ToString(TEXT("%Y%m%d-%H%M%S"));
	const FString ShortGuid = FGuid::NewGuid().ToString(EGuidFormats::Digits).Left(8);
	CurrentSessionHash = FString::Printf(TEXT("%s_%s"), *Date, *ShortGuid);

	OutputDevice = MakeShared<FWPLogOutputDevice>(this);
	if (GLog != nullptr)
	{
		GLog->AddOutputDevice(OutputDevice.Get());
	}

	SystemErrorHandle = FCoreDelegates::OnHandleSystemError.AddUObject(this, &UWPLoggerSubsystem::HandleSystemError);
}

void UWPLoggerSubsystem::Deinitialize()
{
	FCoreDelegates::OnHandleSystemError.Remove(SystemErrorHandle);

	// Remove the device first so no new messages arrive, then persist whatever is
	// still buffered before releasing it.
	if (GLog != nullptr && OutputDevice.IsValid())
	{
		GLog->RemoveOutputDevice(OutputDevice.Get());
	}

	Flush();
	OutputDevice.Reset();

	Super::Deinitialize();
}

void UWPLoggerSubsystem::Flush()
{
	TArray<FWPLogMessage> PendingFlush;
	{
		FScopeLock Lock(&BufferLock);
		PendingFlush = MoveTemp(Buffer);
		Buffer.Reset();
	}

	WriteMessagesToDisk(PendingFlush);
}

TArray<FString> UWPLoggerSubsystem::GetSessions() const
{
	const FString Directory = GetLoggerDirectory();

	TArray<FString> Files;
	IFileManager::Get().FindFiles(Files, *(Directory / TEXT("*.jsonl")), true, false);

	TArray<FString> Sessions;
	Sessions.Reserve(Files.Num());
	for (const FString& File : Files)
	{
		Sessions.Add(FPaths::GetBaseFilename(File));
	}

	return Sessions;
}

TArray<FWPLogMessage> UWPLoggerSubsystem::GetSession(const FString& SessionHash) const
{
	TArray<FString> Lines;
	FFileHelper::LoadFileToStringArray(Lines, *GetSessionFilePath(SessionHash));

	TArray<FWPLogMessage> Messages;
	Messages.Reserve(Lines.Num());
	for (const FString& Line : Lines)
	{
		// A crash can truncate the last line; skip whatever does not parse.
		FWPLogMessage Message;
		if (!Line.IsEmpty() && FJsonObjectConverter::JsonObjectStringToUStruct(Line, &Message))
		{
			Messages.Add(MoveTemp(Message));
		}
	}

	return Messages;
}

void UWPLoggerSubsystem::CaptureMessage(const TCHAR* Message, ELogVerbosity::Type Verbosity, const FName& MessageCategory)
{
	// Nested message emitted by our own flush IO on this thread: ignore it.
	if (GbInWPLoggerCapture)
	{
		return;
	}

	const EWPLogLevel Level = VerbosityToLogLevel(Verbosity);
	if (Level == EWPLogLevel::None || static_cast<uint8>(Level) < static_cast<uint8>(MinimumLogLevel))
	{
		return;
	}

	FWPLogMessage Entry;
	Entry.Message = Message;
	Entry.Level = Level;
	Entry.Category = MessageCategory.ToString();
	Entry.Timestamp = FDateTime::Now();

	TArray<FWPLogMessage> PendingFlush;
	{
		FScopeLock Lock(&BufferLock);
		Buffer.Add(MoveTemp(Entry));

		// Auto-flush once the buffer is full. Swap it out under the lock and write
		// outside it.
		if (Buffer.Num() >= MaxBufferedMessages)
		{
			PendingFlush = MoveTemp(Buffer);
			Buffer.Reset();
		}
	}

	WriteMessagesToDisk(PendingFlush);
}

void UWPLoggerSubsystem::WriteMessagesToDisk(const TArray<FWPLogMessage>& Messages)
{
	if (Messages.Num() == 0)
	{
		return;
	}

	// Guard the whole disk cycle: file/JSON IO below may log, and that must not
	// re-enter capture on this thread (see CaptureMessage).
	GbInWPLoggerCapture = true;
	ON_SCOPE_EXIT { GbInWPLoggerCapture = false; };

	FString Lines;
	for (const FWPLogMessage& Message : Messages)
	{
		FString Line;
		if (FJsonObjectConverter::UStructToJsonObjectString(Message, Line, 0, 0, 0, nullptr, false))
		{
			Lines += Line + TEXT("\n");
		}
	}

	FScopeLock FileScope(&FileLock);
	FFileHelper::SaveStringToFile(Lines, *GetSessionFilePath(CurrentSessionHash), FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM, &IFileManager::Get(), FILEWRITE_Append | FILEWRITE_AllowRead);
}

void UWPLoggerSubsystem::HandleSystemError()
{
	TArray<FWPLogMessage> PendingFlush;

	// Never wait here: the thread holding the lock may be the one that crashed.
	if (BufferLock.TryLock())
	{
		PendingFlush = MoveTemp(Buffer);
		Buffer.Reset();
		BufferLock.Unlock();
	}

	// GLog does not route the fatal message to this device, so take it from the engine.
	if (GErrorHist[0] != TEXT('\0'))
	{
		FWPLogMessage& Entry = PendingFlush.AddDefaulted_GetRef();
		Entry.Message = GErrorHist;
		Entry.Level = EWPLogLevel::Fatal;
		// Written out because LogWP has no name to read in Shipping, where logging is compiled out.
		Entry.Category = TEXT("LogWP");
		Entry.Timestamp = FDateTime::Now();
	}

	WriteMessagesToDisk(PendingFlush);
}

void UWPLoggerSubsystem::DeleteOldSessions() const
{
	// The names start with the date, so sorting them puts the oldest first.
	TArray<FString> Sessions = GetSessions();
	Sessions.Sort();

	const int32 SessionsToKeep = FMath::Max(GetDefault<UWPProjectSettings>()->MaxSessions, 1) - 1;
	for (int32 Index = 0; Index < Sessions.Num() - SessionsToKeep; ++Index)
	{
		IFileManager::Get().Delete(*GetSessionFilePath(Sessions[Index]));
	}
}

FString UWPLoggerSubsystem::GetLoggerDirectory() const
{
	return FPaths::ProjectSavedDir() / TEXT("WPLogger");
}

FString UWPLoggerSubsystem::GetSessionFilePath(const FString& InSessionHash) const
{
	return GetLoggerDirectory() / (InSessionHash + TEXT(".jsonl"));
}
