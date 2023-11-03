// Copyright 2022 PixoVR Corp. All Rights Reserved.

using System.IO;

namespace UnrealBuildTool.Rules
{
	public class PixoPlatformCore : ModuleRules
	{
		public PixoPlatformCore(ReadOnlyTargetRules Target) : base(Target)
		{
			PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
			PrecompileForTargets = PrecompileTargetsType.Any;

			PrivateIncludePaths.AddRange(
				new string[] {
					"PixoPlatformCore/Private",
					// ... add other private include paths required here ...
				});

			PublicDependencyModuleNames.AddRange(
				new string[]
				{
					"Core",
					"CoreUObject",
					"Engine",
					"Json",
					"EngineSettings",
				});

			PrivateDependencyModuleNames.AddRange(
				new string[]
				{
					"Projects"
				});

			if (Target.Version.MajorVersion >= 5 && Target.Version.MinorVersion >= 2)
			{
				PublicDependencyModuleNames.AddRange(
					new string[]
					{
						"XRBase",
					}
				);
			}
			else
			{
				PublicDependencyModuleNames.AddRange(
					new string[]
					{
						"HeadMountedDisplay",
					}
				);
			}

			if (Target.bBuildEditor == true)
			{
				PublicDependencyModuleNames.Add("AndroidRuntimeSettings");
				PublicDependencyModuleNames.Add("UnrealEd");
			}
		}
	}
}
