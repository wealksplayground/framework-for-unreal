// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Engine/EngineBaseTypes.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameplayTagContainer.h"
#include "InputCoreTypes.h"
#include "Misc/AutomationTest.h"
#include "Tests/AutomationCommon.h"

#if WITH_DEV_AUTOMATION_TESTS

class AActor;
class APlayerController;
class AWPCharacterBase;

/** The tests are named "WP.<Module>.<Case>" and run in the editor, where this module exists. */
inline constexpr EAutomationTestFlags WPTestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

/** Names of the four character Blueprints of the plugin. */
inline const TCHAR* const WPCharacterVariants[] = { TEXT("FirstPerson"), TEXT("ThirdPerson"), TEXT("Shoulder"), TEXT("TopDown") };

/** Tag for the tests. It is not registered, so it never shows in the tag lists of the editor. */
FGameplayTag MakeWPTestTag(const TCHAR* Name);

/** Game world of its own, with play already begun. It is destroyed at the end of its scope. */
class FWPTestWorld
{
public:
	// The logger stays off by default, so that the tests do not add or delete sessions of the project.
	explicit FWPTestWorld(bool bEnableLogger = false);
	~FWPTestWorld();

	UWorld* GetWorld() const { return Wrapper.GetTestWorld(); }
	APlayerController* GetController() const { return Controller; }
	AWPCharacterBase* GetCharacter() const { return Character; }

	template <typename SubsystemType>
	SubsystemType* GetGameInstanceSubsystem() const
	{
		return GetWorld()->GetGameInstance()->GetSubsystem<SubsystemType>();
	}

	void Tick(float DeltaTime = 1.0f / 60.0f, int32 Frames = 1);

	AActor* Spawn(UClass* ActorClass, const FTransform& Transform = FTransform::Identity);

	template <typename ActorType>
	ActorType* Spawn(const FTransform& Transform = FTransform::Identity)
	{
		return CastChecked<ActorType>(Spawn(ActorType::StaticClass(), Transform));
	}

	// Spawns a character Blueprint of the plugin and possesses it with a local player.
	bool PossessCharacter(const TCHAR* Variant);

	// Sends a key to the player, as the viewport does.
	void SendKey(const FKey& Key, EInputEvent Event, float Amount = 1.0f);

private:
	FTestWorldWrapper Wrapper;
	APlayerController* Controller = nullptr;
	AWPCharacterBase* Character = nullptr;
};

#endif
