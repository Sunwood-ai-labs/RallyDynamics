using UnrealBuildTool;
public class RallyDynamics : ModuleRules {
 public RallyDynamics(ReadOnlyTargetRules t):base(t){PCHUsage=PCHUsageMode.UseExplicitOrSharedPCHs;bEnableExceptions=true;FPSemantics=FPSemanticsMode.Precise;PublicDependencyModuleNames.AddRange(new[]{"Core","CoreUObject","Engine"});}}
