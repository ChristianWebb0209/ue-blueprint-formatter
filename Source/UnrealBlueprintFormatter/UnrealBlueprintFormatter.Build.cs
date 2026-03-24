using UnrealBuildTool;

public class UnrealBlueprintFormatter : ModuleRules
{
	public UnrealBlueprintFormatter(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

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
				"UnrealEd",
				"Slate",
				"SlateCore",
			});
	}
}
