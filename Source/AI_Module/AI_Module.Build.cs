using UnrealBuildTool;

public class AI_Module: ModuleRules
{
    public AI_Module(ReadOnlyTargetRules Target) : base(Target)
    {
        PrivateDependencyModuleNames.AddRange(new string[] {"Core", "CoreUObject", "Engine"});
    }
}
