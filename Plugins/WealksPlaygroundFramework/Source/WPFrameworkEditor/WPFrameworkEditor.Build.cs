// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

using UnrealBuildTool;

public class WPFrameworkEditor : ModuleRules
{
	public WPFrameworkEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"EnhancedInput",
			"GameplayTags",
			"InputCore",
			"Projects",
			"WPFramework"
		});
	}
}
