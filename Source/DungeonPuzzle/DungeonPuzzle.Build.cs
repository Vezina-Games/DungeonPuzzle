// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class DungeonPuzzle : ModuleRules
{
	public DungeonPuzzle(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"DungeonPuzzle",
			"DungeonPuzzle/Variant_Horror",
			"DungeonPuzzle/Variant_Horror/UI",
			"DungeonPuzzle/Variant_Shooter",
			"DungeonPuzzle/Variant_Shooter/AI",
			"DungeonPuzzle/Variant_Shooter/UI",
			"DungeonPuzzle/Variant_Shooter/Weapons"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
