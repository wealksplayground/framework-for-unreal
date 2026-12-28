# Settings

The language of the player, and the page of options of the framework in the settings of the project.

**Use it** to let the player choose the language in a menu.

**Do not use it** to translate: the texts are translated with the tools of the engine, in **Tools > Localization
Dashboard**. This module only says which language the game is shown in.

---

## Options of the project

In **Project Settings > Wealk's Playground > WP Project**:

| Property | By default | What it does |
|---|---|---|
| `DefaultLanguage` | English | What `GetLanguage` returns when the game is in a language that is not in the list below |
| `IncludedLanguages` | None | The languages of your game, for your menu |
| `bEnableLogger`, `MinimumLogLevel`, `MaxSessions` | | Those of the [Logger](Logger.md) |

They are saved in `Config/DefaultGame.ini` and the game does not change them. In C++ they are read with
`GetDefault<UWPProjectSettings>()`.

---

## Language of the player

| Function | What it does |
|---|---|
| `SetLanguage` | Shows the game in that language and saves the choice. It returns `false` if it could not |
| `GetLanguage` | The language in which the game is shown |

The languages are Spanish, English, French, German, Italian, Russian, Portuguese, Japanese, Simplified and Traditional
Chinese, Korean, Polish, Arabic and Catalan, which is called `Catalonian`.

- The next time that the game starts, the engine goes back to the saved language **only if the game is translated into it**.
- In the editor, the choice is not saved, and it also changes the language of the editor until you close it.

---

## Example: a menu to choose the language

### In Blueprint

In a Widget Blueprint with a button for each language:

1. Add the event **On Clicked** of the button.
2. Add **Set Language** and choose the language.

The texts of the type **Text** that are translated change by themselves.

### In C++

```cpp
// LanguageMenu.h
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Settings/WPLanguage.h"
#include "LanguageMenu.generated.h"

/** Goes through the languages of the game. */
UCLASS()
class ULanguageMenu : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Shows the game in the next of the languages of the project, and returns the one in use. */
	UFUNCTION(BlueprintCallable, Category = "Language Menu")
	static EWPLanguage UseNextLanguage();
};
```

```cpp
// LanguageMenu.cpp
#include "LanguageMenu.h"
#include "Settings/WPLanguageLibrary.h"
#include "Settings/WPProjectSettings.h"

EWPLanguage ULanguageMenu::UseNextLanguage()
{
	const TArray<EWPLanguage>& Languages = GetDefault<UWPProjectSettings>()->IncludedLanguages;
	if (!Languages.IsEmpty())
	{
		const int32 Current = Languages.Find(UWPLanguageLibrary::GetLanguage());
		UWPLanguageLibrary::SetLanguage(Languages[(Current + 1) % Languages.Num()]);
	}

	return UWPLanguageLibrary::GetLanguage();
}
```

It goes through the **Included Languages** of the project, so choose them first.
