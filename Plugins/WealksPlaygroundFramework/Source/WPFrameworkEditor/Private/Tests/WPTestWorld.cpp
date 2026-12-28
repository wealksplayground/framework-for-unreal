// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Tests/WPTestWorld.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Character/WPCharacterBase.h"
#include "Components/SceneComponent.h"
#include "Engine/Engine.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PlayerController.h"
#include "InputKeyEventArgs.h"
#include "Settings/WPProjectSettings.h"
#include "UObject/PropertyPortFlags.h"

FGameplayTag MakeWPTestTag(const TCHAR* Name)
{
	// Read as serialized data, which keeps the tags that are not registered.
	FGameplayTag Tag;
	Tag.FromExportString(FString::Printf(TEXT("(TagName=\"%s\")"), Name), PPF_SerializedAsImportText);
	return Tag;
}

FWPTestWorld::FWPTestWorld(bool bEnableLogger)
{
	// The subsystems are created with the world, so the setting is only needed here.
	TGuardValue<bool> LoggerGuard(GetMutableDefault<UWPProjectSettings>()->bEnableLogger, bEnableLogger);

	Wrapper.CreateTestWorld(EWorldType::Game);
	Wrapper.BeginPlayInTestWorld();
}

FWPTestWorld::~FWPTestWorld()
{
	if (ULocalPlayer* Player = Controller != nullptr ? Controller->GetLocalPlayer() : nullptr)
	{
		Player->PlayerRemoved();
	}
}

void FWPTestWorld::Tick(float DeltaTime, int32 Frames)
{
	for (int32 Frame = 0; Frame < Frames; ++Frame)
	{
		Wrapper.TickTestWorld(DeltaTime);
	}
}

AActor* FWPTestWorld::Spawn(UClass* ActorClass, const FTransform& Transform)
{
	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AActor* Actor = GetWorld()->SpawnActor<AActor>(ActorClass, Transform, SpawnParameters);
	if (Actor != nullptr && Actor->GetRootComponent() == nullptr)
	{
		// A plain AActor has no transform until it gets a root.
		USceneComponent* Root = NewObject<USceneComponent>(Actor);
		Actor->SetRootComponent(Root);
		Root->RegisterComponent();
		Actor->SetActorTransform(Transform);
	}

	return Actor;
}

bool FWPTestWorld::PossessCharacter(const TCHAR* Variant)
{
	const FString ClassPath = FString::Printf(TEXT("/WealksPlaygroundFramework/Blueprints/BP_WPCharacter_%s.BP_WPCharacter_%s_C"), Variant, Variant);
	UClass* CharacterClass = LoadObject<UClass>(nullptr, *ClassPath);
	if (CharacterClass == nullptr)
	{
		return false;
	}

	Character = Cast<AWPCharacterBase>(Spawn(CharacterClass));
	if (Character == nullptr)
	{
		return false;
	}

	ULocalPlayer* Player = NewObject<ULocalPlayer>(GEngine);
	Player->PlayerAdded(nullptr, FPlatformUserId::CreateFromInternalId(0));

	Controller = Spawn<APlayerController>();
	Controller->SetPlayer(Player);
	Controller->Possess(Character);

	// Without this, the mappings would not be active until a later frame.
	FModifyContextOptions Options;
	Options.bForceImmediately = true;
	ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(Player)->RequestRebuildControlMappings(Options);

	Tick();
	return true;
}

void FWPTestWorld::SendKey(const FKey& Key, EInputEvent Event, float Amount)
{
	Controller->InputKey(FInputKeyEventArgs::CreateSimulated(Key, Event, Amount));
}

#endif
