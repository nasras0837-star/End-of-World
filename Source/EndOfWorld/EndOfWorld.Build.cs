using UnrealBuildTool;

public class EndOfWorld : ModuleRules
{
    public EndOfWorld(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core", "CoreUObject", "Engine", "InputCore", "AIModule", "NavigationSystem", "Niagara", "UMG", "Slate", "SlateCore"
        });
    }
}