// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class SweetSpotAbility : ModuleRules
{
	public SweetSpotAbility(ReadOnlyTargetRules Target) : base(Target)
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
			"SweetSpotAbility",
			"SweetSpotAbility/Variant_Platforming",
			"SweetSpotAbility/Variant_Platforming/Animation",
			"SweetSpotAbility/Variant_Combat",
			"SweetSpotAbility/Variant_Combat/AI",
			"SweetSpotAbility/Variant_Combat/Animation",
			"SweetSpotAbility/Variant_Combat/Gameplay",
			"SweetSpotAbility/Variant_Combat/Interfaces",
			"SweetSpotAbility/Variant_Combat/UI",
			"SweetSpotAbility/Variant_SideScrolling",
			"SweetSpotAbility/Variant_SideScrolling/AI",
			"SweetSpotAbility/Variant_SideScrolling/Gameplay",
			"SweetSpotAbility/Variant_SideScrolling/Interfaces",
			"SweetSpotAbility/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
