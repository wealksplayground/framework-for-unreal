# Logger

Saves the log of the game in a file for each session, and reads those files from the game itself.

**Use it** to see what happened in the computer of somebody who tests your game, or to show the log inside the game.

**Do not use it** to write messages: that is still done with `UE_LOG` or **Print String**. This module only collects them.
It does not send anything over the internet either.

---

## How it works

It is **off by default**. Switch it on in **Project Settings > Wealk's Playground > WP Project**:

| Property | By default | What it does |
|---|---|---|
| `bEnableLogger` | No | Switches the module on. When it is off, `UWPLoggerSubsystem` does not exist |
| `MinimumLogLevel` | Log | Ignores the messages below this level |
| `MaxSessions` | 20 | How many files are kept. The oldest ones are deleted when a session starts |

From then on, each session of the game has its file in `Saved/WPLogger`, with one message in JSON on each line. The
messages are written in groups, when the game closes, and also if it crashes.

| Function | What it does |
|---|---|
| `GetSessions` | The names of the saved sessions. They start with the date, so if you sort them the last one is the newest |
| `GetSession` | The messages of a session: `Message`, `Level`, `Category` and `Timestamp` |
| `Flush` | Writes now the messages that are still in memory |

The levels are those of the engine with other names: `Verbose` in Unreal is **Debug** here, `VeryVerbose` is **Verbose**,
and `Display` is **Log**.

> In a game packaged in **Shipping**, the engine removes almost all the messages, so there is almost nothing to save. The
> exception is a game that is compiled with `bUseLoggingInShipping`.

---

## Example: show the errors of this session

### In Blueprint

1. Add **Get WPLoggerSubsystem** and, from it, the **Is Valid** that has two outputs. If it is not valid, the module is off.
2. From **Is Valid**, add **Flush** of the subsystem.
3. Add **Get Sessions** and promote its **Return Value** to a variable called `Sessions`.
4. Add **Sort String Array** with `Sessions` in **Target Array**.
5. Add **Get Session**. Its **Session Hash** is the last one: from `Sessions`, **Get (a copy)** with its **Last Index**.
6. Add a **For Each Loop** with the **Return Value**. From **Array Element**, add **Break WPLogMessage**.
7. In **Loop Body**, add a **Branch** with **Level** equal to **Error**, and in **True**, **Print String** with **Message**.

### In C++

```cpp
// SessionReport.h
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Logger/WPLogMessage.h"
#include "SessionReport.generated.h"

/** Reads the log of the game from the game itself. */
UCLASS()
class USessionReport : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Returns the errors of this session, or nothing if the logger is off. */
	UFUNCTION(BlueprintCallable, Category = "Session Report", meta = (WorldContext = "WorldContextObject"))
	static TArray<FWPLogMessage> GetErrors(const UObject* WorldContextObject);
};
```

```cpp
// SessionReport.cpp
#include "SessionReport.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Logger/WPLoggerSubsystem.h"

TArray<FWPLogMessage> USessionReport::GetErrors(const UObject* WorldContextObject)
{
	TArray<FWPLogMessage> Errors;

	UWPLoggerSubsystem* Logger = UGameplayStatics::GetGameInstance(WorldContextObject)->GetSubsystem<UWPLoggerSubsystem>();
	if (Logger == nullptr)
	{
		return Errors;
	}

	// The newest messages may still be in memory.
	Logger->Flush();
	TArray<FString> Sessions = Logger->GetSessions();
	Sessions.Sort();

	if (!Sessions.IsEmpty())
	{
		Errors = Logger->GetSession(Sessions.Last());
		Errors.RemoveAll([](const FWPLogMessage& Message) { return Message.Level < EWPLogLevel::Error; });
	}
	return Errors;
}
```

To write messages in the category of the framework from your code, include `WPFramework.h` and use
`UE_LOG(LogWP, Warning, TEXT("..."))`. Your own categories are saved too.
