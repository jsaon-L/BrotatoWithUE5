// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class BrotatoWithUE5 : ModuleRules
{
	public BrotatoWithUE5(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"EnhancedInput",
			"GameplayTags",
			"GameplayAbilities",
			"GameplayTasks",
			"UMG",
			"Paper2D",
			"PoolManager"
			
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			// 批量导入后刷新资产注册表（编辑器可见性）
			"AssetRegistry"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
