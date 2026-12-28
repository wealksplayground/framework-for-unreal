// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

using UnrealBuildTool;

public class WPSamples : ModuleRules
{
	public WPSamples(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"EngineSettings",
			"EnhancedInput",
			"GameplayTags",
			"InputCore",
			"Slate",
			"SlateCore",
			"UMG",
			"WPFramework"
		});

		// The samples include their headers from the folder of the module
		PrivateIncludePaths.Add(ModuleDirectory);
	}
}
