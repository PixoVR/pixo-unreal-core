// Copyright 2022 PixoVR Corp. All Rights Reserved.

using System.IO;

namespace UnrealBuildTool.Rules
{
	public class PixoConfig : ModuleRules
	{
		public PixoConfig(ReadOnlyTargetRules Target) : base(Target)
		{
			PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
			PrecompileForTargets = PrecompileTargetsType.Any;
			bPrecompile = true;

			PrivateIncludePaths.AddRange(
				new string[]
				{
					"PixoConfig/Private",
					// ... add other private include paths required here ...
				}
			);

			PublicDependencyModuleNames.AddRange(
				new string[]
				{
					"Core",
					"CoreUObject",
					"Engine",
					"Json",
					"EngineSettings",
					"Settings",
				}
			);

			PrivateDependencyModuleNames.AddRange(
				new string[]
				{
					"Projects",
				}
			);

			if (Target.Version.MajorVersion >= 5)
			{
				//if (Target.bBuildEditor)
				if (Target.Type == TargetRules.TargetType.Editor)
				{
					//for UPixoConfigSubsystem::AddJsonToPackage()
					PublicDependencyModuleNames.Add("DeveloperToolSettings");
					PrivateDependencyModuleNames.Add("DeveloperToolSettings");
				}
			}

			if (Target.Version.MajorVersion >= 5 && Target.Version.MinorVersion >= 2)
			{
				PublicDependencyModuleNames.Add("XRBase");
			}
			else
			{
				PublicDependencyModuleNames.Add("HeadMountedDisplay");
			}

			//if (Target.Type == TargetRules.TargetType.Editor) { ...}
			if (Target.bBuildEditor == true)
			{
				//if (Target.Platform != UnrealTargetPlatform.Linux)
				//{
					PublicDependencyModuleNames.Add("AndroidRuntimeSettings");
				//}

				PublicDependencyModuleNames.Add("UnrealEd");
			}
		}
	}
}
