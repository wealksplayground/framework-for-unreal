// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Tests/WPTestWorld.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "GameFramework/Actor.h"
#include "Interfaces/IPluginManager.h"
#include "Math/UnitConversion.h"
#include "Subsystems/Subsystem.h"
#include "UObject/Interface.h"
#include "UObject/Package.h"
#include "UObject/UObjectIterator.h"
#include "UObject/UnrealType.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPMetadataPropertiesTest, "WP.Metadata.Properties", WPTestFlags)
bool FWPMetadataPropertiesTest::RunTest(const FString& Parameters)
{
	int32 PropertiesWithUnits = 0;
	for (TObjectIterator<UStruct> It; It; ++It)
	{
		if (It->GetOutermost()->GetName() != TEXT("/Script/WPFramework"))
		{
			continue;
		}

		const UClass* Class = Cast<UClass>(*It);
		const bool bIsSubsystem = Class != nullptr && Class->IsChildOf<USubsystem>();
		for (TFieldIterator<FProperty> Property(*It, EFieldIteratorFlags::ExcludeSuper); Property; ++Property)
		{
			const FString Name = It->GetName() + TEXT(".") + Property->GetName();
			if (Property->HasMetaData(TEXT("Units")))
			{
				++PropertiesWithUnits;
				TestTrue(Name + TEXT(" has a unit known to the editor"), FUnitConversion::UnitFromString(*Property->GetMetaData(TEXT("Units"))).IsSet());
			}

			// The editor has no panel for a subsystem, so its properties can only be set from code or Blueprint.
			TestFalse(Name + TEXT(" is an editable property of a subsystem"), bIsSubsystem && Property->HasAnyPropertyFlags(CPF_Edit));
		}
	}
	TestTrue(TEXT("There are properties with units"), PropertiesWithUnits > 0);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPMetadataInterfacesTest, "WP.Metadata.Interfaces", WPTestFlags)
bool FWPMetadataInterfacesTest::RunTest(const FString& Parameters)
{
	int32 Functions = 0;
	for (TObjectIterator<UClass> It; It; ++It)
	{
		if (!It->IsChildOf<UInterface>() || It->GetOutermost()->GetName() != TEXT("/Script/WPFramework"))
		{
			continue;
		}

		for (TFieldIterator<UFunction> Function(*It, EFieldIteratorFlags::ExcludeSuper); Function; ++Function)
		{
			++Functions;

			// A Blueprint actor does not compile if its interface repeats the name of a member of AActor.
			const FName Name = Function->GetFName();
			const bool bTaken = AActor::StaticClass()->FindPropertyByName(Name) != nullptr || AActor::StaticClass()->FindFunctionByName(Name) != nullptr;
			TestFalse(It->GetName() + TEXT(".") + Name.ToString() + TEXT(" is also a member of AActor"), bTaken);
		}
	}
	TestTrue(TEXT("There are interfaces with functions"), Functions > 0);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWPMetadataPluginsTest, "WP.Metadata.Plugins", WPTestFlags)
bool FWPMetadataPluginsTest::RunTest(const FString& Parameters)
{
	const TSharedPtr<IPlugin> Framework = IPluginManager::Get().FindPlugin(TEXT("WealksPlaygroundFramework"));
	if (!TestTrue(TEXT("The framework is found"), Framework.IsValid()))
	{
		return false;
	}

	TArray<TSharedRef<IPlugin>> Plugins = { Framework.ToSharedRef() };
	// The flocking plugin is distributed on its own and may not be there.
	if (const TSharedPtr<IPlugin> Flocking = IPluginManager::Get().FindPlugin(TEXT("WealksPlaygroundFlocking")))
	{
		Plugins.Add(Flocking.ToSharedRef());
	}

	for (const TSharedRef<IPlugin>& Plugin : Plugins)
	{
		TestEqual(Plugin->GetName() + TEXT(" version"), Plugin->GetDescriptor().VersionName, Framework->GetDescriptor().VersionName);
		// When it packages a project without C++, Unreal only compiles the plugins that the project enables: one that enables itself is missing in the game.
		TestTrue(Plugin->GetName() + TEXT(" waits for the project to enable it"), Plugin->GetDescriptor().EnabledByDefault == EPluginEnabledByDefault::Disabled);
		for (const FModuleDescriptor& Module : Plugin->GetDescriptor().Modules)
		{
			TestTrue(Module.Name.ToString() + TEXT(" is only for Win64"), Module.PlatformAllowList == TArray<FString>{ TEXT("Win64") });
		}
	}

	return true;
}

#endif
