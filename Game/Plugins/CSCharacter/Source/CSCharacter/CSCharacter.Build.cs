using UnrealBuildTool;

// Runtime module of the CSCharacter plugin: the character and its movement tuning, camera rig, physics body, strikes,
// guard and dodge, stamina, bruising damage, weapons and dev tools (see the plugin README).
// Self-contained: no game module, content path or project setting is assumed.
public class CSCharacter : ModuleRules
{
	public CSCharacter(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"EnhancedInput",
			"InputCore",
			"PhysicsCore",  // FBodyInstanceCore (physics body states)
			"Json",  // the tuning overrides file (CSTuningOverrides.cpp)
			"AnimGraphRuntime",  // FAnimNode_SkeletalControlBase (CSAnimNode_StrideScale)
			"AnimationCore",  // two-bone IK (CSAnimNode_StrideScale)
		});
	}
}
