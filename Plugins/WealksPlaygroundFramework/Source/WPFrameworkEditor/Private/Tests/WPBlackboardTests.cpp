// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Tests/WPTestWorld.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Blackboard/WPBlackboardSubsystem.h"
#include "GameFramework/Actor.h"
#include "Tests/WPTestTypes.h"
#include "UObject/StrongObjectPtr.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPBlackboardTypesTest, "WP.Blackboard.Types", WPTestFlags)
bool FWPBlackboardTypesTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	UWPBlackboardSubsystem* Blackboard = TestWorld.GetGameInstanceSubsystem<UWPBlackboardSubsystem>();
	const FGameplayTag Key = MakeWPTestTag(TEXT("WP.Test.Key"));
	const FGameplayTag TagValue = MakeWPTestTag(TEXT("WP.Test.Value"));
	AActor* Actor = TestWorld.Spawn<AActor>();

	// The same key for every type: each value replaces the previous one.
	bool BoolValue = false;
	Blackboard->SetBool(Key, true);
	TestTrue(TEXT("bool"), Blackboard->TryGetBool(Key, BoolValue) && BoolValue);

	int32 IntValue = 0;
	Blackboard->SetInt(Key, 7);
	TestTrue(TEXT("int32"), Blackboard->TryGetInt(Key, IntValue) && IntValue == 7);

	float FloatValue = 0.0f;
	Blackboard->SetFloat(Key, 1.5f);
	TestTrue(TEXT("float"), Blackboard->TryGetFloat(Key, FloatValue) && FloatValue == 1.5f);

	FName NameValue;
	Blackboard->SetName(Key, TEXT("Door"));
	TestTrue(TEXT("FName"), Blackboard->TryGetName(Key, NameValue) && NameValue == TEXT("Door"));

	FVector VectorValue;
	Blackboard->SetVector(Key, FVector(1.0f, 2.0f, 3.0f));
	TestTrue(TEXT("FVector"), Blackboard->TryGetVector(Key, VectorValue) && VectorValue == FVector(1.0f, 2.0f, 3.0f));

	FRotator RotatorValue;
	Blackboard->SetRotator(Key, FRotator(10.0f, 20.0f, 30.0f));
	TestTrue(TEXT("FRotator"), Blackboard->TryGetRotator(Key, RotatorValue) && RotatorValue == FRotator(10.0f, 20.0f, 30.0f));

	FGameplayTag StoredTag;
	Blackboard->SetGameplayTag(Key, TagValue);
	TestTrue(TEXT("FGameplayTag"), Blackboard->TryGetGameplayTag(Key, StoredTag) && StoredTag == TagValue);

	UObject* ObjectValue = nullptr;
	Blackboard->SetObject(Key, Actor);
	TestTrue(TEXT("UObject"), Blackboard->TryGetObject(Key, ObjectValue) && ObjectValue == Actor);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPBlackboardWrongTypeTest, "WP.Blackboard.WrongType", WPTestFlags)
bool FWPBlackboardWrongTypeTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	UWPBlackboardSubsystem* Blackboard = TestWorld.GetGameInstanceSubsystem<UWPBlackboardSubsystem>();
	const FGameplayTag Key = MakeWPTestTag(TEXT("WP.Test.Key"));
	Blackboard->SetInt(Key, 7);

	AddExpectedMessagePlain(TEXT("type mismatch reading key 'WP.Test.Key' as float"), ELogVerbosity::Warning);
	float FloatValue = 5.0f;
	TestFalse(TEXT("Another type is not read"), Blackboard->TryGetFloat(Key, FloatValue));
	TestEqual(TEXT("The output is reset"), FloatValue, 0.0f);

	int32 IntValue = 0;
	TestTrue(TEXT("The stored value is kept"), Blackboard->TryGetInt(Key, IntValue) && IntValue == 7);
	TestFalse(TEXT("A missing key is not read"), Blackboard->TryGetInt(MakeWPTestTag(TEXT("WP.Test.Missing")), IntValue));

	AddExpectedMessagePlain(TEXT("ignoring Set with an invalid key"), ELogVerbosity::Warning);
	Blackboard->SetInt(FGameplayTag(), 1);
	TestFalse(TEXT("The empty key is ignored"), Blackboard->Contains(FGameplayTag()));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPBlackboardRemoveTest, "WP.Blackboard.RemoveAndClear", WPTestFlags)
bool FWPBlackboardRemoveTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	UWPBlackboardSubsystem* Blackboard = TestWorld.GetGameInstanceSubsystem<UWPBlackboardSubsystem>();
	const FGameplayTag FirstKey = MakeWPTestTag(TEXT("WP.Test.First"));
	const FGameplayTag SecondKey = MakeWPTestTag(TEXT("WP.Test.Second"));
	const TStrongObjectPtr<UWPTestListener> Listener(NewObject<UWPTestListener>());
	Blackboard->OnValueChanged.AddDynamic(Listener.Get(), &UWPTestListener::HandleValueChanged);

	Blackboard->SetInt(FirstKey, 1);
	Blackboard->SetInt(SecondKey, 2);
	TestEqual(TEXT("One notice per value set"), Listener->ChangedKeys.Num(), 2);

	Listener->ChangedKeys.Reset();
	TestTrue(TEXT("Removes a stored key"), Blackboard->Remove(FirstKey));
	TestFalse(TEXT("The key is gone"), Blackboard->Contains(FirstKey));
	TestFalse(TEXT("Removing it again does nothing"), Blackboard->Remove(FirstKey));
	TestTrue(TEXT("One notice for the removed key"), Listener->ChangedKeys == TArray<FGameplayTag>{ FirstKey });

	Blackboard->SetInt(FirstKey, 1);
	Listener->ChangedKeys.Reset();
	Blackboard->Clear();
	TestFalse(TEXT("Clear removes every key"), Blackboard->Contains(FirstKey) || Blackboard->Contains(SecondKey));
	TestTrue(TEXT("Clear notifies every key"), Listener->ChangedKeys.Num() == 2 && Listener->ChangedKeys.Contains(FirstKey) && Listener->ChangedKeys.Contains(SecondKey));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPBlackboardDestroyedObjectTest, "WP.Blackboard.DestroyedObject", WPTestFlags)
bool FWPBlackboardDestroyedObjectTest::RunTest(const FString& Parameters)
{
	FWPTestWorld TestWorld;
	UWPBlackboardSubsystem* Blackboard = TestWorld.GetGameInstanceSubsystem<UWPBlackboardSubsystem>();
	const FGameplayTag Key = MakeWPTestTag(TEXT("WP.Test.Key"));
	AActor* Actor = TestWorld.Spawn<AActor>();
	Blackboard->SetObject(Key, Actor);

	Actor->Destroy();
	UObject* ObjectValue = nullptr;
	TestFalse(TEXT("A destroyed actor is not read"), Blackboard->TryGetObject(Key, ObjectValue));
	TestNull(TEXT("Nor returned"), ObjectValue);

	// The collector clears the stored reference, but the key stays.
	CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS);
	TestFalse(TEXT("Nor after the garbage collection"), Blackboard->TryGetObject(Key, ObjectValue));

	return true;
}

#endif
