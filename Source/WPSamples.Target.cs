// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

using UnrealBuildTool;

public class WPSamplesTarget : TargetRules
{
	public WPSamplesTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V8;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
		ExtraModuleNames.Add("WPSamples");
	}
}
