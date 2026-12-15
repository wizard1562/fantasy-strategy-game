using UnrealBuildTool;

public class FantasyStrategyGame : ModuleRules
{
    public FantasyStrategyGame(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core", "CoreUObject", "Engine", "InputCore",
            "EnhancedInput", "UMG", "Slate", "SlateCore"
        });
        PrivateDependencyModuleNames.AddRange(new string[] { });
    }
}
