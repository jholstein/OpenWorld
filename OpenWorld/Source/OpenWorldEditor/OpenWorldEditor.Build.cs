// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class OpenWorldEditor : ModuleRules
{
	public OpenWorldEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicIncludePaths.Add(Path.Combine(ModuleDirectory, "../OpenWorld/Public"));
		PrivateIncludePaths.Add(Path.Combine(ModuleDirectory, "../OpenWorld/Private"));

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"OpenWorld"
			}
		);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"UnrealEd",
				"LevelEditor",
				"EditorFramework",
				"EditorStyle",
				"Settings"
			}
		);

		bEnableExceptions = true;
	}
}
