// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Blackboard/WPBlackboardOverview.h"
#include "Blackboard/WPBlackboardSubsystem.h"
#include "Engine/GameInstance.h"
#include "NativeGameplayTags.h"
#include "Shared/WPSampleLabel.h"

UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_Coins, "Samples.Blackboard.Coins");
UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_Note, "Samples.Blackboard.Note");
UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_Destination, "Samples.Blackboard.Destination");

namespace
{
	FString VectorToString(const FVector& Vector)
	{
		return FString::Printf(TEXT("(%.0f, %.0f, %.0f)"), Vector.X, Vector.Y, Vector.Z);
	}
}

void AWPBlackboardOverview::BeginPlay()
{
	Super::BeginPlay();

	Blackboard = GetGameInstance()->GetSubsystem<UWPBlackboardSubsystem>();
	Blackboard->OnValueChanged.AddDynamic(this, &AWPBlackboardOverview::HandleValueChanged);

	DroneBase = Drone ? Drone->GetActorLocation() : FVector::ZeroVector;
	ShowValue(TAG_Coins);
	ShowValue(TAG_Note);
	ShowValue(TAG_Destination);
}

void AWPBlackboardOverview::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// The blackboard lives as long as the game instance, so the sample leaves it as it was.
	Blackboard->OnValueChanged.RemoveDynamic(this, &AWPBlackboardOverview::HandleValueChanged);
	for (const FGameplayTag& Key : { TAG_Coins.GetTag(), TAG_Note.GetTag(), TAG_Destination.GetTag() })
	{
		Blackboard->Remove(Key);
	}
	Super::EndPlay(EndPlayReason);
}

void AWPBlackboardOverview::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (Drone)
	{
		Drone->SetActorLocation(FMath::VInterpConstantTo(Drone->GetActorLocation(), DroneTarget, DeltaSeconds, DroneSpeed));
	}
}

void AWPBlackboardOverview::BuildControls(UWPSampleOverviewWidget& Controls)
{
	const auto AddKey = [this, &Controls](const FText& KeyTitle, const FText& Type, FGameplayTag Key, void (AWPBlackboardOverview::*Set)(), void (AWPBlackboardOverview::*Get)())
	{
		Controls.AddGroup(FText::Format(INVTEXT("{0} · {1}"), KeyTitle, Type));
		Controls.AddButton(FText::Format(INVTEXT("Set{0}"), Type), FSimpleDelegate::CreateUObject(this, Set));
		Controls.AddButton(FText::Format(INVTEXT("TryGet{0}"), Type), FSimpleDelegate::CreateUObject(this, Get));
		Controls.AddRow();
		Controls.AddButton(INVTEXT("Contains"), FSimpleDelegate::CreateUObject(this, &AWPBlackboardOverview::ContainsKey, Key));
		Controls.AddButton(INVTEXT("Remove"), FSimpleDelegate::CreateUObject(this, &AWPBlackboardOverview::RemoveKey, Key));
	};

	AddKey(INVTEXT("Coins"), INVTEXT("Int"), TAG_Coins, &AWPBlackboardOverview::SetCoins, &AWPBlackboardOverview::GetCoins);
	AddKey(INVTEXT("Note"), INVTEXT("Name"), TAG_Note, &AWPBlackboardOverview::SetNote, &AWPBlackboardOverview::GetNote);
	AddKey(INVTEXT("Destination"), INVTEXT("Vector"), TAG_Destination, &AWPBlackboardOverview::SetDestination, &AWPBlackboardOverview::GetDestination);

	Controls.AddGroup(INVTEXT("Everything"));
	Controls.AddButton(INVTEXT("Clear"), FSimpleDelegate::CreateUObject(this, &AWPBlackboardOverview::ClearAll), EWPSampleButtonStyle::Primary);
}

FString AWPBlackboardOverview::GetState() const
{
	int32 Amount = 0;
	FName Note;
	FVector Destination;
	const bool bHasCoins = Blackboard->TryGetInt(TAG_Coins, Amount);
	const bool bHasNote = Blackboard->TryGetName(TAG_Note, Note);
	const bool bHasDestination = Blackboard->TryGetVector(TAG_Destination, Destination);

	return FString::Printf(TEXT("Coins: %s\nNote: %s\nDestination: %s"),
		bHasCoins ? *LexToString(Amount) : TEXT("empty"),
		bHasNote ? *Note.ToString() : TEXT("empty"),
		bHasDestination ? *VectorToString(Destination) : TEXT("empty"));
}

void AWPBlackboardOverview::SetCoins()
{
	int32 Amount = 0;
	Blackboard->TryGetInt(TAG_Coins, Amount);
	Amount = Amount % Coins.Num() + 1;
	AddMessage(FString::Printf(TEXT("SetInt(Coins, %d)"), Amount));
	Blackboard->SetInt(TAG_Coins, Amount);
}

void AWPBlackboardOverview::GetCoins()
{
	int32 Amount = 0;
	const bool bFound = Blackboard->TryGetInt(TAG_Coins, Amount);
	AddMessage(FString::Printf(TEXT("TryGetInt(Coins, %d)"), Amount), bFound);
}

void AWPBlackboardOverview::SetNote()
{
	FName Note;
	Blackboard->TryGetName(TAG_Note, Note);
	Note = Note == TEXT("Hello") ? TEXT("Goodbye") : TEXT("Hello");
	AddMessage(FString::Printf(TEXT("SetName(Note, %s)"), *Note.ToString()));
	Blackboard->SetName(TAG_Note, Note);
}

void AWPBlackboardOverview::GetNote()
{
	FName Note;
	const bool bFound = Blackboard->TryGetName(TAG_Note, Note);
	AddMessage(FString::Printf(TEXT("TryGetName(Note, %s)"), *Note.ToString()), bFound);
}

void AWPBlackboardOverview::SetDestination()
{
	const FVector Destination = GetActorTransform().TransformPosition(Destinations[NextDestination]);
	NextDestination = (NextDestination + 1) % Destinations.Num();
	AddMessage(FString::Printf(TEXT("SetVector(Destination, %s)"), *VectorToString(Destination)));
	Blackboard->SetVector(TAG_Destination, Destination);
}

void AWPBlackboardOverview::GetDestination()
{
	FVector Destination;
	const bool bFound = Blackboard->TryGetVector(TAG_Destination, Destination);
	AddMessage(FString::Printf(TEXT("TryGetVector(Destination, %s)"), *VectorToString(Destination)), bFound);
}

void AWPBlackboardOverview::ContainsKey(FGameplayTag Key)
{
	AddMessage(FString::Printf(TEXT("Contains(%s)"), *Key.GetTagLeafName().ToString()), Blackboard->Contains(Key));
}

void AWPBlackboardOverview::RemoveKey(FGameplayTag Key)
{
	const bool bRemoved = Blackboard->Remove(Key);
	AddMessage(FString::Printf(TEXT("Remove(%s)"), *Key.GetTagLeafName().ToString()), bRemoved);
}

void AWPBlackboardOverview::ClearAll()
{
	AddMessage(TEXT("Clear()"));
	Blackboard->Clear();
}

void AWPBlackboardOverview::HandleValueChanged(FGameplayTag Key)
{
	AddMessage(FString::Printf(TEXT("OnValueChanged(%s)"), *Key.GetTagLeafName().ToString()));
	ShowValue(Key);
}

void AWPBlackboardOverview::ShowValue(FGameplayTag Key)
{
	if (Key == TAG_Coins)
	{
		int32 Amount = 0;
		Blackboard->TryGetInt(TAG_Coins, Amount);
		for (int32 Index = 0; Index < Coins.Num(); ++Index)
		{
			Coins[Index]->SetActorHiddenInGame(Index >= Amount);
		}
	}
	else if (Key == TAG_Note)
	{
		FName Note;
		const bool bFound = Blackboard->TryGetName(TAG_Note, Note);
		NoteLabel->SetText(bFound ? FText::FromName(Note) : FText::GetEmpty());
	}
	else if (Key == TAG_Destination)
	{
		if (!Blackboard->TryGetVector(TAG_Destination, DroneTarget))
		{
			DroneTarget = DroneBase;
		}
	}
}
