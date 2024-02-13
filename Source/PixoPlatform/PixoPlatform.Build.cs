// Some copyright should be here...

using System.IO;
using UnrealBuildTool;

public class PixoPlatform : ModuleRules
{
	public PixoPlatform(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;
		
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
				// ... add other public dependencies that you statically link with here ...
			});
			
		
		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"CoreUObject",
				"Engine",
				"Slate",
				"SlateCore",
				"Settings"
				// ... add private dependencies that you statically link with here ...	
			});
		
		
		DynamicallyLoadedModuleNames.AddRange(
			new string[]
			{
				// ... add any modules that your module loads dynamically here ...
			});

        string[] VersionedModuleNames;

        if (Target.Version.MajorVersion >= 5 && Target.Version.MinorVersion >= 2)
        {
            VersionedModuleNames = new string[]
            {
                "XRBase",
            };
        }
        else
        {
            VersionedModuleNames = new string[]
            {
                "HeadMountedDisplay",
            };
        }

        PublicDependencyModuleNames.AddRange(
            VersionedModuleNames
        );

        bool bIncludeUPL = true;
		if (Target.Platform == UnrealTargetPlatform.Android)
        {
            PublicDependencyModuleNames.Add("Launch");
			if (bIncludeUPL == true)
			{
				string PluginPath = Utils.MakePathRelativeTo(ModuleDirectory, Target.RelativeEnginePath);
				System.Console.WriteLine("PixoPlatform Module Directory: " + ModuleDirectory);
				System.Console.WriteLine("PixoPlatform Relative Plugin Path: " + PluginPath);
				AdditionalPropertiesForReceipt.Add(
					"AndroidPlugin",
					Path.Combine(PluginPath, "PPlatformAndroid_UPL.xml")
				);
			}
        }
    }
}
