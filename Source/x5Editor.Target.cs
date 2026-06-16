using UnrealBuildTool;
using System.Collections.Generic;

public class x5EditorTarget : TargetRules
{
	public x5EditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		ExtraModuleNames.Add("x5");

		bOverrideBuildEnvironment = true;
    AdditionalCompilerArguments = "/permissive";
	}
}