// Copyright 2023 PixoVR Corp. All Rights Reserved.

#include "PixoConfig.h"
#include "PixoConfigSettings.h"

#if WITH_EDITOR
#include "ISettingsModule.h"
#include "ISettingsSection.h"
#endif

#include "UObject/Package.h"

#define LOCTEXT_NAMESPACE "FPixoConfigModule"

DEFINE_LOG_CATEGORY_STATIC(LogPixoConfigModule, Log, All);

#define Log(pmt, ...) UE_LOG(LogPixoConfigModule, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...) UE_LOG(LogPixoConfigModule, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPixoConfigModule, Fatal, TEXT(pmt), ##__VA_ARGS__)

void FPixoConfigModule::StartupModule()
{
	ModuleSettings = nullptr;
	FCoreDelegates::OnPostEngineInit.AddRaw(this, &FPixoConfigModule::OnPostEngineInit);

	Log("PixoVR PlatformCore module started.");
}

void FPixoConfigModule::OnPostEngineInit()
{
	ModuleSettings = GetMutableDefault<UPixoConfigSettings>();
	OnSettingsLoaded.Broadcast(ModuleSettings);

#if WITH_EDITOR
	if (ISettingsModule* SettingsModule = FModuleManager::GetModulePtr<ISettingsModule>("Settings"))
	{
		ISettingsSectionPtr SettingsSection = SettingsModule->RegisterSettings("Project", "PixoVR", "Platform",
			LOCTEXT("RuntimeSettingsName", "Platform"),
			LOCTEXT("RuntimeSettingsDescription", "Configure PixoVR Platform Settings"),
			ModuleSettings
		);

		if (SettingsSection.IsValid())
		{
			SettingsSection->OnModified().BindRaw(this, &FPixoConfigModule::HandleSettingsSaved);
		}
	}
#endif
}

void FPixoConfigModule::ShutdownModule()
{
#if WITH_EDITOR
	if (ISettingsModule* SettingsModule = FModuleManager::GetModulePtr<ISettingsModule>("Settings"))
	{
		SettingsModule->UnregisterSettings("Project", "PixoVR", "Platform");
	}
#endif

#if ENGINE_MAJOR_VERSION == 5
	if (!GExitPurge)
	{
		ModuleSettings->RemoveFromRoot();
	}
	else
#endif
	{
		ModuleSettings = nullptr;
	}
}

UPixoConfigSettings* FPixoConfigModule::GetSettings() const
{
	return ModuleSettings;
}

bool FPixoConfigModule::HandleSettingsSaved()
{
	UPixoConfigSettings* Settings = GetMutableDefault<UPixoConfigSettings>();
	bool bIsValidate = false;
	// Do validate here
	bIsValidate = true;

	if (bIsValidate)
		Settings->SaveConfig();

	return true;
}

IMPLEMENT_MODULE(FPixoConfigModule, PixoConfig)

#undef Log
#undef Warn
#undef Fatal

#undef LOCTEXT_NAMESPACE