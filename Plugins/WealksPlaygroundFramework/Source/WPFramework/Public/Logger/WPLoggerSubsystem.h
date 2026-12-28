// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Logger/WPLogLevel.h"
#include "Logger/WPLogMessage.h"
#include "WPLoggerSubsystem.generated.h"

/**
 * Captures engine logs into reviewable, persistent sessions. Disabled by default:
 * enable it in Project Settings (UWPProjectSettings::bEnableLogger).
 *
 * On Initialize it hooks a private FOutputDevice into GLog; every routed message
 * is filtered by MinimumLogLevel (read from UWPProjectSettings) and buffered as
 * an FWPLogMessage. The buffer auto-flushes to disk once it grows past a
 * configurable size and on a crash. Each session is a JSON Lines file (one
 * message per line) under Saved/WPLogger, so flushing only appends to it.
 *
 * This subsystem does NOT expose logging helpers: emit logs with UE_LOG(LogWP,
 * ...) in C++ or Print String in Blueprint. Its job is to capture, filter,
 * persist and read those sessions back.
 */
UCLASS()
class WPFRAMEWORK_API UWPLoggerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** The subsystem only exists when the logger is enabled in Project Settings. */
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

	/** Registers the output device and starts a new persistent session. */
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Unregisters the output device, flushes the buffer and releases it. */
	virtual void Deinitialize() override;

	/** Writes any buffered messages to the current session file immediately. */
	UFUNCTION(BlueprintCallable, Category = "WP|Logger")
	void Flush();

	/** Returns the session hashes currently persisted under Saved/WPLogger. */
	UFUNCTION(BlueprintCallable, Category = "WP|Logger")
	TArray<FString> GetSessions() const;

	/** Reads back every message persisted for the given session hash. */
	UFUNCTION(BlueprintCallable, Category = "WP|Logger")
	TArray<FWPLogMessage> GetSession(const FString& SessionHash) const;

private:
	friend class FWPLogOutputDevice;

	// Entry point used by the output device; may run on any thread, so it only
	// touches thread-safe state (the guarded buffer and disk writes).
	void CaptureMessage(const TCHAR* Message, ELogVerbosity::Type Verbosity, const FName& MessageCategory);

	void WriteMessagesToDisk(const TArray<FWPLogMessage>& Messages);

	// Persists the pending buffer plus the engine's error text when the process crashes.
	void HandleSystemError();

	// Deletes the oldest sessions so that the new one fits in the configured limit.
	void DeleteOldSessions() const;

	FString GetLoggerDirectory() const;
	FString GetSessionFilePath(const FString& InSessionHash) const;

	// Held as the base type so the concrete device stays private to the .cpp;
	// FOutputDevice's virtual destructor guarantees correct cleanup.
	TSharedPtr<FOutputDevice> OutputDevice;

	// Guards Buffer against concurrent Serialize calls from multiple threads.
	FCriticalSection BufferLock;
	TArray<FWPLogMessage> Buffer;

	// Serializes the appends so concurrent flushes cannot interleave their lines.
	FCriticalSection FileLock;

	FDelegateHandle SystemErrorHandle;

	FString CurrentSessionHash;
	EWPLogLevel MinimumLogLevel = EWPLogLevel::Log;

	// Buffered messages before an automatic flush.
	int32 MaxBufferedMessages = 256;
};
