// Copyright 2023 PixoVR Corp. All Rights Reserved.

#include "PixoConfigSubsystem.h"
#include "PixoConfigSettings.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Interfaces/IPluginManager.h"
#include "Misc/FileHelper.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

#if WITH_EDITOR
#include "Settings/ProjectPackagingSettings.h"
#endif

DEFINE_LOG_CATEGORY_STATIC(LogPixoConfigSubsystem, Log, All);

#define Log(pmt, ...) UE_LOG(LogPixoConfigSubsystem, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...) UE_LOG(LogPixoConfigSubsystem, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogPixoConfigSubsystem, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPixoConfigSubsystem, Fatal, TEXT(pmt), ##__VA_ARGS__)

FString PluginContent()
{
	static FString ContentDir = IPluginManager::Get().FindPlugin(TEXT("PixoCore"))->GetContentDir();
	return ContentDir;
}

FString PluginContentRelativeGameContent()
{
	static FString ContentDir = "";

	if (ContentDir.IsEmpty())
	{
		ContentDir = IPluginManager::Get().FindPlugin(TEXT("PixoCore"))->GetContentDir();
		FPaths::CollapseRelativeDirectories(ContentDir);
		FPaths::MakePathRelativeTo(ContentDir, *FPaths::ProjectContentDir());
	}

	Log("Calling in content %s.", *ContentDir);
	return ContentDir;
}

UPixoConfigSubsystem::UPixoConfigSubsystem()
	: UEngineSubsystem()
{
}

void UPixoConfigSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

#if WITH_EDITOR
	AddJsonToPackage();
#endif
	LoadFromConfigJson();
}

void UPixoConfigSubsystem::LoadFromConfigJson()
{
	Log("Finding all non-ufs assets.");

	TArray<FString> JsonFiles;
	FString PlatformConfig = PluginContent() / TEXT("PlatformConfigurations/PlatformConfig.json");

	if (IFileManager::Get().FileExists(*PlatformConfig))
	{
		Log("File exists!");
		FString ConfigJsonString;
		FFileHelper::LoadFileToString(ConfigJsonString, *PlatformConfig);

		ConfigurationJsonObject = MakeShareable(new FJsonObject());
		TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(ConfigJsonString);

		if (FJsonSerializer::Deserialize(JsonReader, ConfigurationJsonObject) && ConfigurationJsonObject.IsValid())
		{
			Log("Deserialized the JSON config.");
			PopulateSettings();

		}
		else
		{
			Log("Failed to deserialize the JSON config.");
		}
	}
}

void UPixoConfigSubsystem::PopulateSettings()
{
	if (!ConfigurationJsonObject.IsValid())
	{
		return;
	}

	if (UPixoConfigSettings* Settings = GetMutableDefault<UPixoConfigSettings>())
	{
		TArray<FString> ConfigKeys;
		if (ConfigurationJsonObject->Values.GetKeys(ConfigKeys) > 0)
		{
			Settings->SelectableSections.Empty();
			Settings->SelectableSections = ConfigKeys;

			if (Settings->ConfigSection.IsEmpty())
			{
				Settings->ConfigSection = ConfigKeys[0];
			}

			GetSettingsFromRegion(Settings->ConfigSection);
		}
	}
}

bool UPixoConfigSubsystem::SetActiveConfiguration(const FString& Configuration)
{
	return GetSettingsFromRegion(Configuration) != nullptr;
}

UPixoConfigSettings* UPixoConfigSubsystem::GetCurrentConfiguration()
{
	UPixoConfigSettings* DefaultSettings = GetMutableDefault<UPixoConfigSettings>();
	return DefaultSettings;
}

UPixoConfigSettings* UPixoConfigSubsystem::GetSettingsFromRegion(const FString& Region)
{
	UPixoConfigSettings* Settings = nullptr;
	if (!ConfigurationJsonObject.IsValid())
	{
		Warn("No JSON loaded.");
		return nullptr;
	}

	Settings = GetMutableDefault<UPixoConfigSettings>();
	if (Settings != nullptr)
	{
		const TSharedPtr<FJsonObject>* RegionSettings;
		if (ConfigurationJsonObject->TryGetObjectField(Region, RegionSettings))
		{
			Log("Found the region. Loading into settings.");
			Settings->ProtocolVersion = (*RegionSettings)->GetStringField("protocol");
			Settings->PlatformName = (*RegionSettings)->GetStringField("name");
			Settings->IconURL = (*RegionSettings)->GetStringField("icon");
			Settings->Region = (*RegionSettings)->GetStringField("region");
			Settings->bDevMode = (*RegionSettings)->GetBoolField("dev");
			const TSharedPtr<FJsonObject>* Services;
			if ((*RegionSettings)->TryGetObjectField("services", Services))
			{
				const TSharedPtr<FJsonObject>* PlatformSetting;
				if ((*Services)->TryGetObjectField("platform", PlatformSetting))
				{
					Settings->PlatformURL = (*PlatformSetting)->GetStringField("platform_url");
				}

				const TSharedPtr<FJsonObject>* ExtendedPlatformSetting;
				if ((*Services)->TryGetObjectField("extended_platform", ExtendedPlatformSetting))
				{
					Settings->ModuleListURLFormat = (*ExtendedPlatformSetting)->GetStringField("module_list_url");
				}

				const TSharedPtr<FJsonObject>* MultiplayerSetting;
				if ((*Services)->TryGetObjectField("multiplayer", MultiplayerSetting))
				{
					Settings->bIsMultiplayerConfigAvailable = true;
					Settings->MatchmakingURL = (*MultiplayerSetting)->GetStringField("matchmaker_url");
				}
				else
				{
					Settings->bIsMultiplayerConfigAvailable = false;
				}

				const TSharedPtr<FJsonObject>* VoiceSetting;
				if ((*Services)->TryGetObjectField("voice", VoiceSetting))
				{
					Settings->bIsVoiceChatConfigAvailable = true;
					Settings->VoiceServerURL = (*VoiceSetting)->GetStringField("voice_url");
					FString VoiceAccessKey;
					if ((*VoiceSetting)->TryGetStringField("voice_access_key", VoiceAccessKey))
					{
						Settings->VoiceAccessKey = VoiceAccessKey;
					}
					FString VoiceTokenAudience;
					if ((*VoiceSetting)->TryGetStringField("voice_token_audience", VoiceTokenAudience))
					{
						Settings->VoiceTokenAudience = VoiceTokenAudience;
					}
				}
				else
				{
					Settings->bIsVoiceChatConfigAvailable = false;
				}
			}

			Settings->OnSettingsChanged.Broadcast(Settings);
			Settings->OnStaticSettingsChanged.Broadcast(Settings);
		}

		return Settings;
	}

	Log("Failed to find region %s.", *Region);
	return Settings;
}

void UPixoConfigSubsystem::AddJsonToPackage()
{
#if WITH_EDITOR
	static const FString DefaultGamePath = FString::Printf(TEXT("%sDefaultGame.ini"), *FPaths::SourceConfigDir());

	//DirectoriesToAlwaysStageAsUFS - UProjectPackagingSettings
	bool bDoesContainConfig = false;
	Log("Checking in the package properties...");

	if (UProjectPackagingSettings* Settings = GetMutableDefault<UProjectPackagingSettings>())
	{
		bDoesContainConfig = Settings->DirectoriesToAlwaysStageAsNonUFS.ContainsByPredicate(
			[this](const FDirectoryPath& InValue) -> bool
			{
				if (InValue.Path.Contains("PlatformConfigurations"))
				{
					Log("Found the platform config already in the ini file.");
					return true;
				}
				return false;
			}
		);

		if (!bDoesContainConfig)
		{
			Log("Did not find the config file. Adding it to the packaging step.");
			FString PlatformConfigPath = PluginContentRelativeGameContent() / TEXT("PlatformConfigurations");
			FString PlatformConfigPathAbs = PluginContent() / TEXT("PlatformConfigurations/PlatformConfig.json");
			if (!IFileManager::Get().FileExists(*PlatformConfigPathAbs))
			{
				Fatal("%s does not exist! Make sure you have all of the files and that they are in the correct place.", *PlatformConfigPath);
			}
			//PlatformConfigPath = "(Path=\"" + PlatformConfigPath + "\")";
			Log("Inserting %s into the DirectoriesToAlwaysStageAsUFS array.", *PlatformConfigPath);
			FDirectoryPath AddedDirectoryPath;
			AddedDirectoryPath.Path = PlatformConfigPath;

			Settings->DirectoriesToAlwaysStageAsNonUFS.Add(AddedDirectoryPath);
			Settings->UpdateSinglePropertyInConfigFile(
				Settings->GetClass()->FindPropertyByName(
					GET_MEMBER_NAME_CHECKED(UProjectPackagingSettings, DirectoriesToAlwaysStageAsNonUFS)
				),
				Settings->GetDefaultConfigFilename()
			);
		}
	}
#endif
}

#undef Fatal
#undef Error
#undef Warn
#undef Log