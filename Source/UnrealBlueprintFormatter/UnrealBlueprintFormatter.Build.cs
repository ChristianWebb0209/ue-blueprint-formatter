using UnrealBuildTool;

public class UnrealBlueprintFormatter : ModuleRules
{
	public UnrealBlueprintFormatter(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;
		// Ensure every .cpp in this module is compiled (unity can omit new files in some setups).
		bUseUnity = false;

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
			});

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"BlueprintGraph",
				"GraphEditor",
				"Kismet",
				"KismetWidgets",
				"ToolMenus",
				"UnrealEd",
				"Slate",
				"SlateCore",
			});
	}
}
