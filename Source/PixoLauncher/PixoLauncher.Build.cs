// Some copyright should be here...

using System.IO;
using UnrealBuildTool;

public class PixoLauncher : ModuleRules
{
	public PixoLauncher(ReadOnlyTargetRules Target) : base(Target)
	{
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PrecompileForTargets = PrecompileTargetsType.Any;

        PublicIncludePaths.AddRange(
			new string[] {
				// ... add public include paths required here ...
			});
		
		PrivateIncludePaths.AddRange(
			new string[] {
				// ... add other private include paths required here ...
			});
			
		
		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
                "CoreUObject",
                "Engine",
                "Slate",
                "SlateCore"
				// ... add other public dependencies that you statically link with here ...
			});
			
		
		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				// ... add private dependencies that you statically link with here ...	
			});
		
		
		DynamicallyLoadedModuleNames.AddRange(
			new string[]
			{
				// ... add any modules that your module loads dynamically here ...
			});

		bool bIncludeUPL = true;
		if (Target.Platform == UnrealTargetPlatform.Android)
		{
			PublicDependencyModuleNames.Add("Launch");
			if (bIncludeUPL == true)
			{
				string PluginPath = Utils.MakePathRelativeTo(ModuleDirectory, Target.RelativeEnginePath);
				System.Console.WriteLine("PixoLauncher: " + PluginPath);
				AdditionalPropertiesForReceipt.Add(
					"AndroidPlugin",
					Path.Combine(PluginPath, "PixoLauncherAndroid_UPL.xml")
				);
			}
		}
	}
}
