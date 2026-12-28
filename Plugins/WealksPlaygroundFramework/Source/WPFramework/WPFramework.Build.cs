// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

using UnrealBuildTool;

public class WPFramework : ModuleRules
{
	public WPFramework(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"DeveloperSettings",
			"Engine",
			"GameplayTags"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"EnhancedInput",
			"Json",
			"JsonUtilities"
		});
	}
}
