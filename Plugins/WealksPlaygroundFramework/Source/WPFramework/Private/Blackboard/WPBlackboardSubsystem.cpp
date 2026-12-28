// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Blackboard/WPBlackboardSubsystem.h"

#include "WPFramework.h"

void UWPBlackboardSubsystem::Deinitialize()
{
	Values.Empty();
	OnValueChanged.Clear();

	Super::Deinitialize();
}

// --- Setters -------------------------------------------------------------

void UWPBlackboardSubsystem::SetBool(FGameplayTag Key, bool Value)
{
	FWPBlackboardValue NewValue;
	NewValue.Type = EWPBlackboardValueType::Bool;
	NewValue.BoolValue = Value;
	SetValue(Key, NewValue);
}

void UWPBlackboardSubsystem::SetInt(FGameplayTag Key, int32 Value)
{
	FWPBlackboardValue NewValue;
	NewValue.Type = EWPBlackboardValueType::Int;
	NewValue.IntValue = Value;
	SetValue(Key, NewValue);
}

void UWPBlackboardSubsystem::SetFloat(FGameplayTag Key, float Value)
{
	FWPBlackboardValue NewValue;
	NewValue.Type = EWPBlackboardValueType::Float;
	NewValue.FloatValue = Value;
	SetValue(Key, NewValue);
}

void UWPBlackboardSubsystem::SetName(FGameplayTag Key, FName Value)
{
	FWPBlackboardValue NewValue;
	NewValue.Type = EWPBlackboardValueType::Name;
	NewValue.NameValue = Value;
	SetValue(Key, NewValue);
}

void UWPBlackboardSubsystem::SetVector(FGameplayTag Key, FVector Value)
{
	FWPBlackboardValue NewValue;
	NewValue.Type = EWPBlackboardValueType::Vector;
	NewValue.VectorValue = Value;
	SetValue(Key, NewValue);
}

void UWPBlackboardSubsystem::SetRotator(FGameplayTag Key, FRotator Value)
{
	FWPBlackboardValue NewValue;
	NewValue.Type = EWPBlackboardValueType::Rotator;
	NewValue.RotatorValue = Value;
	SetValue(Key, NewValue);
}

void UWPBlackboardSubsystem::SetGameplayTag(FGameplayTag Key, FGameplayTag Value)
{
	FWPBlackboardValue NewValue;
	NewValue.Type = EWPBlackboardValueType::GameplayTag;
	NewValue.TagValue = Value;
	SetValue(Key, NewValue);
}

void UWPBlackboardSubsystem::SetObject(FGameplayTag Key, UObject* Value)
{
	FWPBlackboardValue NewValue;
	NewValue.Type = EWPBlackboardValueType::Object;
	NewValue.ObjectValue = Value;
	SetValue(Key, NewValue);
}

// --- Getters (Try pattern) -----------------------------------------------

bool UWPBlackboardSubsystem::TryGetBool(FGameplayTag Key, bool& OutValue) const
{
	OutValue = false;
	if (const FWPBlackboardValue* Found = FindTyped(Key, EWPBlackboardValueType::Bool, TEXT("bool")))
	{
		OutValue = Found->BoolValue;
		return true;
	}

	return false;
}

bool UWPBlackboardSubsystem::TryGetInt(FGameplayTag Key, int32& OutValue) const
{
	OutValue = 0;
	if (const FWPBlackboardValue* Found = FindTyped(Key, EWPBlackboardValueType::Int, TEXT("int32")))
	{
		OutValue = Found->IntValue;
		return true;
	}

	return false;
}

bool UWPBlackboardSubsystem::TryGetFloat(FGameplayTag Key, float& OutValue) const
{
	OutValue = 0.0f;
	if (const FWPBlackboardValue* Found = FindTyped(Key, EWPBlackboardValueType::Float, TEXT("float")))
	{
		OutValue = Found->FloatValue;
		return true;
	}

	return false;
}

bool UWPBlackboardSubsystem::TryGetName(FGameplayTag Key, FName& OutValue) const
{
	OutValue = NAME_None;
	if (const FWPBlackboardValue* Found = FindTyped(Key, EWPBlackboardValueType::Name, TEXT("FName")))
	{
		OutValue = Found->NameValue;
		return true;
	}

	return false;
}

bool UWPBlackboardSubsystem::TryGetVector(FGameplayTag Key, FVector& OutValue) const
{
	OutValue = FVector::ZeroVector;
	if (const FWPBlackboardValue* Found = FindTyped(Key, EWPBlackboardValueType::Vector, TEXT("FVector")))
	{
		OutValue = Found->VectorValue;
		return true;
	}

	return false;
}

bool UWPBlackboardSubsystem::TryGetRotator(FGameplayTag Key, FRotator& OutValue) const
{
	OutValue = FRotator::ZeroRotator;
	if (const FWPBlackboardValue* Found = FindTyped(Key, EWPBlackboardValueType::Rotator, TEXT("FRotator")))
	{
		OutValue = Found->RotatorValue;
		return true;
	}

	return false;
}

bool UWPBlackboardSubsystem::TryGetGameplayTag(FGameplayTag Key, FGameplayTag& OutValue) const
{
	OutValue = FGameplayTag();
	if (const FWPBlackboardValue* Found = FindTyped(Key, EWPBlackboardValueType::GameplayTag, TEXT("FGameplayTag")))
	{
		OutValue = Found->TagValue;
		return true;
	}

	return false;
}

bool UWPBlackboardSubsystem::TryGetObject(FGameplayTag Key, UObject*& OutValue) const
{
	OutValue = nullptr;
	const FWPBlackboardValue* Found = FindTyped(Key, EWPBlackboardValueType::Object, TEXT("UObject*"));
	if (Found != nullptr && IsValid(Found->ObjectValue))
	{
		OutValue = Found->ObjectValue;
		return true;
	}

	return false;
}

// --- Queries -------------------------------------------------------------

bool UWPBlackboardSubsystem::Contains(FGameplayTag Key) const
{
	return Values.Contains(Key);
}

bool UWPBlackboardSubsystem::Remove(FGameplayTag Key)
{
	if (Values.Remove(Key) > 0)
	{
		OnValueChanged.Broadcast(Key);
		return true;
	}

	return false;
}

void UWPBlackboardSubsystem::Clear()
{
	// Broadcast one change per removed key (rather than a single catch-all)
	// so listeners filtering OnValueChanged by their own tag are notified that
	// their specific value is gone, matching Remove() semantics.
	TArray<FGameplayTag> RemovedKeys;
	Values.GetKeys(RemovedKeys);

	Values.Empty();

	for (const FGameplayTag& Key : RemovedKeys)
	{
		OnValueChanged.Broadcast(Key);
	}
}

// --- Internal helpers ----------------------------------------------------

void UWPBlackboardSubsystem::SetValue(const FGameplayTag& Key, const FWPBlackboardValue& Value)
{
	if (!Key.IsValid())
	{
		UE_LOG(LogWP, Warning, TEXT("UWPBlackboardSubsystem: ignoring Set with an invalid key."));
		return;
	}

	Values.Add(Key, Value);
	OnValueChanged.Broadcast(Key);
}

const FWPBlackboardValue* UWPBlackboardSubsystem::FindTyped(const FGameplayTag& Key, EWPBlackboardValueType ExpectedType, const TCHAR* TypeName) const
{
	const FWPBlackboardValue* Found = Values.Find(Key);
	if (Found == nullptr)
	{
		return nullptr;
	}

	if (Found->Type != ExpectedType)
	{
		UE_LOG(LogWP, Warning, TEXT("UWPBlackboardSubsystem: type mismatch reading key '%s' as %s (stored type id is %d)."),
			*Key.ToString(), TypeName, static_cast<int32>(Found->Type));
		return nullptr;
	}

	return Found;
}
