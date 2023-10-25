// Copyright 2023 PixoVR Corp. All Rights Reserved.

#include "PPlatformCore.h"
#include "PPlatformCoreSettings.h"

#include "ISettingsModule.h"
#include "ISettingsSection.h"

#include "UObject/Package.h"

#define LOCTEXT_NAMESPACE "FPPlatformCoreModule"

DEFINE_LOG_CATEGORY_STATIC(LogPPlatformCoreModule, Log, All);

#define Log(pmt, ...) UE_LOG(LogPPlatformCoreModule, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...) UE_LOG(LogPPlatformCoreModule, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPPlatformCoreModule, Fatal, TEXT(pmt), ##__VA_ARGS__)

void FPPlatformCoreModule::StartupModule()
{
	ModuleSettings = GetMutableDefault<UPPlatformCoreSettings>();

	// Register settings
	if (ISettingsModule* SettingsModule = FModuleManager::GetModulePtr<ISettingsModule>("Settings"))
	{
		ISettingsSectionPtr SettingsSection = SettingsModule->RegisterSettings("Project", "PixoVR", "Platform",
			LOCTEXT("RuntimeSettingsName", "Platform"),
			LOCTEXT("RuntimeSettingsDescription", "Configure PixoVR Platform Settings"),
			ModuleSettings
		);

		if (SettingsSection.IsValid())
		{
			SettingsSection->OnModified().BindRaw(this, &FPPlatformCoreModule::HandleSettingsSaved);
		}
	}

	Log("PixoVR PlatformCore module started.");
}

void FPPlatformCoreModule::ShutdownModule()
{
	if (ISettingsModule* SettingsModule = FModuleManager::GetModulePtr<ISettingsModule>("Settings"))
	{
		SettingsModule->UnregisterSettings("Project", "PixoVR", "Platform");
	}

	if (!GExitPurge)
	{
		ModuleSettings->RemoveFromRoot();
	}
	else
	{
		ModuleSettings = nullptr;
	}
}

UPPlatformCoreSettings* FPPlatformCoreModule::GetSettings() const
{
	check(ModuleSettings);
	return ModuleSettings;
}

bool FPPlatformCoreModule::HandleSettingsSaved()
{
	UPPlatformCoreSettings* Settings = GetMutableDefault<UPPlatformCoreSettings>();
	bool bIsValidate = false;
	// Do validate here
	bIsValidate = true;

	if (bIsValidate)
		Settings->SaveConfig();

	return true;
}

IMPLEMENT_MODULE(FPPlatformCoreModule, PixoPlatformCore)

#undef Log
#undef Warn
#undef Fatal

#undef LOCTEXT_NAMESPACE