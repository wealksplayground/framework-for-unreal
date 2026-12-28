// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

using UnrealBuildTool;

public class WPSamplesEditorTarget : TargetRules
{
	public WPSamplesEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V8;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
		ExtraModuleNames.Add("WPSamples");
	}
}
