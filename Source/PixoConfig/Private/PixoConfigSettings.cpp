// Copyright 2023 PixoVR Corp. All Rights Reserved.

#include "PixoConfigSettings.h"

#if WITH_EDITORONLY_DATA
#include "AndroidRuntimeSettings.h"
#include "GeneralProjectSettings.h"
#include "PixoConfigSubsystem.h"
#endif

DEFINE_LOG_CATEGORY_STATIC(LogPixoConfigSettings, Log, All);

#define Log(pmt, ...) UE_LOG(LogPixoConfigSettings, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...) UE_LOG(LogPixoConfigSettings, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogPixoConfigSettings, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPixoConfigSettings, Fatal, TEXT(pmt), ##__VA_ARGS__)

UPixoConfigSettings::UPixoConfigSettings(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ConfigURL = TEXT("https://module.pixovr.com/");
	ConfigSection = TEXT("");

	ProtocolVersion = TEXT("1.0");
	PlatformName = TEXT("");
	IconURL = TEXT("");
	Region = TEXT("NA");
	bDevMode = false;

	PlatformURL = TEXT("https://module.pixovr.com/");
	ModuleId = -1;
	ModuleVersion = TEXT("1.00.00");
	bSyncVersion = true;

	ModuleListURLFormat = TEXT("{platform_url}/org/{org_id}/modules");

	bIsMultiplayerConfigAvailable = false;
	bIsMultiplayerEnabled = true;
	bServerVersionMatchModule = false;
	ServerMatchVersion = ModuleVersion;
	MatchmakingURL = TEXT("wss://match.apex.pixovr.com/matchmake");

	bIsVoiceChatConfigAvailable = false;
	bIsVoiceChatEnabled = true;
	VoiceServerURL = TEXT("https://gateway.odin.4players.io");
	VoiceAccessKey = TEXT("");
	VoiceTokenAudience = TEXT("Default");
}

bool UPixoConfigSettings::CheckVersionString(FString VersionString) const
{
	TArray<FString> ModuleVersionArray;
	return GetModuleVersionArray(VersionString, ModuleVersionArray);
}

bool UPixoConfigSettings::GetModuleVersionArray(FString Version, TArray<FString>& ModuleVersionArray) const
{
	int VersionPartCount = Version.ParseIntoArray(ModuleVersionArray, TEXT("."));

	if (VersionPartCount != 3)
	{
		return false;
	}

	if (ModuleVersionArray[0].Len() <= 0 || ModuleVersionArray[0].StartsWith("0") || !ModuleVersionArray[0].IsNumeric())
	{
		return false;
	}

	if (ModuleVersionArray[1].Len() != 2 || !ModuleVersionArray[1].IsNumeric())
	{
		return false;
	}

	if (ModuleVersionArray[2].Len() != 2 || !ModuleVersionArray[2].IsNumeric())
	{
		return false;
	}

	return true;
}

#if WITH_EDITORONLY_DATA
void UPixoConfigSettings::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	if (PropertyChangedEvent.Property != nullptr)
	{
		const FName PropertyName(PropertyChangedEvent.Property->GetFName());
		if (PropertyName == GET_MEMBER_NAME_CHECKED(UPixoConfigSettings, ModuleVersion) ||
			PropertyName == GET_MEMBER_NAME_CHECKED(UPixoConfigSettings, bSyncVersion))
		{
			TArray<FString> ModuleVersionParts;
			if (GetModuleVersionArray(ModuleVersion, ModuleVersionParts))
			{
				if (bSyncVersion)
				{
					UpdateVersion(ModuleVersionParts);
				}

				if (bServerVersionMatchModule)
				{
					ServerMatchVersion = ModuleVersion;
				}
			}
			else
			{
				Error("Module Version %s is invalid.", *ModuleVersion);
			}
		}

		if (PropertyName == GET_MEMBER_NAME_CHECKED(UPixoConfigSettings, bServerVersionMatchModule))
		{
			if (!bServerVersionMatchModule)
			{
				ServerMatchVersion = ModuleVersion;
			}
		}

		if (PropertyName == GET_MEMBER_NAME_CHECKED(UPixoConfigSettings, ServerMatchVersion))
		{
			if (PropertyChangedEvent.ChangeType == EPropertyChangeType::ToggleEditable)
			{
				if (!CheckVersionString(ServerMatchVersion))
				{
					Error("Module Version %s is invalid.", *ServerMatchVersion);
				}
				else
				{
					ServerMatchVersion = ModuleVersion;
				}
			}
		}

		if (PropertyName == GET_MEMBER_NAME_CHECKED(UPixoConfigSettings, ConfigSection))
		{
			if (PropertyChangedEvent.ChangeType == EPropertyChangeType::ValueSet)
			{
				Log("Checking for the configuration section %s for changes.", *ConfigSection);
				if (UPixoConfigSubsystem* PixoConfigSubsystem = GEngine->GetEngineSubsystem<UPixoConfigSubsystem>())
				{
					if (!PixoConfigSubsystem->GetSettingsFromRegion(ConfigSection))
					{
						Error("\"%s\" is an invalid configuration section.", *ConfigSection);
					}
				}
			}
		}

		if (PropertyChangedEvent.ChangeType == EPropertyChangeType::ValueSet)
		{
			// Create editor settings changed events
			OnEditorSettingsChanged.Broadcast(this);
			OnStaticEditorSettingsChanged.Broadcast(this);
			this->SaveConfig(0, *GetDefaultConfigFilename());
		}
	}

	Super::PostEditChangeProperty(PropertyChangedEvent);
}
#endif

#if WITH_EDITORONLY_DATA
void UPixoConfigSettings::UpdateVersion(const TArray<FString>& VersionParts)
{

	int MajorVerison = FCString::Atoi(*VersionParts[0]);
	int MinorVersion = FCString::Atoi(*VersionParts[1]);
	int PatchVersion = FCString::Atoi(*VersionParts[2]);

	FString FullVersion = FString::Printf(TEXT("%i.%.2i.%.2i"), MajorVerison, MinorVersion, PatchVersion);

	if (UGeneralProjectSettings* Settings = GetMutableDefault<UGeneralProjectSettings>())
	{
		Settings->ProjectVersion = FullVersion;
		Settings->UpdateSinglePropertyInConfigFile(Settings->GetClass()->FindPropertyByName(GET_MEMBER_NAME_CHECKED(UGeneralProjectSettings, ProjectVersion)), Settings->GetDefaultConfigFilename());
	}

	if (UAndroidRuntimeSettings* Settings = GetMutableDefault<UAndroidRuntimeSettings>())
	{
		Settings->VersionDisplayName = FullVersion;
		Settings->UpdateSinglePropertyInConfigFile(Settings->GetClass()->FindPropertyByName(GET_MEMBER_NAME_CHECKED(UAndroidRuntimeSettings, VersionDisplayName)), Settings->GetDefaultConfigFilename());

		FString AndroidVersionNumber = FString::Printf(TEXT("%i%.2i%.2i"), MajorVerison, MinorVersion, PatchVersion);
		Settings->StoreVersion = FCString::Atoi(*AndroidVersionNumber);
		Settings->UpdateSinglePropertyInConfigFile(Settings->GetClass()->FindPropertyByName(GET_MEMBER_NAME_CHECKED(UAndroidRuntimeSettings, StoreVersion)), Settings->GetDefaultConfigFilename());
	}
}
#endif

#undef Fatal
#undef Error
#undef Warn
#undef Log