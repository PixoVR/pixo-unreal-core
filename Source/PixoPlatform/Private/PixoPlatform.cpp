// Copyright Epic Games, Inc. All Rights Reserved.

#include "PixoPlatform.h"
#include "ISettingsModule.h"
#include "ISettingsSection.h"
#include "PixoPlatformSettings.h"

#define LOCTEXT_NAMESPACE "FPixoPlatformModule"

void FPixoPlatformModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	
}

void FPixoPlatformModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
	
}

bool FPixoPlatformModule::HandleSettingsSaved()
{
	UPixoPlatformSettings* Settings = GetMutableDefault<UPixoPlatformSettings>();
	bool isValidate = false;
	// Do validate here
	isValidate = true;

	if (isValidate)
		Settings->SaveConfig();

	return true;
}

void FPixoPlatformModule::RegisterSettings()
{
	if (ISettingsModule* SettingsModule = FModuleManager::GetModulePtr<ISettingsModule>("Settings"))
	{
		// Register the settings
		ISettingsSectionPtr SettingsSection = SettingsModule->RegisterSettings("Project", "PixoVR", "Platform",
			LOCTEXT("RuntimeSettingsName", "Platform"),
			LOCTEXT("RuntimeSettingsDescription", "Configure Pixo Platform plugin settings"),
			GetMutableDefault<UPixoPlatformSettings>()
		);

		// Register the save handler to your settings, you might want to use it to
		// validate those or just act to settings changes.
		if (SettingsSection.IsValid())
		{
			SettingsSection->OnModified().BindRaw(this, &FPixoPlatformModule::HandleSettingsSaved);
		}
	}
}

void FPixoPlatformModule::UnregisterSettings()
{
	// Ensure to unregister all of your registered settings here, hot-reload would
	// otherwise yield unexpected results.

	if (ISettingsModule* SettingsModule = FModuleManager::GetModulePtr<ISettingsModule>("Settings"))
	{
		SettingsModule->UnregisterSettings("Project", "PixoVR", "Platform");
	}
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FPixoPlatformModule, PixoPlatform)