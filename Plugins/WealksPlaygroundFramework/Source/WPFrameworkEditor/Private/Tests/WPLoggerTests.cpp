// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Tests/WPTestWorld.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "HAL/FileManager.h"
#include "Logger/WPLoggerSubsystem.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Misc/ScopeExit.h"
#include "Settings/WPProjectSettings.h"
#include "WPFramework.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPLoggerDisabledTest, "WP.Logger.Disabled", WPTestFlags)
bool FWPLoggerDisabledTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	TestNull(TEXT("The subsystem does not exist when the logger is off"), TestWorld.GetGameInstanceSubsystem<UWPLoggerSubsystem>());

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPLoggerSessionsTest, "WP.Logger.SessionLimit", WPTestFlags)
bool FWPLoggerSessionsTest::RunTest(const FString& Parameters)
{
	const FString Directory = FPaths::ProjectSavedDir() / TEXT("WPLogger");
	const FString NotesFile = Directory / TEXT("WPTest.txt");

	TArray<FString> ProjectSessions;
	IFileManager::Get().FindFiles(ProjectSessions, *(Directory / TEXT("*.jsonl")), true, false);

	// Older than any session of the project, which is therefore never the one deleted.
	TArray<FString> OldSessions;
	for (int32 Index = 1; Index <= 4; ++Index)
	{
		OldSessions.Add(FString::Printf(TEXT("00000000-00000%d_WPTest"), Index));
		FFileHelper::SaveStringToFile(TEXT("{}\n"), *(Directory / OldSessions.Last() + TEXT(".jsonl")));
	}
	FFileHelper::SaveStringToFile(TEXT("Not a session"), *NotesFile);

	FString NewSession;
	ON_SCOPE_EXIT
	{
		for (const FString& Session : OldSessions)
		{
			IFileManager::Get().Delete(*(Directory / Session + TEXT(".jsonl")));
		}
		if (!NewSession.IsEmpty())
		{
			IFileManager::Get().Delete(*(Directory / NewSession + TEXT(".jsonl")));
		}
		IFileManager::Get().Delete(*NotesFile);
		// Only goes away when the project had no sessions, because it has to be empty.
		IFileManager::Get().DeleteDirectory(*Directory);
	};

	TGuardValue<int32> LimitGuard(GetMutableDefault<UWPProjectSettings>()->MaxSessions, ProjectSessions.Num() + 3);
	{
		FWPTestWorld TestWorld(true);
		UWPLoggerSubsystem* Logger = TestWorld.GetGameInstanceSubsystem<UWPLoggerSubsystem>();
		if (!TestNotNull(TEXT("The subsystem exists when the logger is on"), Logger))
		{
			return false;
		}

		UE_LOG(LogWP, Display, TEXT("Line of the logger test"));
		GLog->FlushThreadedLogs();
		Logger->Flush();

		const TArray<FString> Sessions = Logger->GetSessions();
		for (const FString& Session : Sessions)
		{
			if (!OldSessions.Contains(Session) && !ProjectSessions.Contains(Session + TEXT(".jsonl")))
			{
				NewSession = Session;
			}
		}

		TestEqual(TEXT("The limit counts the new session"), Sessions.Num(), ProjectSessions.Num() + 3);
		TestFalse(TEXT("The oldest ones are deleted"), Sessions.Contains(OldSessions[0]) || Sessions.Contains(OldSessions[1]));
		TestTrue(TEXT("The next ones are kept"), Sessions.Contains(OldSessions[2]) && Sessions.Contains(OldSessions[3]));
		TestTrue(TEXT("Files that are not sessions are kept"), FPaths::FileExists(NotesFile));
		TestTrue(TEXT("The new session has the line"), Logger->GetSession(NewSession).ContainsByPredicate([](const FWPLogMessage& Entry)
		{
			return Entry.Message.Contains(TEXT("Line of the logger test"));
		}));
	}

	return true;
}

#endif
