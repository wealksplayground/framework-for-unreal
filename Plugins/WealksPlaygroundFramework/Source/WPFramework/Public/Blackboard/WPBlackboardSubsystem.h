// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "WPBlackboardSubsystem.generated.h"

/**
 * Discriminator for the single value stored under a blackboard key.
 * Guarantees that each key resolves to exactly one strongly-typed value and
 * lets the getters detect type mismatches.
 */
UENUM()
enum class EWPBlackboardValueType : uint8
{
	None,
	Bool,
	Int,
	Float,
	Name,
	Vector,
	Rotator,
	GameplayTag,
	Object
};

/**
 * Internal tagged-union payload for a blackboard entry. A single TMap holds one
 * of these per key, so a given key can never carry two different types at once.
 * Only the field matching Type is meaningful. Object references are held as a
 * UPROPERTY so the garbage collector keeps them alive while stored.
 */
USTRUCT()
struct FWPBlackboardValue
{
	GENERATED_BODY()

	UPROPERTY()
	EWPBlackboardValueType Type = EWPBlackboardValueType::None;

	UPROPERTY()
	bool BoolValue = false;

	UPROPERTY()
	int32 IntValue = 0;

	UPROPERTY()
	float FloatValue = 0.0f;

	UPROPERTY()
	FName NameValue = NAME_None;

	UPROPERTY()
	FVector VectorValue = FVector::ZeroVector;

	UPROPERTY()
	FRotator RotatorValue = FRotator::ZeroRotator;

	UPROPERTY()
	FGameplayTag TagValue;

	UPROPERTY()
	TObjectPtr<UObject> ObjectValue = nullptr;
};

/** Broadcast whenever the value under Key is set, removed or cleared. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FWPBlackboardChangedSignature, FGameplayTag, Key);

/**
 * Global, strongly-typed key-value store shared across decoupled systems. It lives
 * as long as the game instance, so the values survive level changes.
 *
 * Keys are FGameplayTag and each key maps to exactly one typed value. This is NOT
 * the AI Blackboard (UBlackboardComponent), which is scoped to Behavior Trees.
 *
 * There is one setter and one getter per type. Getters follow the Try pattern
 * (return false on missing key or on type mismatch) and log a warning when the
 * stored type does not match.
 */
UCLASS()
class WPFRAMEWORK_API UWPBlackboardSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Clears all stored values and listeners when the game instance shuts down. */
	virtual void Deinitialize() override;

	/** Fired after a Set*, Remove or Clear operation, carrying the affected key. */
	UPROPERTY(BlueprintAssignable, Category = "WP|Blackboard")
	FWPBlackboardChangedSignature OnValueChanged;

	// --- Setters ---------------------------------------------------------

	/** Stores a bool under Key, replacing any previous value. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	void SetBool(FGameplayTag Key, bool Value);

	/** Stores an int32 under Key, replacing any previous value. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	void SetInt(FGameplayTag Key, int32 Value);

	/** Stores a float under Key, replacing any previous value. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	void SetFloat(FGameplayTag Key, float Value);

	/** Stores an FName under Key, replacing any previous value. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	void SetName(FGameplayTag Key, FName Value);

	/** Stores an FVector under Key, replacing any previous value. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	void SetVector(FGameplayTag Key, FVector Value);

	/** Stores an FRotator under Key, replacing any previous value. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	void SetRotator(FGameplayTag Key, FRotator Value);

	/** Stores an FGameplayTag under Key, replacing any previous value. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	void SetGameplayTag(FGameplayTag Key, FGameplayTag Value);

	/** Stores a UObject reference under Key, replacing any previous value. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	void SetObject(FGameplayTag Key, UObject* Value);

	// --- Getters (Try pattern) ------------------------------------------

	/** Reads the bool under Key. Returns false if missing or stored as another type. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	bool TryGetBool(FGameplayTag Key, bool& OutValue) const;

	/** Reads the int32 under Key. Returns false if missing or stored as another type. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	bool TryGetInt(FGameplayTag Key, int32& OutValue) const;

	/** Reads the float under Key. Returns false if missing or stored as another type. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	bool TryGetFloat(FGameplayTag Key, float& OutValue) const;

	/** Reads the FName under Key. Returns false if missing or stored as another type. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	bool TryGetName(FGameplayTag Key, FName& OutValue) const;

	/** Reads the FVector under Key. Returns false if missing or stored as another type. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	bool TryGetVector(FGameplayTag Key, FVector& OutValue) const;

	/** Reads the FRotator under Key. Returns false if missing or stored as another type. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	bool TryGetRotator(FGameplayTag Key, FRotator& OutValue) const;

	/** Reads the FGameplayTag under Key. Returns false if missing or stored as another type. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	bool TryGetGameplayTag(FGameplayTag Key, FGameplayTag& OutValue) const;

	/** Reads the UObject reference under Key. Returns false if missing, stored as another type, null or destroyed. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	bool TryGetObject(FGameplayTag Key, UObject*& OutValue) const;

	// --- Queries ---------------------------------------------------------

	/** Returns true if a value is currently stored under Key. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	bool Contains(FGameplayTag Key) const;

	/** Removes the value under Key. Returns true if a value was removed. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	bool Remove(FGameplayTag Key);

	/** Removes every stored value. */
	UFUNCTION(BlueprintCallable, Category = "WP|Blackboard")
	void Clear();

private:
	// Single store so each key owns exactly one typed value; using one TMap per
	// type would let the same tag hold several types simultaneously.
	UPROPERTY()
	TMap<FGameplayTag, FWPBlackboardValue> Values;

	void SetValue(const FGameplayTag& Key, const FWPBlackboardValue& Value);
	const FWPBlackboardValue* FindTyped(const FGameplayTag& Key, EWPBlackboardValueType ExpectedType, const TCHAR* TypeName) const;
};
