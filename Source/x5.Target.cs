using UnrealBuildTool;
using System.Collections.Generic;

public class x5Target : TargetRules
{
	public x5Target(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		ExtraModuleNames.Add("x5");

		bOverrideBuildEnvironment = true;
    AdditionalCompilerArguments = "/permissive";
	}
}